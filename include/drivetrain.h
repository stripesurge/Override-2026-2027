#ifndef DRIVETRAIN_H
#define DRIVETRAIN_H

#include "api.h"

namespace drive_train{
    extern pros::Motor front_left_drive;
    extern pros::Motor back_left_drive;
    extern pros::Motor front_right_drive;
    extern pros::Motor back_right_drive;
    extern pros::IMU imu;

    void initialize();
    void brake();
    void leftMotors(float speed);
    void rightMotors(float speed);

    void tare();

    double get_left_position();
    double get_right_position();

    void movePID(double target_drive, double target_turn);
}



#endif