#include "main_helpers.hpp"
#include "vex.h"

extern void calibrateGyro();

extern bool EXIT;

static const char* AUTO_NAMES[3] = {"CLOSE", "FAR", "PROG"};
static const int BOX_X[3] = {10, 170, 330};
static const int BOX_Y = 70;
static const int BOX_W = 140;
static const int BOX_H = 100;

int AutoSelectorVal = 0;

//screen functions
void DrawSelector() {
  Brain.Screen.clearScreen();
  Brain.Screen.setFont(monoM);
  Brain.Screen.setPenWidth(3);

  for (int i = 0; i < 3; i++) {
    bool selected = (AutoSelectorVal == i + 1);

    Brain.Screen.setPenColor("#39FF14");
    Brain.Screen.setFillColor(selected ? "#39FF14" : "#000000");
    Brain.Screen.drawRectangle(BOX_X[i], BOX_Y, BOX_W, BOX_H);

    Brain.Screen.setPenColor(selected ? "#000000" : "#39FF14");
    Brain.Screen.printAt(BOX_X[i] + 35, BOX_Y + 55, false, "%s", AUTO_NAMES[i]);
  }

  Brain.Screen.setFillColor("#000000");
  Brain.Screen.setPenColor("#39FF14");
  if (AutoSelectorVal > 0) {
    Brain.Screen.printAt(110, 30, false, "AUTO CONFIRMED: %s", AUTO_NAMES[AutoSelectorVal - 1]);
  } else {
    Brain.Screen.printAt(150, 30, false, "SELECT AUTO");
  }
}

void SelectorTouched() {
  if (EXIT) return;   
  int x = Brain.Screen.xPosition();
  int y = Brain.Screen.yPosition();

  if (y < BOX_Y || y > BOX_Y + BOX_H) return;

  for (int i = 0; i < 3; i++) {
    if (x >= BOX_X[i] && x <= BOX_X[i] + BOX_W) {
      AutoSelectorVal = i + 1;
      DrawSelector();
      return;
    }
  }
}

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

