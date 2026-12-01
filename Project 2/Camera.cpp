#include "Camera.h"
#include <iostream>

// Default constructor
Camera::Camera() {
    streaming = false;
    frameCount = 0;
}

// Start streaming
void Camera::startStreaming() {
    streaming = true;
    std::cout << "[Camera] Streaming started.\n";
}

// Stop streaming
void Camera::stopStreaming() {
    streaming = false;
    std::cout << "[Camera] Streaming stopped.\n";
}

// Capture a frame at coordinates (x, y)
void Camera::captureFrame(int x, int y) {
    std::cout << "[Camera] Capturing frame " << frameCount
              << " at (" << x << ", " << y << ")\n";
}

// Checks if the camera is currently streaming
bool Camera::isStreaming() const {
    return streaming;
}

// Gets the total frames captured so far
int Camera::getFrameCount() const {
    return frameCount;
}