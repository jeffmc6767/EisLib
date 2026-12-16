#ifndef PID_H
#define PID_H

struct Chassis{
  int Left;
  int Right;
  double Avg;   
  int Diff;     
  double HDG;   
};

struct PIDDataSet{
  double kp;
  double ki;
  double kd;
};

extern void MovePID(PIDDataSet KVals, PIDDataSet Dvals, int Speed, double dist, double AccT, double ABSHDG, bool brake, double time);
extern void turnPID(PIDDataSet KVals, double targetAngle, double maxSpeed, double timeout, bool brake);

extern void movePid();
extern void turnPid();
#endif