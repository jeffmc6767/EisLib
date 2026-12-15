using namespace vex;

extern brain Brain;
extern controller Controller1;

//  Drivetrain motors 
extern motor LF;
extern motor LM;
extern motor LB;
extern motor RF;
extern motor RM;
extern motor RB;

// Motor Group
extern motor_group LeftDrive;
extern motor_group RightDrive;

//  Active Toggle Motors 
extern motor LAT;
extern motor RAT;


//  Lift Motors 
extern motor Lift1;
extern motor Lift2;

// Motor Group
extern motor_group Lift; 

//  Pneumatic  
extern digital_out Piston;

//  Gyro  
extern inertial Gyro;


void  vexcodeInit( void );