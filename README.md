    The Mecanum Project is a group collaberation between Gavin Gray and Seth Campbell.
This Project provides basic UI for control of the mecanum project car in CP207D for 
TCES 203. Three 'attempted' control methods were developed along with a simulated 
environment are availbe in this program although the real world control methods 
were never tested due to hardware issues with the Raspberry Pi. The Simulated lab
environment is meant to roughly scale the CP207D lab space to give an idea of how
the run could have looked.

### COMPILING AND RUNNING ###
    To run the project compile using "g++ ./*cpp -o mecanum" then run the program 
file with "./mecanum".

### PROJECT STRUCTURE ###

    The project has four major classes: 
     - Motor: For physical control of the 4 motors on the car.
     - Camera: For handling basic camera functions. start/stop streaming, ect.
     - Car: Handles and coordinates the Motors and Cameras states based on
            the cars movements.
     - Simulator: Generates and handles the car movements in the simulated lab.
     - Main: Manages the UI interface and coordinates the Simulator and Car
            class functions.

### Menu Options ###

    [0] About page that covers pulls the readme.txt. Its possible youre reading
        it from there now.
    [1] Simulate the cars movements in a virtual environment.
    [2] Wired control of the car.
    [3] Wireless control of the car using Raspberry Connect.
    [4] Autonomous Mode, drives using a set of commands from a log file.


### Using the Simulator ###

    Select option [1] in the main menu to enter the simulated lab. The controls
    Follow basic WASD directional controls for the primary forward, left, 
    backwards, and right. Q and E control the strafe left and right movements,
    In the lab scenerio the Stop function was purposly left out because movements.
    are based on steps and not on duration of travel at a given speed. But in the 
    wired/wireless control schema, 'f' denotes the stop command. These controls are 
    displayed on the heading for all operating modes in case you forget as well as 
    examples of what the commands should look like.

        - forward 'w' 
        - backwards 's'
        - left (turn) 'a'
        - right (turn) 'd'
        - left (strafe) 'q'
        - right (strafe) 'e'
        - toggle camera 'c'

### Simulator Operation ###

    The simulator operation is based on two major principles:

    1: All turns are assumed 90 degrees since they cannot be displayed as anything 
    other than that in an 2D array format.

    2: Simulator does not write to the log file due to the use of 'steps' and not 
    command duration. (more on that later)

    All movement commands operate as expected and the camera toggle works well with 
    a persistant status above the map.

### Reflection ###

    --- Seth Campbell ---
    The most challanging part of this was learning to use the simulated lab and decide
    how to manage movements within the lab environment and balance that off of how the 
    car might move in a realistic environment. Using the logs to write and re-read for 
    autonomous movement is still unproven but it works in the menu operations. Using
    wired control to move the car then using autonomous mode those commands 'play out'
    based on how long those commmands were activated. A neat implementation if we could
    have gotten it to work. 

    This project really pushed me to understand pointer manipulation more, I also used this
    project as an excuse to play with scroll regions for the main menu and lab simulation.
    I've had to use them before for a robotics project to display telemetry but it's been a 
    while and I enjoyed the refresh on it. 

    --- Gavin Gray ---

    The hardest part of this project was dealing with hardware roadblocks on the Raspberry 
    Pi 2—between power, the L298N drivers, and not being able to get the SD card working 
    with the Pi, we ended up having to scrap the physical run and focus on the simulation side 
    instead. On the C++ side, it really showed me how much cleaner things are when you split 
    everything into separate classes instead of cramming it all together. Keeping each class 
    focused on its own job and managing dynamic memory for the movement logs made it a lot easier 
    to pivot and create a solid simulated lab environment once the hardware wasn't working.

    
