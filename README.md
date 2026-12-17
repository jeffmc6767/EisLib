# EisLib

EisLib is a lightweight C++ helper library for VEX V5 robots. It provides a starting point for drivetrain control, pneumatic and lift controls, autonomous route selection, and closed-loop movement.

The project is named after team **3150s Eisos** and is primarily a learning and experimentation project. The current PID constants and autonomous routes are not tuned for a specific robot.

## Features

- Arcade-style driver control with deadband and exponential input curves
- Brake and coast drivetrain modes
- Gyroscope calibration and heading/distance zeroing
- Three-option autonomous selector on the V5 Brain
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

Update `src/config.cpp` and `include/config.h` if the robot uses different ports or devices.

## Getting started

### Requirements

- VEXcode Pro V5 or the VEXcode V5 text toolchain
- A V5 Brain, controller, and the motors/sensors listed above
- A USB or wireless connection for downloading and running the program

### Open and download

1. Clone or download this repository.
2. Open `compautos.v5code` in VEXcode Pro V5, or open the project folder as a VEX V5 C++ project.
3. Confirm the hardware and ports in `src/config.cpp`.
4. Build and download the program to the V5 Brain.

The project can also be built with the included VEXcode makefile:

```sh
make
```

## Driver controls

| Control | Action |
| --- | --- |
| Axis 3 | Forward/reverse |
| Axis 1 | Turn |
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

`src/helpers/motion.cpp` provides basic drivetrain actions:

```cpp
Zeroing(true, true); // Reset distance and heading
Move(60, 60);        // Move both sides at 60
Brake();             // Stop with brake mode
Coast();             // Stop with coast mode
```

### PID helpers

`src/helpers/pid.cpp` includes `MovePID` and `TurnPID` for closed-loop movement.

```cpp
PIDDataSet driveK;
driveK.kp = 0.1;
driveK.ki = 0.0;
driveK.kd = 0.0;

MovePID(driveK, driveK, 80, 24.0, 0.5, 0.0, true, 2.0);
TurnPID(driveK, 90.0, 60.0, 2.0, true);
```

The example constants are placeholders. Tune the PID gains, wheel diameter, gear ratio, acceleration, timeout, and stopping behavior for the robot before competition use.

## Project structure

```text
include/
  config.h       Robot and device declarations
  vex.h          VEX SDK includes and project-wide definitions
src/
  config.cpp     Motor, controller, gyro, and piston assignments
  main.cpp       Competition callbacks and program entry point
  helpers/
    helpers.cpp  Driver control and autonomous selector
    motion.cpp   Drivetrain motion helpers
    pid.cpp      Move and turn PID routines
  routes/
    route.cpp    Autonomous route implementations
vex/
  mkenv.mk       VEX build environment
  mkrules.mk     VEX build rules
compautos.v5code VEXcode project metadata
makefile         Project build entry point
```

## Development status

This is an unfinished project and a work in progress. The user-control and sensor setup are usable as a base, while the autonomous routes and PID gains still require implementation and tuning.

## License

No license has been added to this repository. All rights remain with the repository owner unless a license is explicitly added.

