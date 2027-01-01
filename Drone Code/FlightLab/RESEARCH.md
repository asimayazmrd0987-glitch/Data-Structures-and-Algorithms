# How a drone flies
## What Army aircraft and uncrewed jets have in common

A pilot can request a turn, but the aircraft must still produce the forces that bend its path. **A fixed-wing aircraft banks so part of the wing’s lift pulls it sideways. A quadcopter tilts so part of the rotors’ thrust does the same job.** Both need enough upward force to keep from losing altitude. The two programs in this project let you observe that tradeoff.

## 1. What the public record tells us

“Army drone” identifies a user. “Fighter” identifies a role. Neither identifies a single design or computer program. Three public examples illustrate the range.

| Public example | What the source establishes | What to learn from it |
|---|---|---|
| [AeroVironment Raven B](https://www.avinc.com/solution/raven-b/) | The manufacturer describes a small hand-launched aircraft and a portable ground controller. | An aircraft can operate without a runway and still fly on fixed wings. |
| [General Atomics Gray Eagle](https://www.ga-asi.com/remotely-piloted-aircraft/gray-eagle) | The manufacturer identifies it as a U.S. Army aircraft with a heavy-fuel engine and ground station control. | The system includes the aircraft, communications and the operator’s equipment. |
| [General Atomics YFQ-42A](https://www.ga-asi.com/ga-asi-marks-another-aviation-first-with-yfq-42a-cca-flight-testing) | On August 27, 2025, the manufacturer reported flight testing of this jet-powered Collaborative Combat Aircraft with the U.S. Air Force. | The fighter example is a separate program from the Army’s Gray Eagle. A flight-test announcement establishes a test milestone, not operational readiness. |

These are manufacturer descriptions. They identify platforms and reported milestones. They do not establish how the onboard controllers are implemented or independently verify performance. The programs here are original, unarmed teaching models with fictional parameters. The fixed-wing example teaches a principle shared by propeller aircraft and jets at modest bank angles. Its aerodynamics do not represent a fighter jet.

## 2. What runs onboard

A ground station gives an operator a way to set goals and read telemetry. The [ground station catalog](https://www.ga-asi.com/ground-control-stations/) illustrates how this equipment can be separate from the aircraft. To understand what happens between an operator request and actual motion, we can study documented civilian autopilots. PX4 and ArduPilot are public examples. The sources above do not establish that any named military aircraft uses either one.

| Step | Purpose | Where it appears in this project |
|---|---|---|
| Set a goal | Request a height, motion or orientation. A desired value is called a setpoint. | exercise() and mission() supply fixed classroom sequences. |
| Measure motion | A gyroscope measures rotation rates. Accelerometers sense specific force. Pressure, satellite navigation or visual systems can supply other information. | Observer.sample() simulates a noisy gyro and an external tracker. The plane has ideal state measurements. |
| Estimate state | Combine imperfect readings to estimate position, speed and orientation. | The quad predicts angles using its gyro and corrects them with tracker observations. |
| Calculate corrections | Compare the estimate with the setpoint. Compute corrections at several levels. | Controller.command() and control() turn errors into requests for forces and rotation. |
| Distribute effort | Translate requested thrust and torque into individual actuator commands. | mix() computes the four rotor forces. The plane abstracts the control surfaces. |
| Move and repeat | The aircraft responds with a delay. The next measurement captures the result. | Plant.step() and Plane.step() simulate that response. |

**Why estimation matters.** A gyro that reads 0.1°/s too high accumulates 6° of error in one minute if integrated without correction. A real navigation filter can estimate such bias. [PX4’s EKF2 documentation](https://docs.px4.io/main/en/advanced_config/tuning_the_ecl_ekf) describes prediction from inertial data, corrections from other sensors, delay handling and uncertainty. The quad’s tracker supplies position, velocity and orientation 50 times per second. Its fixed-weight corrections are much simpler. It has no satellite receiver or real inertial navigation filter.

## 3. Fixed wing · how to turn without sinking

[NASA’s four-force explanation](https://www1.grc.nasa.gov/beginners-guide-to-aeronautics/four-forces-on-an-airplane/) describes weight, lift, thrust and drag. In steady level flight with thrust along the flight path, lift balances weight and thrust balances drag. For a wing, [the lift equation](https://www1.grc.nasa.gov/beginners-guide-to-aeronautics/lift-equation/) is

```
L = ½ ρ V² S CL
```

Here ρ is air density, V is airspeed relative to the air, S is wing area and CL is a lift coefficient. If the other quantities remain constant, doubling airspeed quadruples lift. In actual flight the coefficient changes with angle of attack, among other factors. At high angles of attack the wing can stall. This model assumes attached flow.

In a [coordinated level turn](https://www1.grc.nasa.gov/beginners-guide-to-aeronautics/aircraft-motion-turns/), the aircraft banks by angle φ. Vertical lift is L cos φ and sideways lift is L sin φ. The model plane weighs 19.62 N. At 20°, holding height requires about 19.62 / cos(20°) = **20.88 N** of lift, an increase of 6.4%. Ailerons typically initiate bank, the elevator influences pitch and the rudder helps coordinate the turn.

**The code experiment.** The simulated plane begins at 30 m, climbs to 36 m and banks from 12 to 19 seconds. At 23 seconds it starts descending back to 30 m. It remains airborne. In fixed_wing.py, control() requests extra lift based on the measured bank angle before height error builds. This anticipatory term is called feedforward. The alternate run removes only that term. Both runs still have height feedback.

| Measured quantity | Bank compensation on | Bank compensation off |
|---|---:|---:|
| Altitude at 16 s | 36.00 m | 35.58 m |
| Minimum altitude from 12 s to just before 23 s | 35.961 m | 35.572 m |
| Maximum shortfall from the 36 m target in that interval | 3.9 cm | 42.8 cm |

The remaining small dip comes from the modeled response delay. The result demonstrates one benefit of anticipating a predictable force change. It is specific to this controller and airframe.

**Why speed and height interact.** Climbing adds potential energy, mgh. Without enough extra power, the plane can pay for that climb by losing kinetic energy, ½mV². The [ArduPilot TECS guide](https://ardupilot.org/plane/docs/tecs-total-energy-control-system-for-speed-height-tuning-guide.html) and [PX4 controller diagrams](https://docs.px4.io/main/en/flight_stack/controller_diagrams) describe coordinated pitch and throttle control. This program uses a simpler speed loop with drag and climb compensation. It commands lift coefficient directly and assumes a coordinated turn. It omits the inner elevator, aileron and rudder loops, structural loads, compressibility, propulsion details, wind, takeoff and landing.

## 4. Quadcopter · what the four motors do

The rotors push air down. In a level hover the total upward thrust equals the weight. For the 1.2 kg simulated aircraft, the required total is 11.772 N or **2.943 N per rotor**. In a simplified static propeller model, thrust is proportional to rotational speed squared. The electrical command-to-thrust curve depends on the motor, propeller, controller and battery. [ArduPilot’s thrust scaling documentation](https://ardupilot.org/copter/docs/motor-thrust-scaling.html) explains why actual measurements matter. The Python model works directly in newtons.

The following diagram uses the program’s own axis conventions. It is a top view. The signs mark the direction of the rotor’s **reaction torque on the body** about the upward axis.

```
                     Front (+x)
              FL (+)           FR (−)
                     \       /
       Left (+y)        ●        Right
                     /       \
              RL (−)           RR (+)
                        Rear
```

| Desired motion | What changes near a level hover |
|---|---|
| Climb | Increase total upward thrust above weight to accelerate up. Reduce the excess to stop accelerating. |
| Roll | Unequal left and right thrust rotates the body around its forward axis. |
| Pitch | Unequal front and rear thrust rotates it around the side-to-side axis. |
| Yaw | Increase one diagonal pair while decreasing the other. Their reaction torques no longer cancel. |
| Travel horizontally | Tilt the thrust vector, then tilt back to brake. Extra total thrust keeps the vertical component sufficient. |

For a rotor at horizontal location (x, y) producing upward force F, its roll and pitch torques are yF and −xF. Each spin direction contributes an opposite sign to yaw torque. The program’s wrench() adds these contributions. The inverse operation, mix(), converts a requested total and three torques into four rotor forces. When a force would exceed a limit, the model scales the torque differences together while preserving the attainable total. Real allocators can prioritize axes differently.

[MIT’s Underactuated Robotics chapter](https://underactuated.mit.edu/acrobot.html) explains the planar model, the importance of propeller reaction moments in 3D and the limits of Euler angles. [Andrew Gibiansky’s derivation](https://www.gibiansky.com/blog/physics/quadcopter-dynamics/) gives additional details on rotation, thrust, drag and rigid-body motion. The simulator integrates translation and rotation in three dimensions, with diagonal inertia, linear drag and a first-order rotor response. Euler angles limit it to moderate attitudes. It stops if pitch reaches 80°.

## 5. Following a correction through the code

[ArduPilot position control](https://ardupilot.org/dev/docs/code-overview-copter-poscontrol-and-navigation.html) and [attitude control](https://ardupilot.org/dev/docs/apmcopter-programming-attitude-control-2.html) describe nested control loops. [PX4 control allocation](https://docs.px4.io/main/en/concept/control_allocation) separates the requested forces and torques from airframe geometry and hardware outputs.

Follow the default log between 6 and 8 seconds. The model experiences a 1.8 N sideways push for 0.70 seconds. This is a force pulse, not a measured wind speed.

1. The estimated sideways velocity increases. The position loop requests a return toward the original point.
2. The velocity loop requests acceleration in the opposite direction. The controller converts this into roll while accounting for heading.
3. The attitude loop asks for a roll rate. The rate controller uses **P** for current rate error, **I** for accumulated error and **D** for a filtered change in measured rate. The integral is bounded so large errors cannot accumulate indefinitely.
4. The mixer changes the individual rotor forces. At 6.20 s, the left rotors together produce about 6.03 N and the right pair about 5.78 N. The resulting torque starts tipping thrust against the push.
5. By 6.70 s, roll is about 12°. The external force stops, but the craft still has sideways momentum. Displacement peaks at **23.5 cm at 6.84 s**. At 8.00 s the sideways error is about **0.6 cm**.

The same noise seed with no push gives a maximum sideways excursion of about 0.34 cm over the flight. The default run then travels 3 m, turns its nose 90°, returns with that heading and lands. The first logged disarmed sample is at 29.16 s. The model records downward speed just before ground contact as 0.093 m/s. Its floor is flat, with perfect contact detection and no bounce.

## 6. What the tests establish

The airplane loop runs at 50 Hz. The quad physics and control loop run at 250 Hz, with logs at 50 Hz. These choices belong to this simulation. The tests check equilibrium, mixer inversion, saturation, heading wraparound, the lift law, track following, disturbance recovery, landing and repeatability. Five combinations of noise seed and force are checked for landing. These are deterministic computer experiments, with no physical flight trials.

A flight-ready system has additional responsibilities. [ArduPilot pre-arm checks](https://ardupilot.org/copter/docs/common-prearm-safety-checks.html) cover calibration and sensor faults. [PX4 failsafe documentation](https://docs.px4.io/main/en/config/safety) describes low battery, loss of communications and unreliable position estimates. Neither example implements those systems. In [PX4 software-in-the-loop testing](https://docs.px4.io/main/en/simulation/), the real autopilot software runs against a simulator. Here both the controller and the simulated aircraft are educational Python models. Results cannot establish the safety or performance of a real aircraft.
