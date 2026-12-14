#include "Motor.h"

// Default constructor
Motor::Motor() : Motor("Unnamed") {}

// Parameterized constructor
Motor::Motor(const std::string& motorName) {
    name = motorName;
    speedPercent = 0;
    enabled = false;
}

// Sets motor speed clamped to [-100, 100]
void Motor::setSpeed(int newSpeedPercent) {
    if (!enabled) {
        speedPercent = 0;
        return;
    }

    if (newSpeedPercent > 100) {
        speedPercent = 100;
    } else if (newSpeedPercent < -100) {
        speedPercent = -100;
    } else {
        speedPercent = newSpeedPercent;
    }
}

// Stops the motor
void Motor::stop() {
    speedPercent = 0;
}

// Returns current speed percentage
int Motor::getSpeed() const {
    return speedPercent;
}

// Enables the motor
void Motor::enable() {
    enabled = true;
}

// Disables the motor
void Motor::disable() {
    enabled = false;
    speedPercent = 0;
}

// Returns whether the motor is enabled
bool Motor::isEnabled() const {
    return enabled;
}

// Returns the motor's name
std::string Motor::getName() const {
    return name;
}