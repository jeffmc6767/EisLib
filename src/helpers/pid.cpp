#include "vex.h"

#include "math.h"
#include "helpers.hpp"
#include "motion.hpp"
#include "pid.hpp"

#include <iostream>


using namespace vex;

const double wheelDiam = 2.75;
const double wtm = 48.0/36;

double dist(double degT) { 
    return fabs(degT * wtm / 360.0 * (M_PI * wheelDiam));
}

Chassis ChassisUpdate()
{
  Chassis CDS;
  CDS.Left=dist((LF.position(degrees)+LM.position(degrees)+LB.position(degrees))/3.0);
  CDS.Right=dist((RF.position(degrees)+RM.position(degrees)+RB.position(degrees))/3.0);
  CDS.Avg=(CDS.Left+CDS.Right)/2;
  CDS.Diff=CDS.Left-CDS.Right;
  CDS.HDG=Gyro.heading(degrees);

  return CDS;
}

static double wrap180(double a) {
  while (a > 180)  a -= 360;
  while (a < -180) a += 360;
  return a;
}

void MovePID(PIDDataSet KVals, PIDDataSet Dvals, int Speed, double dist, double AccT, double ABSHDG, bool brake, double time) {
  Zeroing(true, false);
  Chassis s = ChassisUpdate();

  const double dir      = (Speed < 0) ? -1.0 : 1.0;
  const double maxSpeed = fabs(Speed);
  const double target   = fabs(dist);
  const double accel    = maxSpeed / fmax(AccT, 0.05);  
  const double MIN_SPEED = 15.0;

  double cmd = 0, iHdg = 0;
  double prevErr = wrap180(s.HDG - ABSHDG);
  timer t;   
  
  double prevT = 0;

  while (true) {
    s = ChassisUpdate();
    double remaining = target - fabs(s.Avg);
    double now = t.value();
    if (remaining <= 0.5 || now > time) break;
    double dt = fmax(now - prevT, 0.01);
    prevT = now;

    double goal = fmin(maxSpeed, fmax(Dvals.kp * remaining, MIN_SPEED));

    cmd = (cmd < goal) ? fmin(cmd + accel * dt, goal) : goal;

    double err = wrap180(s.HDG - ABSHDG);
    iHdg += KVals.ki * err * dt;
    iHdg = fmax(-20.0, fmin(20.0, iHdg));          
    double corr = KVals.kp * err + iHdg + KVals.kd * (err - prevErr) / dt;
    prevErr = err;
    corr *= fmax(cmd / maxSpeed, 0.3); 

    double l = dir * cmd - corr;
    double r = dir * cmd + corr;
    double m = fmax(fabs(l), fabs(r));
    if (m > 100) { l *= 100 / m; r *= 100 / m; }

    Move(l, r);
    wait(20, msec);
  }

  if (brake) { Brake(); wait(80, msec); }
  else Coast();
}
void TurnPID(PIDDataSet KVals, double targetAngle, double maxSpeed, double timeout, bool brake) {
  Chassis s = ChassisUpdate();
  double prevErr = wrap180(targetAngle - s.HDG);
  double iTerm = 0.0;
  double prevT = 0.0;
  double settleTime = 0.0;

  timer t;

  while (true) {
    s = ChassisUpdate();
    double now = t.value();
    if (now > timeout) break;

    double dt = fmax(now - prevT, 0.01);
    prevT = now;

    double err = wrap180(targetAngle - s.HDG);

    if (fabs(err) <= 1.5) {
      settleTime += dt;
      if (settleTime >= 0.1) break;
    } else {
      settleTime = 0.0;
    }

    if (fabs(err) < 15.0) {
      iTerm += KVals.ki * err * dt;
      iTerm = fmax(-20.0, fmin(20.0, iTerm));
    } else {
      iTerm = 0.0;
    }

    double dTerm = KVals.kd * (err - prevErr) / dt;
    prevErr = err;

    double out = KVals.kp * err + iTerm + dTerm;
    out = fmax(-fabs(maxSpeed), fmin(fabs(maxSpeed), out));

    Move(out, -out);
    wait(20, msec);
  }

  if (brake) {
    Brake();
    wait(80, msec);
  } else {
    Coast();
  }
}