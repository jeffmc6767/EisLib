#include "vex.h"

using namespace vex;


void Zeroing(bool dist, bool HDG)
{
  if(dist){
  LeftDrive.resetPosition();
  RightDrive.resetPosition();
  }
  if(HDG){
    Gyro.setHeading(0,degrees);
  }
}

void Move(int left, int right)
{
  LeftDrive.setMaxTorque(100,percent);
  RightDrive.setMaxTorque(100,percent);

  LeftDrive.spin(forward,(double)left/100.0*11,volt);
  RightDrive.spin(forward,(double)right/100.0*11,volt);
}

void Brake()
{
  LeftDrive.setStopping(brake);
  RightDrive.setStopping(brake);

  LeftDrive.stop();
  RightDrive.stop();
}

void Coast()
{
  LeftDrive.setStopping(coast);
  RightDrive.setStopping(coast);

  LeftDrive.stop();
  RightDrive.stop();
}


