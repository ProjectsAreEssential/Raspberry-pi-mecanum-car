#ifndef SIMULATOR_H
#define SIMULATOR_H

#include "Car.h"

#define GRID_X 100 // Simulated lab grid width
#define GRID_Y 30  // Simulated lab grid height

/*
- Simulator
- ---------
- Manages grid-based position tracking, ASCII lab rendering, and movement
- logging/playback for the four-wheel mecanum car model.
- Tracks:
-  - simulated x/y coordinates and heading angle
-  - dynamically loaded path entries and movement count
 */
class Simulator {
public:
    // Represents a single logged or replayed movement entry
    struct move {
        char movement;   // Command character (w, a, s, d, q, e, f)
        int speed;       // Motor speed percentage (0-100)
        double duration; // Movement duration in seconds
    };

private:
    double x;             // Simulated X coordinate
    double y;             // Simulated Y coordinate
    double heading;       // Simulated heading angle in degrees
    move* path = nullptr; // Dynamically allocated array of loaded moves
    int moveCount = 0;    // Number of moves currently stored in path

public:
    // Default constructor
    Simulator();

    // Frees the dynamically allocated path array
    ~Simulator();

    // Updates simulated position and heading from step counts and angle delta
    void updatePosition(double steps, double dThetaDeg, double strafeSteps);

    // Renders the ASCII lab grid and current car position
    void drawLab(char (*arr)[50], int length);

    // Appends a movement entry with speed and duration to logged_movements.txt
    void logMovement(char movement, int speed, double duration);

    // Reads logged movements from disk into the dynamically allocated path array
    void readLoggedMovements();

    // Returns read-only pointer to the loaded movement array
    const move* getPath() const;

    // Returns the number of moves loaded in path
    int getMoveCount() const;
};

#endif // SIMULATOR_H