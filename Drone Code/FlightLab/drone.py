"""QuadLab • a standalone Python 3.10+ quadcopter simulation, no hardware I/O.

Run python3 drone.py --help. All units are SI. Body axes are forward, left,
up. At zero yaw these coincide with world x, y, z. Angles in radians inside.
"""
import argparse
import csv
import math
from dataclasses import dataclass, field
from math import sin, cos, atan2, sqrt, radians, degrees, pi
from pathlib import Path
from random import Random

HZ = 250
DT = 1 / HZ
G = 9.81
MASS = 1.2
INERTIA = (0.015, 0.015, 0.026)   # diagonal kg m^2
ARM = 0.20 / sqrt(2)                # x or y displacement of a rotor
YAW_ARM = 0.016                     # yaw reaction torque / thrust, m
MAX_FORCE = 6.5                     # N per rotor
MOTOR_TAU = 0.035                   # thrust response time constant, s
ZERO = (0., 0., 0.)
OFF = (0., 0., 0., 0.)
# Signs of roll, pitch and yaw torque per positive thrust. Top view.
# Motors in order: front left, front right, rear right, rear left.
SIGNS = ((1,-1,1), (-1,-1,-1), (-1,1,1), (1,1,-1))
LEVER = (ARM, ARM, YAW_ARM)


def limit(x, bound):
    return max(-bound, min(x, bound))


def wrap(x):
    return (x + pi) % (2*pi) - pi


def mix(thrust, torque):
    """Invert the symmetric X frame. Reduce torque uniformly to fit the motors."""
    base = min(MAX_FORCE, max(0., thrust / 4))
    changes = [sum(s*t/l for s,t,l in zip(row, torque, LEVER))/4 for row in SIGNS]
    scale = 1.
    for d in changes:
        if d > 0:
            scale = min(scale, (MAX_FORCE-base)/d)
        elif d < 0:
            scale = min(scale, -base/d)
    return tuple(max(0., min(MAX_FORCE, base+scale*d)) for d in changes)


def wrench(forces):
    """Compute collective thrust and body torques from actual motor forces."""
    torque = tuple(l * sum(f*row[i] for f,row in zip(forces,SIGNS))
                   for i,l in enumerate(LEVER))
    return sum(forces), torque


def rotate(angles, rates):
    """Integrate ZYX Euler angles from body rates p,q,r near hover."""
    roll,pitch,yaw = angles
    p,q,r = rates
    if abs(pitch) >= radians(80):
        raise ValueError("Pitch outside the model's near-hover envelope")
    dy = (q*sin(roll) + r*cos(roll)) / cos(pitch)
    return (roll + DT*(p + dy*sin(pitch)),
            pitch + DT*(q*cos(roll) - r*sin(roll)), wrap(yaw + DT*dy))


def up_axis(angles):
    """Third column of body-to-world rotation."""
    a,b,c = angles
    return (cos(c)*sin(b)*cos(a) + sin(c)*sin(a),
            sin(c)*sin(b)*cos(a) - cos(c)*sin(a), cos(b)*cos(a))


@dataclass
class State:
    pos: tuple = ZERO
    vel: tuple = ZERO
    angles: tuple = ZERO
    rates: tuple = ZERO


@dataclass
class Plant(State):
    forces: tuple = OFF
    landing_speed: float = 0.

    def step(self, command, external):
        # A first-order approximation to motor and propeller dynamics.
        k = 1 - math.exp(-DT/MOTOR_TAU)
        self.forces = tuple(f+k*(u-f) for f,u in zip(self.forces,command))
        total, moment = wrench(self.forces)
        # Euler's rigid-body equation: I dw/dt = torque - w cross (I w).
        p,q,r = self.rates
        ix,iy,iz = INERTIA
        cross = ((iz-iy)*q*r, (ix-iz)*r*p, (iy-ix)*p*q)
        self.rates = tuple(w + DT*(t-c-0.008*w)/i
                           for w,t,c,i in zip(self.rates,moment,cross,INERTIA))
        self.angles = rotate(self.angles,self.rates)
        # Integrate world velocity first, then position. Linear drag in still air.
        acc = tuple((total*n + f - 0.24*v)/MASS - g
                    for n,f,v,g in zip(up_axis(self.angles),external,self.vel,(0,0,G)))
        self.vel = tuple(v+DT*a for v,a in zip(self.vel,acc))
        new_pos = tuple(x+DT*v for x,v in zip(self.pos,self.vel))
        if new_pos[2] <= 0:
            if self.pos[2] > 0:
                self.landing_speed = max(0., -self.vel[2])
            new_pos = (new_pos[0],new_pos[1],0.)
            self.vel = ZERO
        self.pos = new_pos


@dataclass
class Observer:
    """Virtual gyro plus external tracking. No raw accelerometer or EKF."""
    rng: Random
    estimate: State = field(default_factory=State)

    def sample(self, truth, tick):
        def noisy(vector, sigma):
            return tuple(x+self.rng.gauss(0,sigma) for x in vector)
        e = self.estimate
        e.rates = noisy(truth.rates, 0.002)
        e.angles = rotate(e.angles,e.rates)
        e.pos = tuple(x+DT*v for x,v in zip(e.pos,e.vel))
        if tick % 5 == 0:  # Virtual tracking system updates at 50 Hz.
            angles = noisy(truth.angles,0.002)
            e.angles = tuple(wrap(a+0.12*wrap(m-a)) for a,m in zip(e.angles,angles))
            e.pos = tuple(x+0.45*(m-x) for x,m in zip(e.pos,noisy(truth.pos,0.006)))
            e.vel = tuple(v+0.55*(m-v) for v,m in zip(e.vel,noisy(truth.vel,0.012)))
        return e


@dataclass
class Target:
    phase: str
    pos: tuple
    vel: tuple = ZERO
    yaw: float = 0.


def ramp(t, start, duration):
    """Cubic interpolation with zero endpoint speeds. Return value and slope."""
    u = max(0., min(1., (t-start)/duration))
    return u*u*(3-2*u), 6*u*(1-u)/duration


def mission(t):
    if t < 0.5:
        return Target('Idle',ZERO)
    if t < 4.5:
        u,v = ramp(t,0.5,4)
        return Target('Climb',(0,0,2*u),(0,0,2*v))
    if t < 9.5:
        return Target('Hover',(0,0,2))
    if t < 14.5:
        u,v = ramp(t,9.5,5)
        return Target('Outbound',(3*u,0,2),(3*v,0,0))
    if t < 17.5:
        u,_ = ramp(t,14.5,3)
        return Target('Turn',(3,0,2),yaw=u*pi/2)
    if t < 23.5:
        u,v = ramp(t,17.5,5)
        return Target('Return',(3*(1-u),0,2),(-3*v,0,0),pi/2)
    # Ease to 18 cm, then descend slowly until the contact switch trips.
    if t < 27.3:
        u,v = ramp(t,23.5,3.8)
        return Target("Land",(0,0,2-1.82*u),(0,0,-1.82*v),pi/2)
    return Target("Land",(0,0,max(0.,0.10*(29.1-t))),(0,0,-0.10),pi/2)


@dataclass
class RatePID:
    integral: float = 0.
    previous: float = 0.
    derivative: float = 0.

    def update(self, goal, measured, inertia):
        error = goal - measured
        self.integral = limit(self.integral + DT*error, 0.25)
        # Filter the derivative of measurement to avoid a setpoint kick.
        self.derivative += 0.16*((measured-self.previous)/DT-self.derivative)
        self.previous = measured
        return inertia*(22*error + 7*self.integral - 0.13*self.derivative)


class Controller:
    def __init__(self):
        self.pid = [RatePID() for _ in range(3)]

    def command(self, e, goal):
        if goal.phase in ('Idle','Disarmed'):
            return OFF
        # Position -> speed, with velocity feedforward from the trajectory.
        speed = tuple(limit(v+1.45*(x-p),1.6)
                      for x,p,v in zip(goal.pos,e.pos,goal.vel))
        ax,ay,az = (limit(3.4*(v-w),3.) for v,w in zip(speed,e.vel))
        if goal.phase == 'Land' and goal.pos[2] == 0:
            az = 3.4*(-0.09-e.vel[2])
        # Project desired horizontal acceleration into heading-aligned axes.
        yaw = e.angles[2]
        forward = cos(yaw)*ax + sin(yaw)*ay
        left = -sin(yaw)*ax + cos(yaw)*ay
        vertical = G + az
        pitch = atan2(forward,vertical)
        roll = atan2(-left,math.hypot(vertical,forward))
        thrust = MASS*vertical / max(0.75,up_axis(e.angles)[2])
        # Angle error -> Euler rate targets -> body rate targets.
        dr,dp,dy = (limit(k*wrap(target-actual),2.)
                    for target,actual,k in zip((roll,pitch,goal.yaw),e.angles,(7,7,5)))
        a,b,_ = e.angles
        rates = (dr-dy*sin(b), dp*cos(a)+dy*sin(a)*cos(b),
                 -dp*sin(a)+dy*cos(a)*cos(b))
        torque = tuple(pid.update(target,w,i) for pid,target,w,i
                       in zip(self.pid,rates,e.rates,INERTIA))
        return mix(thrust,torque)


def simulate(seed=7, gust=1.8):
    """Yield 50 Hz telemetry. A row uses state at t and commands computed at t."""
    plant = Plant()
    sensor = Observer(Random(seed))
    control = Controller()
    stopped = False
    for tick in range(30*HZ+1):
        t = tick/HZ
        goal = mission(t)
        if goal.phase == 'Land' and plant.pos[2] == 0:
            stopped = True  # Ideal floor-contact switch, latched until reset.
        if stopped:
            goal = Target('Disarmed', ZERO, yaw=pi/2)
        estimate = sensor.sample(plant,tick)
        command = control.command(estimate,goal)
        push = gust if 6 <= t < 6.7 else 0.
        if tick % 5 == 0:
            row = dict(time_s=t, phase=goal.phase, gust_y_N=push,
                       touchdown_m_s=plant.landing_speed)
            for prefix, values, names in [
                ('',plant.pos,'x_m y_m z_m'),
                ('target_',goal.pos,'x_m y_m z_m'),
                ('estimate_',estimate.pos,'x_m y_m z_m'),
                ('',plant.vel,'vx_m_s vy_m_s vz_m_s'),
                ('',map(degrees,plant.angles),'roll_deg pitch_deg yaw_deg'),
                ('',map(degrees,plant.rates),'p_deg_s q_deg_s r_deg_s'),
                ('motor_',plant.forces,'FL_N FR_N RR_N RL_N'),
                ('command_',command,'FL_N FR_N RR_N RL_N')]:
                row.update((prefix+n,round(v,7)) for n,v in zip(names.split(),values))
            row['target_yaw_deg'] = round(degrees(goal.yaw),7)
            yield row
        if tick < 30*HZ:
            plant.step(command,(0,push,0))
            if stopped:  # Assume a flat, non-slipping surface after touchdown.
                plant.rates = ZERO
                plant.angles = (0., 0., plant.angles[2])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--seed',type=int,default=7,help='repeatable sensor noise')
    parser.add_argument('--gust',type=float,default=1.8,help='side force in N, from -3 to 3')
    parser.add_argument('--csv',type=Path,default=Path('flight.csv'))
    args = parser.parse_args()
    if not -3 <= args.gust <= 3:
        parser.error('use a gust from -3 to 3 N')
    rows = list(simulate(args.seed,args.gust))
    with args.csv.open('w',newline='',encoding='utf-8') as f:
        writer = csv.DictWriter(f,fieldnames=rows[0])
        writer.writeheader()
        writer.writerows(rows)
    print(' time   phase          x       y       z     yaw')
    last = ''
    for row in rows:
        if row['phase'] != last or row['time_s'] % 1 == 0:
            print('{time_s:5.2f}   {phase:10} {x_m:6.2f}  {y_m:6.2f}  {z_m:6.2f}  {yaw_deg:6.1f}'.format(**row))
        last = row['phase']
    print(f"Log saved to {args.csv} ({len(rows)} rows)")
    if last != 'Disarmed':
        raise SystemExit('No touchdown by end of simulation')
    print(f"Vertical touchdown speed {rows[-1]['touchdown_m_s']:.3f} m/s")


if __name__ == '__main__':
    main()
