/*----------------------------------------------------------------------------*/
/*                                                                            */
/*    Module:       main.cpp                                                  */
/*    Author:       jacyqiu                                                   */
/*    Created:      12/15/2026, 11:23:21 AM                                    */
/*    Description:  V5 project                                                */
/*                                                                            */
/*----------------------------------------------------------------------------*/

#include "vex.h"

#include "helpers/main_helpers.hpp"
#include "routes/route.hpp"
#include "helpers/movement_helpers.hpp"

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

  while (1) {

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
