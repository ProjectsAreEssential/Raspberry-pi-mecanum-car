#include "Car.h"
#include "Simulator.h"
#include "Motor.h"
#include <iostream>
#include <thread>
#include <sstream>
#include <string>
#include <chrono>
#include <fstream>
#include <limits>

using namespace std;

// Stores the active menu selection from the main loop.
int cmd;

// Clears the terminal screen, then resets the scroll and cursor regions.
void clearScreen() {
    cout << "\033[r\033[2J\033[3J\033[H" << flush;
}

// Clears input stream error flags and any leftover characters on the line.
void clearBuffer() {
    cin.clear();
    cin.ignore(std::numeric_limits<streamsize>::max(), '\n');
}

// Displays the top-level menu and reads the user's choice.
void mainMenu() {
    clearScreen();

    cout << " ========== Mecanum Car Project ==========" << endl << endl;
    cout << "About [0]" << endl;
    cout << "Simulated Environment [1]" << endl;
    cout << "Wired Control (Simulation) [2]" << endl;
    cout << "Wireless Control [3]" << endl;
    cout << "Autonomous Drive [4]" << endl;
    cout << "Exit [-1]" << endl << endl;
    cout << "Selection: ";
    cin >> cmd;
    clearBuffer();
}

// Shows project overview information from the README file.
void about() {
    clearScreen();

    cout << " ======== About the Mecanum Car Project ======== " << endl << endl;

    ifstream readmeFile("README.txt");
    if (!readmeFile) {
        cout << "README.txt not found." << endl;
    } else {
        string line;
        while (getline(readmeFile, line)) {
            cout << line << endl;
        }
    }

    cout << "Press Any Key to continue to the main menu..." << endl;

    cin.get();
}

// Prints available teleoperation commands and input format.
void controlsHeading() {
    clearScreen();

    cout << " ======= Wired Control ======= " << endl << endl;
    cout << "Controls: Forward [w], Backwards [s], Stop[f], Turn(Left) [a], Turn(Right) [d]," << endl
         << "          Strafe(Left) [q], Strafe(Right) [e], Camera toggle(on/off)[c], Exit[/bye]" << endl
         << "Format:   movement, speed (0-100)    e.g. w, 60" << endl;
    cout << "\033[7;r";
    cout << "\033[7;1H";
}

// Prints Autonomous commands in process.
void autonomousHeading() {
    clearScreen();

    cout << " ======= Autonomous Control ======= " << endl;
    cout << "Press Any Key to stop Autonomous run and return to the main menu..." << endl << endl;
    cout << "\033[3;r";
    cout << "\033[3;1H";
}

// Prints the lab simulation header and sets the scrolling region below it.
void simulationHeading() {
    clearScreen();
    cout << " ================ Lab Simulation ================ " << endl;
    cout << "Controls: Forward [w], Backwards [s], Turn(Left) [a], Turn(Right) [d]," << endl
         << "          Strafe(Left) [q], Strafe(Right) [e], Camera toggle(on/off)[c], Exit[/bye]" << endl
         << "Format:   speed, steps (1-15), movement    e.g. 50, 10, w; camera toggle: 0, 0, c" << endl;
}

// Runs grid-based lab simulation using step counts and 90-degree turns.
void simulation(Car* car, Simulator* sim) {
    simulationHeading();

    char const delimiter = ',';
    string speedInput, stepsInput, movement, sel;
    // Initialize empty ASCII lab grid before first render
    char labArray[LAB_WIDTH][LAB_LENGTH];
    for (int i = 0; i < LAB_WIDTH; i++) {
        for (int j = 0; j < LAB_LENGTH; j++) {
            labArray[i][j] = ' ';
        }
    }

    cout << "\033[6;1H" << "\033[K" << car->captureCameraFrame(sim->getX(), sim->getY());
    cout << "\033[7;1H";
    sim->drawLab(labArray, LAB_LENGTH);
    cout << "\033[25;1H" << "\033[K" << "[Speed, Steps, Direction] >> ";
    while (getline(cin, sel)) {
        if (sel == "/bye") {
            break;
        }

        stringstream ss(sel);
        if (getline(ss, speedInput, delimiter) && getline(ss, stepsInput, delimiter) && getline(ss >> ws, movement) &&
                  (stoi(stepsInput) <= 15)) {

            int speed = stoi(speedInput);
            double steps = stod(stepsInput);

            if (movement[0] == 'c') {
                car->toggleCamera();
            } else if (car->executeMovement(movement[0], speed)) {
                sim->applySteps(movement[0], steps);
                car->stop();
            } else {
                cout << "Invalid choice for Direction. Try Again..." << endl;
            }
        }

        cout << "\033[6;1H" << "\033[K" << car->captureCameraFrame(sim->getX(), sim->getY());
        cout << "\033[7;1H";
        sim->drawLab(labArray, LAB_LENGTH);
        cout << "\033[25;1H" << "\033[K";
        cout << "[Speed, Steps, Direction] >> ";
    }
}

// Executes direct car commands, toggles camera streaming, and logs movement durations.
void carControl(Car* car, Simulator* sim) {
    controlsHeading();

    char const delimiter = ',';
    string movement, speedInput, sel;

    Simulator::move currentMove;
    bool commandActive = false;
    chrono::steady_clock::time_point startTime;

    cout << "[Movement, Speed] >> ";
    while (getline(cin, sel)) {
        if (sel == "/bye") {
            break;
        }

        stringstream ss(sel);
        if (getline(ss >> ws, movement, delimiter) && getline(ss, speedInput) &&
                  (stoi(speedInput) <= 100 && stoi(speedInput) >= 0)) {

            int speed = stoi(speedInput);

            // Toggle camera stream state without logging a driving movement.
            if (movement[0] == 'c') {
                car->toggleCamera();
                cout << "Camera streaming: "
                     << (car->getCamera().isStreaming() ? "ON" : "OFF") << endl;
                cout << "[Movement, Speed] >> ";
                continue;
            }

            chrono::steady_clock::time_point commandTime = chrono::steady_clock::now();

            if (car->executeMovement(movement[0], speed)) {
                // Record elapsed duration of the previous active movement.
                if (commandActive) {
                    currentMove.duration = chrono::duration<double>(commandTime - startTime).count();
                    sim->logMovement(currentMove.movement, currentMove.speed, currentMove.duration);
                }
                currentMove.movement = movement[0];
                currentMove.speed = speed;
                startTime = commandTime;
                commandActive = true;
            } else {
                cout << "Invalid choice for Movement. Try Again..." << endl;
            }
        }
        cout << "[Movement, Speed] >> ";
    }

    // finishes the final movement duration before stopping the car.
    if (commandActive) {
        currentMove.duration = chrono::duration<double>(chrono::steady_clock::now() - startTime).count();
        sim->logMovement(currentMove.movement, currentMove.speed, currentMove.duration);
    }
    car->stop();
}

// Runs direct terminal control using a keyboard
void wiredControl(Car* car, Simulator* sim) {
    carControl(car, sim);
}

// Starts Raspberry Pi Connect session before entering direct car control (wirelessly).
void wirelessControl(Car* car, Simulator* sim) {
    controlsHeading();

    int initilize_raspPi_Connect = system("rpi-connect on");
    if(initilize_raspPi_Connect != 0) {
        cerr << "Failed to start rpi-connect." << endl;
        
        // Pause to allow for error to display before returning to main menu.
        this_thread::sleep_for(chrono::seconds(10));
        return;
    }
    system("rpi-connect signin");

    carControl(car, sim);
}

// Loads logged movements from file and replays each command for its recorded duration.
void autonomousLoop(Car* car, Simulator* sim) {
    autonomousHeading();

    sim->readLoggedMovements();
    const Simulator::move* path = sim->getPath();

    for (int i = 0; i < sim->getMoveCount(); i++) {
        car->executeMovement(path->movement, path->speed);
        cout << "Movement: " << path->movement << ", Speed: " << path->speed
             << ", Duration: " << path->duration << endl;

        if (cin.get()) {
            car->stop();
            return;
        }

        this_thread::sleep_for(chrono::duration<double>(path->duration));
        path++;
    }
    car->stop();
}

// Verifies that the car pointer is valid before starting the program loop.
bool validateStartup(Car* car) {
    if (car == nullptr) {
        return false;
    }
    return true;
}

// Initializes car and simulator instances and displays menu selections.
int main() {

    Car car;
    Simulator sim;
    
    if (!validateStartup(&car)) {
        cout << "failure to initialize mecanum car...Exiting!";
        return 0;
    }

    do {
        mainMenu();

        switch (cmd) {
            case -1: 
                break;
            case 0:
                about();
                break;
            case 1: 
                simulation(&car, &sim);
                break;
            case 2:
                wiredControl(&car, &sim);
                break;
            case 3:
                wirelessControl(&car, &sim);
                break;
            case 4:
                autonomousLoop(&car, &sim);
                break;
            default: 
                cout << "Invalid choice, Try again! Options are [0] [1] [2] [3] [4]." << endl;
                break;
        }
    } while (cmd != -1);
    
    clearScreen();
    return 0;
}