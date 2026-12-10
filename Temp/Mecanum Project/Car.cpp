#include "Car.h"
#include <cmath>

const double DEG_TO_RAD = M_PI / 180.0;   // Conversion factor from degrees to radians
const double DISTANCE_SCALE = 0.1;        // Arbitrary scale factor for distance calculation
const double HEADING_SCALE = 0.25;        // Arbitrary scale factor for heading change
const double FULL_CIRCLE_DEGREES = 360.0; // Full circle in degrees

// Default constructor
Car::Car() {
    frontLeft = Motor("Front-left");
    frontRight = Motor("Front-right");
    rearLeft = Motor("Rear-left");
    rearRight = Motor("Rear-right");
    camera = Camera();
    posX = 0.0;
    posY = 0.0;
    heading = 0.0;
    movingBackward = false;
}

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
    movingBackward = false;

    enableMovement();

    frontLeft.setDirection(MotorDirection::FORWARD);
    frontRight.setDirection(MotorDirection::FORWARD);
    rearLeft.setDirection(MotorDirection::FORWARD);
    rearRight.setDirection(MotorDirection::FORWARD);

    frontLeft.setSpeed(speed);
    frontRight.setSpeed(speed);
    rearLeft.setSpeed(speed);
    rearRight.setSpeed(speed);

    double radians = heading * DEG_TO_RAD;
    double step = frontLeft.getSpeed() * DISTANCE_SCALE;
    posX += step * std::cos(radians);
    posY += step * std::sin(radians);

}

// Move backward
void Car::moveBackward(int speed) {
    movingBackward = true;

    enableMovement();

    frontLeft.setDirection(MotorDirection::BACKWARD);
    frontRight.setDirection(MotorDirection::BACKWARD);
    rearLeft.setDirection(MotorDirection::BACKWARD);
    rearRight.setDirection(MotorDirection::BACKWARD);

    frontLeft.setSpeed(speed);
    frontRight.setSpeed(speed);
    rearLeft.setSpeed(speed);
    rearRight.setSpeed(speed);

    double radians = heading * DEG_TO_RAD;
    double step = frontLeft.getSpeed() * DISTANCE_SCALE;
    posX -= step * std::cos(radians);
    posY -= step * std::sin(radians);
}

// Turn left smoothly while moving forward or backward
void Car::turnLeft(int speed) {

    enableMovement();

    MotorDirection dir = movingBackward ? MotorDirection::BACKWARD : MotorDirection::FORWARD;
    frontLeft.setDirection(dir);
    frontRight.setDirection(dir);
    rearLeft.setDirection(dir);
    rearRight.setDirection(dir);

    int innerSpeed = speed / 2;
    frontLeft.setSpeed(innerSpeed);
    rearLeft.setSpeed(innerSpeed);
    frontRight.setSpeed(speed);
    rearRight.setSpeed(speed);

    double avgSpeed = (innerSpeed + speed) / 2.0;
    double step = avgSpeed * DISTANCE_SCALE;
    double radians = heading * DEG_TO_RAD;

    if (movingBackward) {
        posX -= step * std::cos(radians);
        posY -= step * std::sin(radians);
        heading -= (speed - innerSpeed) * HEADING_SCALE;
        while (heading < 0.0) {
            heading += FULL_CIRCLE_DEGREES;
        }
    } else {
        posX += step * std::cos(radians);
        posY += step * std::sin(radians);
        heading += (speed - innerSpeed) * HEADING_SCALE;
        while (heading >= FULL_CIRCLE_DEGREES) {
            heading -= FULL_CIRCLE_DEGREES;
        }
    }
}

// Turn right smoothly while moving forward or backward
void Car::turnRight(int speed) {

    enableMovement();

    MotorDirection dir = movingBackward ? MotorDirection::BACKWARD : MotorDirection::FORWARD;
    frontLeft.setDirection(dir);
    frontRight.setDirection(dir);
    rearLeft.setDirection(dir);
    rearRight.setDirection(dir);

    int innerSpeed = speed / 2;
    frontLeft.setSpeed(speed);
    rearLeft.setSpeed(speed);
    frontRight.setSpeed(innerSpeed);
    rearRight.setSpeed(innerSpeed);

    double avgSpeed = (innerSpeed + speed) / 2.0;
    double step = avgSpeed * DISTANCE_SCALE;
    double radians = heading * DEG_TO_RAD;

    if (movingBackward) {
        posX -= step * std::cos(radians);
        posY -= step * std::sin(radians);
        heading += (speed - innerSpeed) * HEADING_SCALE;
        while (heading >= FULL_CIRCLE_DEGREES) {
            heading -= FULL_CIRCLE_DEGREES;
        }
    } else {
        posX += step * std::cos(radians);
        posY += step * std::sin(radians);
        heading -= (speed - innerSpeed) * HEADING_SCALE;
        while (heading < 0.0) {
            heading += FULL_CIRCLE_DEGREES;
        }
    }
}

// Strafe left
void Car::strafeLeft(int speed) {
    movingBackward = false;

    enableMovement();

    frontLeft.setDirection(MotorDirection::BACKWARD);
    frontRight.setDirection(MotorDirection::FORWARD);
    rearLeft.setDirection(MotorDirection::FORWARD);
    rearRight.setDirection(MotorDirection::BACKWARD);

    frontLeft.setSpeed(speed);
    frontRight.setSpeed(speed);
    rearLeft.setSpeed(speed);
    rearRight.setSpeed(speed);

    double radians = heading * DEG_TO_RAD;
    double step = frontLeft.getSpeed() * DISTANCE_SCALE;
    posX -= step * std::sin(radians);
    posY += step * std::cos(radians);
}

// Strafe right
void Car::strafeRight(int speed) {
    movingBackward = false;

    enableMovement();

    frontLeft.setDirection(MotorDirection::FORWARD);
    frontRight.setDirection(MotorDirection::BACKWARD);
    rearLeft.setDirection(MotorDirection::BACKWARD);
    rearRight.setDirection(MotorDirection::FORWARD);

    frontLeft.setSpeed(speed);
    frontRight.setSpeed(speed);
    rearLeft.setSpeed(speed);
    rearRight.setSpeed(speed);

    double radians = heading * DEG_TO_RAD;
    double step = frontLeft.getSpeed() * DISTANCE_SCALE;
    posX += step * std::sin(radians);
    posY -= step * std::cos(radians);
}

// Rotate in place clockwise
void Car::rotateClockwise(int speed) {
    movingBackward = false;

    enableMovement();

    frontLeft.setDirection(MotorDirection::FORWARD);
    frontRight.setDirection(MotorDirection::BACKWARD);
    rearLeft.setDirection(MotorDirection::FORWARD);
    rearRight.setDirection(MotorDirection::BACKWARD);

    frontLeft.setSpeed(speed);
    frontRight.setSpeed(speed);
    rearLeft.setSpeed(speed);
    rearRight.setSpeed(speed);

    heading -= frontLeft.getSpeed() * HEADING_SCALE;
    while (heading < 0.0) {
        heading += FULL_CIRCLE_DEGREES;
    }
}

// Rotate in place counter-clockwise
void Car::rotateCounterClockwise(int speed) {
    movingBackward = false;

    enableMovement();

    frontLeft.setDirection(MotorDirection::BACKWARD);
    frontRight.setDirection(MotorDirection::FORWARD);
    rearLeft.setDirection(MotorDirection::BACKWARD);
    rearRight.setDirection(MotorDirection::FORWARD);

    frontLeft.setSpeed(speed);
    frontRight.setSpeed(speed);
    rearLeft.setSpeed(speed);
    rearRight.setSpeed(speed);

    heading += frontLeft.getSpeed() * HEADING_SCALE;
    while (heading >= FULL_CIRCLE_DEGREES) {
        heading -= FULL_CIRCLE_DEGREES;
    }
}

// Stop all four wheel motors
void Car::stop() {
    movingBackward = false;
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

// Capture a frame at the car's current position
void Car::captureCameraFrame() {
    camera.captureFrame(posX, posY);
}

// Get x coordinate
double Car::getX() const {
    return posX;
}

// Get y coordinate
double Car::getY() const {
    return posY;
}

// Get heading
double Car::getHeading() const {
    return heading;
}

void Car::enableMovement() {
    frontLeft.enable();
    frontRight.enable();
    rearLeft.enable();
    rearRight.enable();
}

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