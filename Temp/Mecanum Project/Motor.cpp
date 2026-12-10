#include "Motor.h"

// Default constructor
Motor::Motor() : Motor("Unnamed") {}

// Parameterized constructor
Motor::Motor(const std::string& motorName) {
    name = motorName;
    speedPercent = 0;
    direction = MotorDirection::STOP;
    enabled = false;
}

// Sets motor speed clamped to [-100, 100]
void Motor::setSpeed(int newSpeedPercent) {
    if (!enabled) {
        speedPercent = 0;
        direction = MotorDirection::STOP;
        return;
    }

    if (newSpeedPercent > 100) {
        speedPercent = 100;
    } else if (newSpeedPercent < -100) {
        speedPercent = -100;
    } else {
        speedPercent = newSpeedPercent;
    }

    if (speedPercent == 0) {
        direction = MotorDirection::STOP;
    }
}

// Sets motor rotation direction
void Motor::setDirection(MotorDirection newDirection) {
    if (!enabled) {
        direction = MotorDirection::STOP;
        speedPercent = 0;
        return;
    }

    direction = newDirection;

    if (direction == MotorDirection::STOP) {
        speedPercent = 0;
    }
}

// Stops the motor
void Motor::stop() {
    speedPercent = 0;
    direction = MotorDirection::STOP;
}

// Returns current speed percentage
int Motor::getSpeed() const {
    return speedPercent;
}

// Returns current rotation direction
MotorDirection Motor::getDirection() const {
    return direction;
}

// Enables the motor
void Motor::enable() {
    enabled = true;
}

// Disables the motor
void Motor::disable() {
    enabled = false;
    speedPercent = 0;
    direction = MotorDirection::STOP;
}

// Returns whether the motor is enabled
bool Motor::isEnabled() const {
    return enabled;
}

// Returns the motor's name
std::string Motor::getName() const {
    return name;
}