#ifndef CAR_H
#define CAR_H

#include "Motor.h"
#include "Camera.h"

/*
- Car
- ---
- Represents a simulated four-wheel mecanum car combining drive motors
- and a camera module for terminal-based movement and inspection testing.
- In this simplified model we track:
-  - individual mecanum wheel motor states (front-left, front-right, rear-left, rear-right)
-  - simulated position (x, y) and heading angle
-  - attached camera module state
 */
class Car {
private:
    Motor frontLeft;     // Front-left mecanum wheel motor
    Motor frontRight;    // Front-right mecanum wheel motor
    Motor rearLeft;      // Rear-left mecanum wheel motor
    Motor rearRight;     // Rear-right mecanum wheel motor
    Camera camera;       // Camera module
    double posX;         // X position
    double posY;         // Y position
    double heading;      // Heading angle in degrees
    bool movingBackward; // True if the car is moving backward

public:
    // Default constructor
    Car();

    bool executeMovement(char movement, int speed);
    
    // Move forward
    void moveForward(int speed);

    // Move backward
    void moveBackward(int speed);

    // Turn left smoothly while moving forward or backward
    void turnLeft(int speed);

    // Turn right smoothly while moving forward or backward
    void turnRight(int speed);

    // Strafe left
    void strafeLeft(int speed);

    // Strafe right
    void strafeRight(int speed);

    // Rotate in place clockwise
    void rotateClockwise(int speed);

    // Rotate in place counter-clockwise
    void rotateCounterClockwise(int speed);

    // Stop all four wheel motors
    void stop();

    // Start the camera
    void startCamera();

    // Stop the camera
    void stopCamera();

    // Toggle the camera streaming state
    void toggleCamera();

    // Capture a frame at the car's current position
    void captureCameraFrame();

    // Get x coordinate
    double getX() const;

    // Get y coordinate
    double getY() const;

    // Get heading
    double getHeading() const;

    // Enable all wheel motors for movement
    void enableMovement();

    // Stop and disable all wheel motors
    void disableMovement();

    // Update the car's position and heading based on movement deltas
    void updatePosture(double dx, double dy, double dheading);

    // Camera module (Read only)
    const Camera& getCamera() const;
};

#endif // CAR_H