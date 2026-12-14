#include "Camera.h"
#include <iostream>
#include <string>

// Default constructor
Camera::Camera() {
    streaming = false;
    frameCount = 0;
}

// Start streaming
void Camera::startStreaming() {
    streaming = true;
}

// Stop streaming
void Camera::stopStreaming() {
    streaming = false;
}

// Capture a frame at coordinates (x, y)
std::string Camera::captureFrame(double x, double y) {
    frameCount++;
    std::string s = std::string("Camera Streaming: ") + (isStreaming() ? "Enabled" : "Disabled")
              + "; Capturing frame " + std::to_string(frameCount)
              + " at (" + std::to_string(x) + ", " + std::to_string(y) + ")";
    return s;
}

// Check if the camera is currently streaming
bool Camera::isStreaming() const {
    return streaming;
}

// Get the total frames captured so far
int Camera::getFrameCount() const {
    return frameCount;
}