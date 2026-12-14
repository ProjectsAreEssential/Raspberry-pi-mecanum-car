#include "Car.h"

// Default constructor
Car::Car() {
    frontLeft = Motor("Front-left");
    frontRight = Motor("Front-right");
    rearLeft = Motor("Rear-left");
    rearRight = Motor("Rear-right");
    camera = Camera();
}

// Determines Cars actions based on movement state and speed.
bool Car::executeMovement(char movement, int speed) {
    switch (movement) {
        case 'w': {
            moveForward(speed);
            break;
        }
        case 'a': {
            turnLeft(speed);
            break;
        }
        case 's': {
            moveBackward(speed);
            break;
        }
        case 'd': {
            turnRight(speed);
            break;
        }
        case 'q': {
            strafeLeft(speed);
            break;
        }
        case 'e': {
            strafeRight(speed);
            break;
        }
        case 'f': {
            stop();
            break;
        }
        default:
            return false;
    }
    return true;
}

// Move forward
void Car::moveForward(int speed) {
    enableMovement();

    frontLeft.setSpeed(speed);
    frontRight.setSpeed(speed);
    rearLeft.setSpeed(speed);
    rearRight.setSpeed(speed);
}

// Move backward
void Car::moveBackward(int speed) {
    enableMovement();

    frontLeft.setSpeed(speed *= -1);
    frontRight.setSpeed(speed *= -1);
    rearLeft.setSpeed(speed *= -1);
    rearRight.setSpeed(speed *= -1);
}

// Turn left (tank turn)
void Car::turnLeft(int speed) {
    enableMovement();

    frontLeft.setSpeed(speed *= -1);
    rearLeft.setSpeed(speed *= -1);
    frontRight.setSpeed(speed);
    rearRight.setSpeed(speed);
}

// Turn right (tank turn)
void Car::turnRight(int speed) {
    enableMovement();

    frontLeft.setSpeed(speed);
    rearLeft.setSpeed(speed);
    frontRight.setSpeed(speed *= -1);
    rearRight.setSpeed(speed *= -1);
}

// Strafe left
void Car::strafeLeft(int speed) {
    enableMovement();

    frontLeft.setSpeed(speed *= -1);
    frontRight.setSpeed(speed);
    rearLeft.setSpeed(speed);
    rearRight.setSpeed(speed *= -1);
}

// Strafe right
void Car::strafeRight(int speed) {
    enableMovement();

    frontLeft.setSpeed(speed);
    frontRight.setSpeed(speed *= -1);
    rearLeft.setSpeed(speed *= -1);
    rearRight.setSpeed(speed);
}

// Stop all four wheel motors
void Car::stop() {
    disableMovement();
}

// Start the camera
void Car::startCamera() {
    camera.startStreaming();
}

// Stop the camera
void Car::stopCamera() {
    camera.stopStreaming();
}

// Toggle the camera streaming state
void Car::toggleCamera() {
    if (camera.isStreaming()) {
        camera.stopStreaming();
    } else {
        camera.startStreaming();
    }
}

// Captures Camera Frame based on simulated position.
std::string Car::captureCameraFrame(double x, double y) {
    return camera.captureFrame(x, y);
}

// Enables all motors
void Car::enableMovement() {
    frontLeft.enable();
    frontRight.enable();
    rearLeft.enable();
    rearRight.enable();
}

// Disables all motors
void Car::disableMovement() {
    frontLeft.stop();
    frontRight.stop();
    rearLeft.stop();
    rearRight.stop();
}

// Camera module (Read only)
const Camera& Car::getCamera() const {
    return camera;
}