#ifndef MOTOR_H
#define MOTOR_H

#include <string>

// Direction state for a single DC motor driven by an L298N driver
enum class MotorDirection {
    STOP,
    FORWARD,
    BACKWARD
};

/*
 * Motor
 * -----
 * Represents a single DC motor driven by an L298N driver.
 * Tracks the motor's name, speed percentage [-100, 100], rotation
 * direction, and enabled state.
 */
class Motor {
private:
    std::string name;         // Human-readable wheel/motor label
    int speedPercent;         // Speed percentage in [-100, 100]
    MotorDirection direction; // Current rotation direction
    bool enabled;             // Whether the motor is enabled

public:
    // Default constructor
    Motor();

    // Parameterized constructor
    explicit Motor(const std::string& motorName);

    // Sets motor speed clamped to [-100, 100]
    void setSpeed(int newSpeedPercent);

    // Sets motor rotation direction
    void setDirection(MotorDirection newDirection);

    // Stops the motor
    void stop();

    // Returns current speed percentage
    int getSpeed() const;

    // Returns current rotation direction
    MotorDirection getDirection() const;

    // Enables or disables the motor
    void enable();
    void disable();

    // Returns whether the motor is enabled
    bool isEnabled() const;

    // Returns the motor's name
    std::string getName() const;
};

#endif // MOTOR_H