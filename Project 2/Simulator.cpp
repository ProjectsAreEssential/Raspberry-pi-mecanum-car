#include "Simulator.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cmath>

using namespace std;

#define GRID_X 100      // Simulated lab grid width
#define GRID_Y 30       // Simulated lab grid height
#define LAB_WIDTH 15    // Rendered ASCII grid row count
#define LAB_LENGTH 50   // Rendered ASCII grid column count

const double DEG_TO_RAD = M_PI / 180.0;   // Degrees-to-radians conversion factor
const double FULL_CIRCLE_DEGREES = 360.0; // Full rotation angle in degrees

// Initializes simulator coordinates at (1, 1) facing 0 degrees with an empty path
Simulator::Simulator() {
    x = 1.0;
    y = 1.0;
    heading = 0.0;
    path = nullptr;
    moveCount = 0;
}

// Releases dynamically allocated movement path memory
Simulator::~Simulator() {
    delete[] path;
    path = nullptr;
}

// Returns read-only pointer to the loaded movement sequence
const Simulator::move* Simulator::getPath() const {
    return path;
}

// Returns the number of valid movements loaded into path
int Simulator::getMoveCount() const {
    return moveCount;
}

// Renders the bordered ASCII lab grid and marks the car's current grid cell
void Simulator::drawLab(char (*labArray)[LAB_LENGTH], int length) {
    int carRow = LAB_WIDTH - 1 - static_cast<int>(round(y));
    int carCol = static_cast<int>(round(x));

    // Top border with column markers
    for (int i = 0; i < length; i++) {
        if (i == 0 || i == 44 || i == 47 || i == length - 1) {
            cout << "|";
        } else cout << "-";
    }
    cout << endl;

    // Grid interior rows with left/right walls and 'C' car marker
    for (int i = 0; i < LAB_WIDTH; i++) {
        for (int j = 0; j < length; j++) {
            if (j == 0 || j == length - 1) cout << "|";
            else if (i == carRow && j == carCol) cout << "C";
            else cout << labArray[i][j];
        }
        cout << endl;
    }

    // Bottom border with column markers
    for (int i = 0; i < length; i++) {
        if (i == 0 || i == 22 || i == 27 || i == length - 1) {
            cout << "|";
        } else cout << "-";
    }
    cout << endl;
}

// Normalizes heading into [0, 360) and updates simulated (x, y) position
void Simulator::updatePosition(double steps, double dThetaDeg, double strafeSteps) {
    heading += dThetaDeg;
    while (heading >= FULL_CIRCLE_DEGREES) {
        heading -= FULL_CIRCLE_DEGREES;
    }
    while (heading < 0.0) {
        heading += FULL_CIRCLE_DEGREES;
    }

    double radians = heading * DEG_TO_RAD;
    x += steps * cos(radians) - strafeSteps * sin(radians);
    y += steps * sin(radians) + strafeSteps * cos(radians);
}

// Appends a single movement, speed, and duration record to logged_movements.txt
void Simulator::logMovement(char movement, int speed, double duration) {
    ofstream outputFile("logged_movements.txt", ios::app);
    outputFile << movement << "," << speed << "," << duration << endl;
}

// Reads CSV movement records from logged_movements.txt into a dynamically grown array
void Simulator::readLoggedMovements() {
    ifstream inputFile("logged_movements.txt");
    if (!inputFile) {
        cerr << "File Not Found!!!!!!" << endl;
        return;
    }

    // Reset any previously loaded path before reading from disk
    delete[] path;
    path = nullptr;
    moveCount = 0;
    int capacity = 0;

    string line;
    while (getline(inputFile, line)) {
        if (line.empty()) continue;

        string movementInput, speedInput, durationInput;
        stringstream ss(line);
        if (!getline(ss, movementInput, ',') ||
            !getline(ss, speedInput, ',') ||
            !getline(ss, durationInput)) {
            continue;
        }

        // Grow heap buffer geometrically when current capacity is full
        if (moveCount == capacity) {
            int newCapacity = (capacity == 0) ? 8 : capacity * 2;
            move* grown = new move[newCapacity];
            for (int i = 0; i < moveCount; i++) {
                grown[i] = path[i];
            }
            delete[] path;
            path = grown;
            capacity = newCapacity;
        }

        path[moveCount].movement = movementInput[0];
        path[moveCount].speed = stoi(speedInput);
        path[moveCount].duration = stod(durationInput);
        moveCount++;
    }
}