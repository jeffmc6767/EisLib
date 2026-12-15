/*----------------------------------------------------------------------------*/
/*                                                                            */
/*    Module:       main.cpp                                                  */
/*    Author:       jacyqiu                                                   */
/*    Created:      12/15/2026, 11:23:21 AM                                    */
/*    Description:  V5 project                                                */
/*                                                                            */
/*----------------------------------------------------------------------------*/

#include "vex.h"

#include "helpers/helpers.hpp"
#include "routes/route.hpp"
#include "helpers/motion.hpp"

bool EXIT;

using namespace vex;

competition Competition;

void pre_auton(void) {
  vexcodeInit();
  Piston.set(true);
calibrateGyro();  
DrawSelector();                
Brain.Screen.pressed(SelectorTouched);
}

void autonomous(void) {
  switch (AutoSelectorVal) {
    case 1:  closeSide(); break;
    case 2:  farSide();   break;
    case 3:  progSkills();  break;
    default: return;
  }
}

void usercontrol(void) {
  EXIT = true;
  Controller1.ButtonL1.pressed(togglePiston);
  
  while (true) {
    driveControl();
    liftControl();
    toggle();
    wait(20, msec);
  }
}


int main() {
  Competition.autonomous(autonomous);
  Competition.drivercontrol(usercontrol);

  pre_auton();

  while (true) {
    wait(100, msec);
  }
}
