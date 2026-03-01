//NAMAN'S autonified by ADITYA CODE
#pragma region VEXcode Generated Robot Configuration
// Make sure all required headers are included.
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <string.h>
#include "vex.h"

using namespace vex;

// Brain should be defined by default
brain Brain;

// START V5 MACROS
#define waitUntil(condition)                                                   \
  do {                                                                         \
    wait(5, msec);                                                             \
  } while (!(condition))

#define repeat(iterations)                                                     \
  for (int iterator = 0; iterator < iterations; iterator++)
// END V5 MACROS

// Robot configuration code.
controller Controller1 = controller(primary);

motor Left_Motor = motor(PORT8, ratio6_1, true);
motor Left_Motor_Middle = motor(PORT6, ratio6_1, true);
motor Left_Motor_Back = motor(PORT1, ratio6_1, true);

motor Right_Motor = motor(PORT7, ratio6_1, false);
motor Right_Motor_Middle = motor(PORT5, ratio6_1, false);
motor Right_Motor_Back = motor(PORT3, ratio6_1, false);

motor Intake = motor(PORT9, ratio6_1, false);
motor Roller = motor(PORT10, ratio18_1, false);

digital_out DigitalOutA = digital_out(Brain.ThreeWirePort.A);

// generating and setting random seed
void initializeRandomSeed(){
  int systemTime = Brain.Timer.systemHighResolution();
  double batteryCurrent = Brain.Battery.current();
  double batteryVoltage = Brain.Battery.voltage(voltageUnits::mV);

  // Combine these values into a single integer
  int seed = int(batteryVoltage + batteryCurrent * 100) + systemTime;

  // Set the seed
  srand(seed);
}

void vexcodeInit() {
  //Initializing random seed.
  initializeRandomSeed(); 
}

// Helper to make playing sounds from the V5 in VEXcode easier and
// keeps the code cleaner by making it clear what is happening.
void playVexcodeSound(const char *soundName) {
  printf("VEXPlaySound:%s\n", soundName);
  wait(5, msec);
}

// define variable for remote controller enable/disable
bool RemoteControlCodeEnabled = true;

#pragma endregion VEXcode Generated Robot Configuration

using namespace vex;

competition Competition;

void pre_auton() {
}

//POV, put auton functions here
void StopDrive() {
  Left_Motor.stop();
  Left_Motor_Middle.stop();
  Left_Motor_Back.stop();
  
  Right_Motor.stop();
  Right_Motor_Middle.stop();
  Right_Motor_Back.stop();
}

void moveStraight(directionType dir, int speedPercent, double seconds) {
  Left_Motor.spin(dir, speedPercent, percent);
  Left_Motor_Middle.spin(dir, speedPercent, percent);
  Left_Motor_Back.spin(dir, speedPercent, percent);

  Right_Motor.spin(dir, speedPercent, percent);
  Right_Motor_Middle.spin(dir, speedPercent, percent);
  Right_Motor_Back.spin(dir, speedPercent, percent);

  wait(seconds, sec);
  StopDrive();
}

void turnLeft(int speedPercent, double seconds) {
  Left_Motor.spin(reverse, speedPercent, percent);
  Left_Motor_Middle.spin(reverse, speedPercent, percent);
  Left_Motor_Back.spin(reverse, speedPercent, percent);

  Right_Motor.spin(forward, speedPercent, percent);
  Right_Motor_Middle.spin(forward, speedPercent, percent);
  Right_Motor_Back.spin(forward, speedPercent, percent);
  
  wait(seconds, sec);
  StopDrive();
}

void turnRight(int speedPercent, double seconds) {
  Left_Motor.spin(forward, speedPercent, percent);
  Left_Motor_Middle.spin(forward, speedPercent, percent);
  Left_Motor_Back.spin(forward, speedPercent, percent);

  Right_Motor.spin(reverse, speedPercent, percent);
  Right_Motor_Middle.spin(reverse, speedPercent, percent);
  Right_Motor_Back.spin(reverse, speedPercent, percent);
  
  wait(seconds, sec);
  StopDrive();
}

void autonomous(void) {
  Roller.spin(forward, 100, percent);
  Intake.spin(reverse, 100, percent);
  moveStraight(forward, 100, 0.31);
  wait(1, sec);
  turnLeft(100, 0.05);
  Roller.stop();
  Intake.stop();
  wait(1, sec);
  moveStraight(forward, 100, 0.01);
  moveStraight(reverse, 100, 0.01);
  moveStraight(forward, 100, 0.012);
  wait(1, sec);
  turnRight(100, 0.05);
  moveStraight(reverse, 100, 0.25);
  turnLeft(100, 1);
  moveStraight(forward, 100, 0.26);
  turnLeft(100, 1);
  moveStraight(reverse, 100, 3.3);
  Roller.spin(forward, 100, percent);
  Intake.spin(forward, 100, percent);
  wait(1, sec);
  Roller.spin(reverse, 2, percent);
  Intake.spin(reverse, 2, percent);
  wait(1, sec);
  Roller.spin(forward, 100, percent);
  Intake.spin(forward, 100, percent);

  // MIDDLE GOAL! IDK IF IT WORKS
  // turnLeft(100, 0.15);
  // moveStraight(reverse,);
  // Roller.spin(forward);
  // Outake.spin(forward);
  // turnLeft(10, 0.25);
  // 
  Roller.stop();
  Intake.stop();
}

void usercontrol(void) {
  while (true) {
    double FwdMotorPower = Controller1.Axis3.position(percent);
    double TurnMotorPower = -Controller1.Axis1.position(percent);
    TurnMotorPower *= 0.9;

    Left_Motor.spin(forward, FwdMotorPower - TurnMotorPower, percent);
    Left_Motor_Middle.spin(forward, FwdMotorPower - TurnMotorPower, percent);
    Left_Motor_Back.spin(forward, FwdMotorPower - TurnMotorPower, percent);

    Right_Motor.spin(forward, FwdMotorPower + TurnMotorPower, percent);
    Right_Motor_Middle.spin(forward, FwdMotorPower + TurnMotorPower, percent);
    Right_Motor_Back.spin(forward, FwdMotorPower + TurnMotorPower, percent);

    // if (Controller1.ButtonR2.pressing()) {
    //   Intake.spin(forward, 100, percent);
    //   Roller.spin(forward, 100, percent);    
    // }
    
    if (Controller1.ButtonR2.pressing()) {
      Roller.spin(reverse, 100, percent);
    }
    else if (Controller1.ButtonR1.pressing()) {
      Roller.spin(forward, 100, percent);
    }
    else {
      Roller.stop();
    }
    
    if (Controller1.ButtonL1.pressing()) {
      Intake.spin(forward, 100, percent);
    }
    else if (Controller1.ButtonL2.pressing()) {
      Intake.spin(reverse, 100, percent);
    }
    else {
      Intake.stop();
    }
    
    if (Controller1.ButtonA.pressing()) {
      DigitalOutA.set(true);
    }
    else if (Controller1.ButtonB.pressing()) {
      DigitalOutA.set(false);
    }

    wait(20, msec);
  }
}

int main() {
  // Initializing Robot Configuration. DO NOT REMOVE!
  vexcodeInit();
  
  pre_auton();

  Competition.autonomous(autonomous);
  Competition.drivercontrol(usercontrol);

  while (true) {
    wait(100, msec);
  }
}

