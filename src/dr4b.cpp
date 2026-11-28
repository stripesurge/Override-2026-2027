#include "dr4b.h"
#include "api.h"

pros::Motor left_dr4b(7, pros::v5::MotorGears::red);
pros::Motor right_dr4b(-6, pros::v5::MotorGears::red);

void dr4b::brake() {
	right_dr4b.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
	left_dr4b.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);

	right_dr4b.brake();
	left_dr4b.brake();
}

void dr4b::tare() {
    right_dr4b.tare_position();
	left_dr4b.tare_position();
}

void dr4b::go_to_height(double height){
    float angle = cal_lift_motor_angle(height);
	right_dr4b.move_absolute(angle, 100);
	left_dr4b.move_absolute(angle, 100);
}

float dr4b::cal_lift_motor_angle(float height){
    double gotoHeight(float height);
	float L1 = 14.0; //inches
	float L2 = 4.0;
	float L3 = 14.0;
	float gr = 1/7;
	float point = (height-L2)/(L1+L3);
	return gr * asinf(point);
}

void dr4b::move(int dr4b_power){
    left_dr4b.move(dr4b_power);
	right_dr4b.move(dr4b_power);
}