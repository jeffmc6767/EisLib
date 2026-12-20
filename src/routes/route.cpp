#include "vex.h"
#include "pid.hpp"

void closeSide() {
  // 90 degrees to the right starting position
  Lift.setStopping(hold);
  Lift.setVelocity(100, percent);

  PIDDataSet TestPara = {4, 0.1, 0.2};

  RAT.setVelocity(100, percent);
  RAT.spinFor(reverse, 1050, deg); // toggles twice

  TurnPID(TestPara, -35, 40, 2.0, true); // Turn 35 degrees to the right while side to the wall

  Lift.spinToPosition(-200, degrees, false); // Move lift up

  MovePID(TestPara, TestPara, 80, 19, 0.2, -35, true, 3.0); // drive towards goal, unaligned

  Lift.spinToPosition(10, degrees, true); // Drop lift down

  wait(200, msec); // wait before opening the claw

  Piston.set(false); // Open claw

  wait(200, msec);

  MovePID(TestPara, TestPara, -100, 9, 0.2, -35, true, 3.0); // drive back
  Lift.spinToPosition(0, degrees, false); // lift to default position

  TurnPID(TestPara, -55, 40, 2.0, true); // Turn 49 degrees relative to the left

  MovePID(TestPara, TestPara, 60, 23, 0.4, -55, true, 3.0); // Drive straight 5 inches before cup
  MovePID(TestPara, TestPara, 30, 7, 0.4, -55, true, 3.0);  // Drive slow into cup

  wait(200, msec);

  Piston.set(true); // Close claw

  MovePID(TestPara, TestPara, 100, 8, 0.4, -55, true, 3.0); // Drive straight to be inline with goal

  Lift.spinToPosition(-250, degrees, false); // Lift to higher position

  TurnPID(TestPara, 80, 60, 2.5, true); // turn 90 relative - Facing the goal

  MovePID(TestPara, TestPara, 60, 23, 0.4, 90, true, 3.0); // Drive straight into goal

  Lift.spinToPosition(-50, degrees, true); // Lift down

  Piston.set(false); // Open Claw

//////////////////// SECOND CUP SCORED /////////

  MovePID(TestPara, TestPara, -100, 9, 0.4, 90, true, 3.0); // drive back
  Lift.spinToPosition(0, degrees, false); // Lift to low position

  TurnPID(TestPara, 41, 80, 2.5, true); // Turn 40 degrees relative

  MovePID(TestPara, TestPara, 60, 19, 0.4, 41, true, 3.0); // drive straight 5 inches before cup
  MovePID(TestPara, TestPara, 30, 4, 0.4, 41, true, 3.0);  // Drive slow into cup

  wait(200, msec);
  Piston.set(true); // Close claw

  Lift.spinToPosition(-300, degrees, false); // Lift up

  MovePID(TestPara, TestPara, 100, 6, 0.4, 41, true, 3.0); // Continue driving straight to align with goal

  TurnPID(TestPara, 180, 70, 3.0, true); // Turn 180 degrees to face towards goal

  MovePID(TestPara, TestPara, 80, 20, 0.4, 180, true, 3.0); // drive straight

  wait(200, msec); // wait before opening the claw

  Lift.spinToPosition(-100, degrees, true); // false = don't wait

  Piston.set(false); // Open claw and score
}


void farSide() {

}

void progSkills() {

}