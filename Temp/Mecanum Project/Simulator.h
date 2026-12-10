#ifndef SIMULATOR_H
#define SIMULATOR_H

#include "Car.h"
#include <fstream>

#define GRID_X 100
#define GRID_Y 30



/*
 * Simulator
 * ---------
 * Manages the terminal-based simulation loop and user interaction for the
 * four-wheel mecanum car model.
 * In this simplified model we track:
 *  - the simulated Car instance (motors, camera, position, and heading)
 *  - whether the simulation loop is currently running
 */
class Simulator {
public:
    struct move {
        char movement;
        int speed;
        double duration;
    };

private:
    double x;
    double y;
    double heading;
    std::ofstream logfile;
    move* path = nullptr;
    int moveCount = 0;


public:
    // Default constructor
    Simulator();

    // Frees the dynamically allocated path array
    ~Simulator();

    void updatePosition(double steps, double dThetaDeg, double strafeSteps);

    void drawLab(char (*arr)[50], int length, Car* car);

    void logMovement(char movement, int speed, double duration);

    void readLoggedMovements();

    const move* getPath() const;

    int getMoveCount() const;

    // Displays current car telemetry and camera status
    void printStatus() const;
};

#endif // SIMULATOR_H