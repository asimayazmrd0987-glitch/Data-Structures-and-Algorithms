"""Airborne classroom exercise with a fictional small fixed-wing aircraft.

Python 3.10+, standard library. SI units and radians internally. A point mass
with ideal coordinated flight, no wind, no hardware or communication interface.
Positive heading and bank turn from world +x toward +y (left on the plot).
"""
from dataclasses import dataclass
from math import sin, cos, radians, degrees, atan2
import argparse
import csv
from pathlib import Path

G, RHO = 9.81, 1.225
MASS, AREA = 2., 0.55       # kg, m^2
DT = 0.02
CRUISE = 14.                # m/s
START_HEIGHT = 30.          # m


def clip(x, low, high):
    return min(high,max(low,x))


def pressure_area(v):
    return 0.5*RHO*v*v*AREA


def drag(v, cl):
    # A simple drag polar with zero-lift and lift-induced terms.
    return pressure_area(v)*(0.035+0.07*cl*cl)


@dataclass
class Plane:
    x: float = 0.
    y: float = 0.
    height: float = START_HEIGHT
    speed: float = CRUISE
    heading: float = 0.
    gamma: float = 0.       # angle of the velocity vector above horizontal
    bank: float = 0.
    cl: float = MASS*G/pressure_area(CRUISE)
    thrust: float = drag(CRUISE,MASS*G/pressure_area(CRUISE))

    def step(self, bank_sp, cl_sp, thrust_sp):
        # Approximate the responses of three inner loops by first-order lags.
        self.bank += DT*(bank_sp-self.bank)/0.45
        self.cl += DT*(cl_sp-self.cl)/0.20
        self.thrust += DT*(thrust_sp-self.thrust)/0.35
        lift = pressure_area(self.speed)*self.cl
        # Tangential, normal, and lateral force balances in flight-path axes.
        dv = (self.thrust-drag(self.speed,self.cl))/MASS - G*sin(self.gamma)
        dg = (lift*cos(self.bank)/MASS-G*cos(self.gamma))/self.speed
        dh = lift*sin(self.bank)/(MASS*self.speed*cos(self.gamma))
        self.speed += DT*dv
        self.gamma += DT*dg
        self.heading += DT*dh
        self.height += DT*self.speed*sin(self.gamma)
        self.x += DT*self.speed*cos(self.gamma)*cos(self.heading)
        self.y += DT*self.speed*cos(self.gamma)*sin(self.heading)
        if self.speed < 9 or self.height <= 0 or abs(self.gamma) > radians(25):
            raise ValueError('Outside the classroom model flight envelope')


def exercise(t):
    """Height and bank references. The speed reference stays constant."""
    if t < 3:
        return 'Cruise', START_HEIGHT, 0.
    if t < 12:
        return 'Climb', 36., 0.
    if t < 19:
        return 'Bank', 36., radians(20)
    if t < 23:
        return 'Level', 36., 0.
    if t < 32:
        return 'Descend', START_HEIGHT, 0.
    return 'Cruise', START_HEIGHT, 0.


def control(plane, height, bank, compensate=True):
    """Idealized outer loops. CL substitutes for an entire pitch-control loop."""
    v = plane.speed
    vertical_speed = clip(0.70*(height-plane.height),-1.5,1.5)
    gamma_sp = atan2(vertical_speed,v)
    normal_accel = 2.1*v*(gamma_sp-plane.gamma)
    # Tilted lift has a smaller vertical component, so increase total lift.
    fraction = cos(plane.bank) if compensate else 1.
    lift_sp = MASS*(G*cos(plane.gamma)+normal_accel)/fraction
    cl_sp = clip(lift_sp/pressure_area(v),0.05,1.0)
    # Add thrust for drag and the uphill component of weight.
    accel = 1.2*(CRUISE-v) + G*sin(plane.gamma)
    thrust_sp = clip(drag(v,plane.cl)+MASS*accel,0.,9.)
    return bank,cl_sp,thrust_sp


def simulate(compensate=True):
    plane = Plane()
    for tick in range(1801):
        t = tick/50
        phase,height,bank = exercise(t)
        command = control(plane,height,bank,compensate)
        yield dict(time_s=t,phase=phase,x_m=plane.x,y_m=plane.y,z_m=plane.height,
                   target_z_m=height,speed_m_s=plane.speed,heading_deg=degrees(plane.heading),
                   bank_deg=degrees(plane.bank),target_bank_deg=degrees(bank),
                   gamma_deg=degrees(plane.gamma),lift_N=pressure_area(plane.speed)*plane.cl,
                   drag_N=drag(plane.speed,plane.cl),thrust_N=plane.thrust,
                   lift_coefficient=plane.cl,target_cl=command[1],target_thrust_N=command[2])
        if tick < 1800:
            plane.step(*command)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--csv',type=Path,default=Path('wing.csv'))
    parser.add_argument('--no-bank-compensation',action='store_true',
                        help='compare the turn without lift feedforward')
    args = parser.parse_args()
    rows = list(simulate(not args.no_bank_compensation))
    with args.csv.open('w',newline='',encoding='utf-8') as f:
        w = csv.DictWriter(f,fieldnames=rows[0])
        w.writeheader()
        w.writerows(rows)
    print('time   phase      height   speed   bank  heading')
    for r in rows[::50]:
        print('{time_s:4.0f}   {phase:8} {z_m:7.2f} {speed_m_s:7.2f} {bank_deg:6.1f} {heading_deg:7.1f}'.format(**r))
    print(f'Log saved to {args.csv} ({len(rows)} rows)')


if __name__ == '__main__':
    main()
