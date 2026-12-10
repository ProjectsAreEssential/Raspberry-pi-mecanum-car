#include "Simulator.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cmath>

using namespace std;

#define GRID_X 100
#define GRID_Y 30
#define LAB_WIDTH 15
#define LAB_LENGTH 50

const double DEG_TO_RAD = M_PI / 180.0;
const double FULL_CIRCLE_DEGREES = 360.0;

Simulator::Simulator() {
    x = 1.0;
    y = 1.0;
    heading = 0.0;
    path = nullptr;
    moveCount = 0;
}

Simulator::~Simulator() {
    delete[] path;
    path = nullptr;
}

const Simulator::move* Simulator::getPath() const {
    return path;
}

int Simulator::getMoveCount() const {
    return moveCount;
}

void Simulator::drawLab(char (*labArray)[LAB_LENGTH], int length, Car* car) {
    int carRow = LAB_WIDTH - 1 - static_cast<int>(round(y));
    int carCol = static_cast<int>(round(x));

    for (int i = 0; i < length; i++) {
        if (i == 0 || i == 44 || i == 47 || i == length - 1) {
            cout << "|";
        } else cout << "-";
    }
    cout << endl;
    for (int i = 0; i < LAB_WIDTH; i++) {
        for (int j = 0; j < length; j++) {
            if (j == 0 || j == length - 1) cout << "|";
            else if (i == carRow && j == carCol) cout << "C";
            else cout << labArray[i][j];
        }
        cout << endl;
    }

    for (int i = 0; i < length; i++) {
        if (i == 0 || i == 22 || i == 27 || i == length - 1) {
            cout << "|";
        } else cout << "-";
    }
    cout << endl;
}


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

void Simulator::logMovement(char movement, int speed, double duration) {
    ofstream outputFile("logged_movements.txt", ios::app);
    outputFile << movement << "," << speed << "," << duration << endl;
}

void Simulator::readLoggedMovements() {
    ifstream inputFile("logged_movements.txt");
    if (!inputFile) {
        cerr << "File Not Found!!!!!!" << endl;
        return;
    }

    string line;
    move* temp = path;
    while (getline(inputFile, line)) {
        if (line.empty()) continue;

        string movementInput, speedInput, durationInput;

        stringstream ss(line);
        getline(ss, movementInput, ',');
        getline(ss, speedInput, ',');
        getline(ss, durationInput);

        move m;
        m.movement = movementInput[0];
        m.speed = stoi(speedInput);
        m.duration = stod(durationInput);
        *temp = m;
        temp++;
        moveCount++;

    }
}