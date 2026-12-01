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

    // Set the motor speed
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
            direction = MotorDirection::STOP; // Zero speed means stop
        }
    }

    // Set the motor direction
    void Motor::setDirection(MotorDirection newDirection) {
        if (!enabled) {
            direction = MotorDirection::STOP;
            speedPercent = 0;
            return;
        }

        direction = newDirection;
    
        if (direction == MotorDirection::STOP) {
            speedPercent = 0; // If direction is STOP, speed should be zero
        }
    }

    // Stop the motor
    void Motor::stop() {
        speedPercent = 0;
        direction = MotorDirection::STOP;
    }

    // Get the current speed
    int Motor::getSpeed() const {
        return speedPercent;
    }

    // Get the current direction
    MotorDirection Motor::getDirection() const {
        return direction;
    }

    // Enable / Disable the motor
    void Motor::enable() {
        enabled = true;
    }

    void Motor::disable() {
        enabled = false;
        speedPercent = 0;
        direction = MotorDirection::STOP;
    }

    // Checks if the motor is enabled
    bool Motor::isEnabled() const {
        return enabled;
    }

    // Gets the motor name
    std::string Motor::getName() const {
        return name;
    }