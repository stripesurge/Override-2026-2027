#ifndef DR4B_H
#define DR4B_H

#include "api.h"

namespace dr4b{

    void initialize();
    void brake();
    void tare();
    void go_to_height(double height);
    float cal_lift_motor_angle(float height);
    void move(int dr4b_power);
}



#endif