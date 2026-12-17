# EisLib

EisLib is a lightweight C++ helper library for VEX V5 robots. It provides a starting point for drivetrain control, pneumatic and lift controls, autonomous route selection, and closed-loop movement.

The project is named after team **3150s Eisos** and I made it primarily for learning and experimentation. The current PID constants are currently NOT TUNED.

## Features

- Arcade-style driver control with deadband and exponential input curves
- Brake and coast drivetrain modes
- Gyroscope calibration and heading/distance zeroing
- Three-option auto selector
- Move and turn PID helpers
- Separate driver-control, motion, PID, configuration, and autonomous route modules

## Robot configuration

The default hardware mapping is defined in `src/config.cpp`:

| Component | VEX V5 ports |
| --- | --- |
| Left drivetrain | 7, 13, 5 |
| Right drivetrain | 1, 3, 2 |
| Lift | 4, 14 |
| Active toggle motors | 9, 17 |
| Pneumatic piston | Three-wire port A |
| Gyro/inertial sensor | 15 |

Update `src/config.cpp` if the robot uses different ports or devices.

All settings are currently tuned for a 55w drivetrain, with a 48:32 gear ratio on 2.75 inch omni wheels. 

## Getting started

### Requirements

- VEXCode Pro VS code extension. 
- A V5 Brain, controller, and the motors/sensors listed above
- Micro-usb cable for compiling and download. 

### Open and download

1. Clone or download this repository.
3. Confirm the hardware and ports in `src/config.cpp`.
4. Build and download the program to the V5 Brain.

The project can also be built with the included VEXcode makefile:

```sh
make
```

## Driver controls

| Control | Action |
| --- | --- |
| Axis 3(left stick) | Forward/reverse |
| Axis 1(right stick) | Left/Right |
| R1 | Lower the lift |
| R2 | Raise the lift |
| L1 | Toggle the piston |
| L2 | Run the active toggle motors |

The Brain screen lets you select one of three autonomous routines before the match:

- `CLOSE`
- `FAR`
- `PROG`

The autonomous route implementations are in `src/routes/route.cpp`.

## Library overview

### Motion helpers

`src/helpers/motion.cpp` has simple drivetrain functions:

```cpp
Zeroing(true, true); // Reset distance and heading
Move(60, 60);        // Move both sides at 60
Brake();             // Stop with brake mode
Coast();             // Stop with coast mode
```

### PID helpers

`src/helpers/pid.cpp` includes `MovePID` and `TurnPID` for precise autonomous period driving.

```cpp
PIDDataSet driveK;
driveK.kp = 0.1;
driveK.ki = 0.0;
driveK.kd = 0.0;

MovePID(driveK, driveK, 80, 24.0, 0.5, 0.0, true, 2.0);
TurnPID(driveK, 90.0, 60.0, 2.0, true);
```

Currently the values are not tuned. 

## Project structure

```text
include/
  config.h       Robot and device declarations
  vex.h          Default structure - do not touch
src/
  config.cpp     Motor and device assignments
  main.cpp       Competition structure
  helpers/
    helpers.cpp  Driver control and autonomous selector
    motion.cpp   Drivetrain motion helpers
    pid.cpp      Move and turn PID functions
  routes/
    route.cpp    Autonomous routes
vex/
                 Default template files
```

## Development status

WARNING!! This is an unfinished project and a work in progress. As of right now everything works, you just need to tune the pid values for a consistent autonomous. 

## License

No license has been added to this repository. All rights remain with the repository owner unless a license is explicitly added.

