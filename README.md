# C-Coursework (Robot simulation program)

## Overview

This program simulates a maze with a robot animated to navigate through it. The maze is generated with walls, walkable spaces, and markers, in the more advanced version the maze might also have barriers. The robot can move through the maze based on its sensors and movement algorithms to find the marker and return to the corner to drop and finish the program. There are varying level of stages that increase in difficulty and complexity of the functions/program needed/used

# Program Structure

This project is divided into multiple files. It follows a modular approach, where each file have a specific purposes and handles a specific aspect of the maze-solving process, making it easier to manage and update the code. Below is an overview of the files and their responsibilities within the program.

## `main.c`
- **Purpose**: Contains the entry point for the program and is responsible for initializing the maze, robot, and other components. It contains the functions to the various different stages
- **Key Functions**:
  - Initializes the maze and robot
  - choosing the stage
  - starting the game

## `draw.c`
- **Purpose**: Contains functions for drawing and rendering the maze and robot. This file manages how the maze is visually represented on the screen.
- **Key Functions**:
  - `drawMaze()`: Renders the entire maze (background).
  - `drawRobot()`: Displays the robot in its current position on the maze (foreground).

## `maze.c`
- **Purpose**: Contains functions for creating and manipulating the maze. It includes methods for initializing the maze layout, setting walls, and checking if a position is walkable.
- **Key Functions**:
  - `createNormalMaze()`: Initializes a simple rectangular maze with walls and walkable spaces.
  - `createIrregularMaze()`:  Initializes a  rectangular maze with random irregular walls sticking out.
  - `placeMarker()`: place marker on walkable path and increase the markerCount.
  - `placeBarrier()`: place barrier on walkable path.

## `robot.c`
- **Purpose**: Contains functions that define the robot's behavior. This includes handling movement, orientation, some logics, and collecting markers.
- **Key Functions**:
  - `forward()`: Moves the robot one step forward.
  - `left()`: Rotates the robot 90 degrees to the left.
  - `right()`: Rotates the robot 90 degrees to the right.
  - `pickUpMarker()`: Makes the robot pick up a marker if it's on top of one.
  - `dropMarker()`: Makes the robot drop all of its markers.

## `mazeChecker.c`
- **Purpose**: Contains functions for checking the maze's state. This file is used to determine conditions to help with logics and algorithm
- **Key Functions**:
  - `isDeadEnd()`: Checks if the robot/position is at a dead-end in the maze.
  - `isInCorner()`: Checks if the robot/position is located at a corner of the maze.
  - `isNextToWall()`: Checks if the robot/position is adjacent to a wall.

## `algorithm.c`
- **Purpose**: Implements algorithms for maze-solving. This file contains the logic for guiding the robot through the maze using various strategies.
- **Key Functions**:
  - `depthSearch()`: Solves the maze using a depth-first search approach.
  - `huggingWall()`: Implements the wall-hugging algorithm for maze traversal.
  - `findClosestCorner()`: Determines the closest corner in the maze to the robot's current position.

## `randomizer.c`
- **Purpose**: Contains functions for generating random positions, wall placements, and other random elements in the maze.
- **Key Functions**:
  - `randomPosition()`: Generates a random walkable position within the maze.
  - `randomSizes()`: Generates points (row/columns) within specified limits.
  - `randomPositionInsideNotNextToWall()` : Random position inside maze but not next to wall.

## Requirements

This program is written in C and requires a C compiler to run (e.g., GCC).

- **Compiler**: GCC or any C compiler supporting the C99 standard or later.
- **Libraries**: 
    - Standard C library (`stdlib.h`, `time.h`, `stdio.h`) and drawapp-4.0 jar.

## How to Run

1. **Compile the program** (copy the following code in terminal):
    ```bash
    gcc -o main main.c draw.c maze.c robot.c mazeCHecker.c algorithm.c randomizer.c graphics.c
2. **Run** (copy the following code in terminal):
    ```bash
    ./main | java -jar drawapp-4.0.jar
