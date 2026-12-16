#include "vex.h"

using namespace vex;
using signature = vision::signature;
using code = vision::code;

brain  Brain;

controller Controller1 = controller(primary);

//  Drivetrain motors 
motor LF = motor(PORT7, ratio6_1, true);
motor LM = motor(PORT13, ratio6_1, true);
motor LB = motor(PORT5, false); 
motor RF = motor(PORT1, ratio6_1, false);
motor RM = motor(PORT3, ratio6_1, false);
motor RB = motor(PORT2, true);

motor_group LeftDrive = motor_group(LF, LM, LB);
motor_group RightDrive = motor_group(RF, RM, RB);


//  Active Toggle 
motor LAT = motor(PORT9, false);  
motor RAT = motor(PORT17, false);  

//  Lift Motors 
motor Lift1 = motor(PORT4, ratio36_1, false);
motor Lift2 = motor(PORT14, ratio36_1, true); 
motor_group Lift = motor_group(Lift1, Lift2);

//  Pneumatic  
digital_out Piston = digital_out(Brain.ThreeWirePort.A);

inertial Gyro = inertial(PORT15);

bool RemoteControlCodeEnabled = true;

void vexcodeInit( void ) {
}
