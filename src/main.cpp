/*----------------------------------------------------------------------------*/
/*                                                                            */
/*    Module:       main.cpp                                                  */
/*    Author:       Troy Clevenger                                            */
/*    Created:      5/16/2026, 11:07:15 AM                                    */
/*    Description:  V5 project                                                */
/*                                                                            */
/*----------------------------------------------------------------------------*/
#include "vex.h"
#include <algorithm>

using namespace vex;

// A global instance of vex::brain used for printing to the V5 brain screen
vex::brain Brain;

// define your global instances of motors and other devices here
vex::triport Expander1 = vex::triport(vex::PORT21);

pwm_out left1 = pwm_out(Brain.ThreeWirePort.A);
pwm_out left2 = pwm_out(Brain.ThreeWirePort.B);
pwm_out left3 = pwm_out(Brain.ThreeWirePort.E);
pwm_out left4 = pwm_out(Brain.ThreeWirePort.F);
pwm_out right1 = pwm_out(Brain.ThreeWirePort.C);
pwm_out right2 = pwm_out(Brain.ThreeWirePort.D);
pwm_out right3 = pwm_out(Brain.ThreeWirePort.G);
pwm_out right4 = pwm_out(Brain.ThreeWirePort.H);

pwm_out turret = pwm_out(Expander1.A);
digital_out aim = digital_out(Expander1.B);
digital_out shoot = digital_out(Expander1.C);

controller control = controller();

int main() {
    control.ButtonA.pressed([]() {
        aim.set(!aim.value());
    });

    control.ButtonB.pressed([]() {
        // shoot.set(false);

        // this_thread::sleep_for(1000);

        shoot.set(!shoot.value());
    });

    while(true) {
        double xSpeed = control.Axis3.position();
        double rotSpeed = control.Axis1.position();

        double leftSpeed = xSpeed - rotSpeed;
        double rightSpeed = xSpeed + rotSpeed;

        double max = std::max(std::abs(leftSpeed), std::abs(rightSpeed));

        if (max > 100) {
            leftSpeed = (leftSpeed / max) * 100;
            rightSpeed = (rightSpeed / max) * 100;
        }

        leftSpeed *= -1;

        left1.state(leftSpeed, percentUnits::pct);
        left2.state(leftSpeed, percentUnits::pct);
        left3.state(leftSpeed, percentUnits::pct);
        left4.state(leftSpeed, percentUnits::pct);

        right1.state(rightSpeed, percentUnits::pct);
        right2.state(rightSpeed, percentUnits::pct);
        right3.state(rightSpeed, percentUnits::pct);
        right4.state(rightSpeed, percentUnits::pct);

        if (control.ButtonL1.pressing()) {
            turret.state(30, percentUnits::pct);
        } else if (control.ButtonR1.pressing()) {
            turret.state(-20, percentUnits::pct);
        } else {
            turret.state(0, percentUnits::pct);
        }
        
        // Allow other tasks to run
        this_thread::sleep_for(10);
    }
}
