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

using namespace vex;

competition Competition;

void pre_auton(void) {
  vexcodeInit();
  Piston.set(true);
calibrateGyro();  
}

void autonomous(void) {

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
