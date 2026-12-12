/*----------------------------------------------------------------------------*/
/*                                                                            */
/*    Module:       main.cpp                                                  */
/*    Author:       phoebe-kielbasinski                                       */
/*    Created:      10/30/2026, 3:25:53 PM                                    */
/*    Description:  V5 project                                                */
/*                                                                            */
/*----------------------------------------------------------------------------*/

#include "vex.h"
#include <cmath>

using namespace vex;

// A global instance of competition
competition Competition;

motor leftBackMotor(PORT1, gearSetting::ratio6_1, false);
motor rightBackMotor(PORT19, gearSetting::ratio6_1, true);
motor leftFrontMotor(PORT20, gearSetting::ratio6_1, false);
motor rightFrontMotor(PORT2, gearSetting::ratio6_1, true);
motor_group leftMotors(leftBackMotor, leftFrontMotor);
motor_group rightMotors(rightBackMotor, rightFrontMotor);

drivetrain dt(leftMotors, rightMotors, 220, 251, 216, mm, 0.5);

controller Controller1 = controller(primary);

// define your global instances of motors and other devices here

/*---------------------------------------------------------------------------*/
/*                          Pre-Autonomous Functions                         */
/*                                                                           */
/*  You may want to perform some actions before the competition starts.      */
/*  Do them in the following function.  You must return from this function   */
/*  or the autonomous and usercontrol tasks will not be started.  This       */
/*  function is only called once after the V5 has been powered on and        */
/*  not every time that the robot is disabled.                               */
/*---------------------------------------------------------------------------*/

void pre_auton(void) {
  
}

/*---------------------------------------------------------------------------*/
/*                                                                           */
/*                              Autonomous Task                              */
/*                                                                           */
/*  This task is used to control your robot during the autonomous phase of   */
/*  a VEX Competition.                                                       */
/*                                                                           */
/*  You must modify the code to add your own robot specific commands here.   */
/*---------------------------------------------------------------------------*/

void autonomous(void) {
    dt.driveFor(forward, 5, inches);
    wait(1, sec);
    dt.turnFor(turnType::left, 360, degrees);
    wait(1, sec);
    dt.driveFor(reverse, 5, inches);
}

/*---------------------------------------------------------------------------*/
/*                                                                           */
/*                              User Control Task                            */
/*                                                                           */
/*  This task is used to control your robot during the user control phase of */
/*  a VEX Competition.                                                       */
/*                                                                           */
/*  You must modify the code to add your own robot specific commands here.   */
/*---------------------------------------------------------------------------*/

void usercontrol(void) {
  // User control code here, inside the loop
  while (1) {

    // Tank drive: each stick independently controls one side of the drivetrain.
    leftMotors.spin(directionType::fwd, (abs(Controller1.Axis2.position()) / Controller1.Axis2.position()) * sqrt(pow(Controller1.Axis2.position(), 2) + pow(Controller1.Axis1.position(), 2)), percent);
    rightMotors.spin(directionType::fwd, (abs(Controller1.Axis3.position()) / Controller1.Axis3.position()) * sqrt(pow(Controller1.Axis3.position(), 2) + pow(Controller1.Axis4.position(), 2)), percent);

    wait(20, msec); // Sleep the task for a short amount of time to
                    // prevent wasted resources.
  }
}

//
// Main will set up the competition functions and callbacks.
//
int main() {
  // Set up callbacks for autonomous and driver control periods.
  Competition.autonomous(autonomous);
  Competition.drivercontrol(usercontrol);

  // Run the pre-autonomous function.
  pre_auton();

  // Prevent main from exiting with an infinite loop.
  while (true) {
    wait(100, msec);
  }
}
