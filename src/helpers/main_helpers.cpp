#include "main_helpers.hpp"
#include "vex.h"

extern void calibrateGyro();

/** @brief Calibrates gyro, zeroes motors and sets lift position */
void calibrateGyro() {
  Lift.setPosition(0, degrees);  
  Gyro.calibrate();

  Brain.Screen.clearScreen();
  Brain.Screen.setFont(monoXL);
  Brain.Screen.setPenColor("#39FF14");
  Brain.Screen.setCursor(2, 1);
  Brain.Screen.print("CALIBRATING...DONT TOUCH");

  waitUntil(!Gyro.isCalibrating());

  Brain.Screen.clearScreen();
  Brain.Screen.setCursor(2, 10);
  Brain.Screen.print("READY");
  //Zeroing(true,true);
}

