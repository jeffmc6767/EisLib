#ifndef PID_H
#define PID_H

struct ChassisDataSet{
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

extern void movePid();
extern void turnPid();
#endif