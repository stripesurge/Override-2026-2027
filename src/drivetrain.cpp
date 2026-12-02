#include "drivetrain.h"
#include "api.h"

pros::Motor drive_train::front_left_drive(11, pros::v5::MotorGears::blue);
pros::Motor drive_train::back_left_drive(12, pros::v5::MotorGears::blue);
pros::Motor drive_train::front_right_drive(-15, pros::v5::MotorGears::blue);
pros::Motor drive_train::back_right_drive(-14, pros::v5::MotorGears::blue);
pros::Imu drive_train::imu(10);

// Drive the left side motors
// float speed some value between -1.0 to 1.0
void drive_train::leftMotors(float speed){
    front_left_drive.move((int)speed*127);
    back_left_drive.move((int)speed*127);
}


void drive_train::rightMotors(float speed){
    front_right_drive.move((int)speed*127);
    back_right_drive.move((int)speed*127);
}


void drive_train::brake(){
    front_left_drive.set_brake_mode(pros::E_MOTOR_BRAKE_BRAKE);
    back_left_drive.set_brake_mode(pros::E_MOTOR_BRAKE_BRAKE);
    front_right_drive.set_brake_mode(pros::E_MOTOR_BRAKE_BRAKE);
    back_right_drive.set_brake_mode(pros::E_MOTOR_BRAKE_BRAKE);
}

void drive_train::tare(){
    front_left_drive.tare_position(); 
    back_left_drive.tare_position();
    front_right_drive.tare_position(); 
    back_right_drive.tare_position();

}

double drive_train::get_left_position(){
    return (front_left_drive.get_position() + back_left_drive.get_position()) / 2.0;
}
double drive_train::get_right_position(){
    return (front_right_drive.get_position() + back_right_drive.get_position()) / 2.0;
}

void drive_train::movePID(double target_drive, double target_turn) {
	//convert cm to ticks
	float conversion_factor = 16.121; //removed negative
	target_drive = target_drive * conversion_factor;

    // Make brake() apply active braking instead of letting the drivetrain coast.

	drive_train::brake();

    // 1. PID Constants (Drive constants can stay similar, Turn constants need experimental tuning!)
    double drive_kP = 0.6;  double drive_kD = 0.05;
    double turn_kP = 2;   double turn_kD = 0.1; // Tune these separately! 0.1 and 2

    // 2. Tracking Variables
    double drive_error = 0; double drive_prev_error = 0; double drive_derivative = 0;
    double turn_error = 0;  double turn_prev_error = 0;  double turn_derivative = 0;

    // Reset motor encoders
    drive_train::tare();

    // Stop once both targets are reached, or after five seconds if the robot
    // cannot reach them (for example, if a wheel is blocked).
    const std::uint32_t timeout_ms = 5000;
    const std::uint32_t start_time = pros::millis();
    bool reached_target = false;

    // 3. Begin Control Loop
    while (pros::millis() - start_time < timeout_ms) {
        // Capture current positioning values
        double current_left = drive_train::get_left_position();
        double current_right = drive_train::get_right_position();

        // Drive calculation: Average position of both sides
        double current_drive = (current_left + current_right) / 2.0;
        drive_error = target_drive - current_drive;
        drive_derivative = drive_error - drive_prev_error;
        drive_prev_error = drive_error;

        // Turn calculation: Difference between left and right sides
        double current_turn = imu.get_rotation(); 
        turn_error = target_turn - current_turn;
        turn_derivative = turn_error - turn_prev_error;
        turn_prev_error = turn_error;

        // Compute power values
        // The derivative is the change in error. Adding it damps the output
        // as the error shrinks; subtracting it would increase the overshoot.
        double drive_power = (drive_error * drive_kP) + (drive_derivative * drive_kD);
        double turn_power = (turn_error * turn_kP) + (turn_derivative * turn_kD);

        //Restrictions
        if (drive_power > 127) drive_power = 127;
        if (drive_power < -127) drive_power = -127;
        if (turn_power > 160) turn_power = 160;
        if (turn_power < -160) turn_power = -160;

        // Mix the powers to create differential steering
        double left_power = drive_power + turn_power;
        double right_power = drive_power - turn_power;

        // Cap motor voltage boundaries to PROS limits (-127 to 127)
        if (left_power > 127) left_power = 127;
        if (left_power < -127) left_power = -127;
        if (right_power > 127) right_power = 127;
        if (right_power < -127) right_power = -127;

        // Assign mixed voltages to the motors
       drive_train::leftMotors(left_power);
	   drive_train::rightMotors(right_power);

        // 4. Exit when both the drive and turn targets are close enough.
        if (std::abs(drive_error) < 19 && std::abs(turn_error) < 5) {
            reached_target = true;
            break;
        }

        pros::delay(20);
     }

    // 5. Clean Stop
	drive_train::brake();
	
    if (!reached_target) {
        pros::lcd::set_text(1, "PID TIMEOUT: check sensors");
    }
}
