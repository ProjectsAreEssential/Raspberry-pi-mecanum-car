#ifndef CAR_H
#define CAR_H

#include "Motor.h"
#include "Camera.h"

/*
- Car
- ####
- Abstracts the four-wheel mecanum car, combining drive motors
- and a camera module for terminal-based movement and inspection testing.
- The class tracks:
-  - individual mecanum wheel motor states (front-left, front-right, rear-left, rear-right)
-  - attached camera module state
 */
class Car {
private:
    Motor frontLeft;     // Front-left mecanum wheel motor
    Motor frontRight;    // Front-right mecanum wheel motor
    Motor rearLeft;      // Rear-left mecanum wheel motor
    Motor rearRight;     // Rear-right mecanum wheel motor
    Camera camera;       // Camera module

public:
    // Default constructor
    Car();

    // Determines Cars actions based on movement state and speed.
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

    // Captures Camera Frame based on simulated position.
    std::string captureCameraFrame(double x, double y);

    // Enable all wheel motors for movement
    void enableMovement();

    // Stop and disable all wheel motors
    void disableMovement();

    // Camera module (Read only)
    const Camera& getCamera() const;
};

#endif