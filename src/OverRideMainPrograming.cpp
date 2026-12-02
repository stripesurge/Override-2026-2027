#include <cmath>
#include <cstdint>
#include "main.h"
#include "drivetrain.h"
#include "dr4b.h"
pros::Controller master(pros::E_CONTROLLER_MASTER);


//Motors
pros::Motor intake_1(16, pros::v5::MotorGears::green);
pros::Motor intake_2(13, pros::v5::MotorGears::green);
pros::Motor claw(21, pros::v5::MotorGears::green);

//Pneumatics
pros::adi::Pneumatics toggle('B', false);
pros::adi::Pneumatics flip('A', false); // To flip the cup and pin upright


void disabled() {}

void competition_initialize() {
	dr4b::brake();
}

void autonomous() {
	toggle.toggle();

	// dr4b::brake();
	// // drive_train::imu.tare();

    // drive_train::movePID(-10, 0); 
	// drive_train::movePID(12, 0);
	// drive_train::movePID(-10, 0); 
	// drive_train::movePID(12, 0);


	// drive_train::movePID(-38, 0);
	// drive_train::movePID(0, -90);
	// drive_train::movePID(-39.5, -90);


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

enum state{DEFAULT, INTAKING, DELIVERING};


void opcontrol() {
	dr4b::brake();
	dr4b::tare();
	float h = 0.0;
	enum state current_state = DEFAULT;

	while (true) {
		switch(current_state){
			case(DEFAULT):
				if(master.get_digital(pros::E_CONTROLLER_DIGITAL_L2)) current_state=INTAKING;

			break;


			case(INTAKING):
				claw.move(127);
				if(!master.get_digital(pros::E_CONTROLLER_DIGITAL_L2)) current_state = DEFAULT;
				break;

			case(DELIVERING):
			// claw_power = 127;
			break;
		}

		const int forward = master.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);
		const int turn = -master.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_X);

		const int left_power = forward + turn;
		const int right_power = forward - turn;

		drive_train::leftMotors(left_power);
		drive_train::rightMotors(right_power);



		

		if (master.get_digital(pros::E_CONTROLLER_DIGITAL_L1)) { // all input
			intake_power = -127;
			claw_power = -127;
			dr4b::go_to_height(0);
		} else if (master.get_digital(pros::E_CONTROLLER_DIGITAL_L2)) { //claw only output
			claw_power = 127;
		} else if (master.get_digital(pros::E_CONTROLLER_DIGITAL_X)) { // intake only output
			intake_power = 127;
		}

		claw.move(claw_power);
		intake_1.move(intake_power);
		intake_2.move(intake_power);

		int dr4b_power = 0;
		if (master.get_digital(pros::E_CONTROLLER_DIGITAL_R1)) {
			dr4b::move(-127);
		} else if (master.get_digital(pros::E_CONTROLLER_DIGITAL_R2)) {
			dr4b::move(127);
		} else {
			dr4b::brake();
		}

		if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_A)){
			flip.toggle();
		}

		if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_Y)){
			toggle.toggle();
		}
		


		pros::delay(20);
	}
}
