#include <cmath>
#include <cstdint>
#include "main.h"
#include "libbest\drivetrain.h"
#include "libbest\dr4b.h"
pros::Controller master(pros::E_CONTROLLER_MASTER);


//Motors
pros::Motor intake_1(16, pros::v5::MotorGears::green);
pros::Motor intake_2(6, pros::v5::MotorGears::green);
pros::Motor intake_3(13, pros::v5::MotorGears::green);
pros::Motor intake_4(-14, pros::v5::MotorGears::green);
pros::Motor claw(21, pros::v5::MotorGears::green);

//Pneumatics
pros::adi::Pneumatics toggle('B', false);
pros::adi::Pneumatics flip('A', false); // To flip the cup and pin upright


void disabled() {}

void competition_initialize() {
	dr4b::brake();
}

void autonomous() {
	dr4b::brake();
	// drive_train::imu.tare();

    drive_train::movePID(-10, 0); 
	drive_train::movePID(12, 0);
	drive_train::movePID(-10, 0); 
	drive_train::movePID(12, 0);


	drive_train::movePID(-38, 0);
	drive_train::movePID(0, -90);
	drive_train::movePID(-39.5, -90);


    // Turn Right in place (Left moves positive ticks, Right moves negative ticks)
    // You will need to test how many encoder ticks equal a 90-degree turn!
    // movePID(0, 90); 
    // pros::delay(200);

    // // // Turn Left in place 
    // movePID(0, 270); 
    // pros::delay(200);

    // // // Curve Forward and Right at the same time
    // movePID(1000, 60); 
}// you can rename this to something like "Calculate_lift_motor_angle"

void opcontrol() {
	dr4b::brake();
	dr4b::tare();
	float h = 0.0;
	while (true) {
		const int forward = master.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);
		const int turn = master.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_X);

		const int left_power = forward + turn;
		const int right_power = forward - turn;

		drive_train::leftMotors(left_power);
		drive_train::rightMotors(right_power);

		int intake_power = 0;
		if (master.get_digital(pros::E_CONTROLLER_DIGITAL_L1)) {
			intake_power = -127;
		} else if (master.get_digital(pros::E_CONTROLLER_DIGITAL_L2)) {
			intake_power = 127;
		}

		intake_1.move(intake_power);
		intake_2.move(intake_power);
		intake_3.move(intake_power);
		intake_4.move(intake_power);

		int dr4b_power = 0;
		if (master.get_digital(pros::E_CONTROLLER_DIGITAL_R1)) {
			dr4b::move(-127);
		} else if (master.get_digital(pros::E_CONTROLLER_DIGITAL_R2)) {
			dr4b::move(127);
		}

		/*Claw controls: 
			B -> Open
			A -> Invert colour on top
			Y -> Flip claw upright/down
			X -> Make claw go to bottom and pick up cup & pin
		*/
		if (master.get_digital(pros::E_CONTROLLER_DIGITAL_A)){
			flip.toggle();
		}

		int claw_power = 0;
		if (master.get_digital(pros::E_CONTROLLER_DIGITAL_X)){
			claw_power = 127;
		} else {
			claw_power = -127;
		}

		claw.move(claw_power);

		pros::delay(20);
	}
}
