#include "robot.h"
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>
#include "randomizer.h"
#include "graphics.h"
#include "draw.h"

int sleepTime = 25;

// initialize and return robot
Robot initializeRobot(Point startPos, Direction startDirection, int width, int height) {
    Robot robot;

    //set sizes
    robot.width = width;
    robot.height = height;

    // Set the robot's position
    robot.position = startPos;
    
    // Set the robot's direction
    robot.direction = startDirection;

    //marker count
    robot.markerCount = 0;

    // Return the initialized robot
    return robot;
}

//initialize and return robot where its position is random (but not near wall) and its position is random too
Robot initializeRobotRandomNotWall(Maze *maze, int width, int height) {
    Robot robot;

    //set sizes
    robot.width = width;
    robot.height = height;
    
    // Set the robot's position
    robot.position = randomPositionInsideNotNextToWall(maze);

    //marker count
    robot.markerCount = 0;
    
    // Set the robot's direction
    randomDirection(&robot);

    // Return the initialized robot
    return robot;
}

//return random direction
void randomDirection (Robot *robot) {
    robot->direction = rand() % 4;
}


// Move the robot forward in the direction it's facing if possible
void forward(Robot *robot) {
    
    // Update position based on direction
    switch (robot->direction) {
        case NORTH: robot->position.y -= 1; break;
        case EAST:  robot->position.x += 1; break;
        case SOUTH: robot->position.y += 1; break;
        case WEST:  robot->position.x -= 1; break;
    }
    sleep(sleepTime*2);
    drawRobot(robot);
}

// Turn the robot left (anti-clockwise)
void left(Robot *robot) {
    robot->direction = (robot->direction + 3) % 4;  // Rotate left 90 degrees
    sleep(sleepTime*2);
    drawRobot(robot);
}

// Turn the robot right (clockwise)
void right(Robot *robot) {
    robot->direction = (robot->direction + 1) % 4;  // Rotate right 90 degrees
    sleep(sleepTime*2);
    drawRobot(robot);
}

// Move the robot forward in the direction it's facing if possible
void backward(Robot *robot) {
    right(robot);
    right(robot);
}

// Check if the robot can move forward
bool canMoveForward(const Maze *maze, const Robot *robot) {
    int newX = robot->position.x;
    int newY = robot->position.y;

    // Determine the new position based on the direction
    switch (robot->direction) {
        case NORTH: newY -= 1; break;
        case EAST:  newX += 1; break;
        case SOUTH: newY += 1; break;
        case WEST:  newX -= 1; break;
    }

    // Check if the new position is within bounds and is walkable
    if (newX >= 0 && newX < maze->cols && newY >= 0 && newY < maze->rows) {
        return (maze->grid[newY][newX] == WALKABLE || maze->grid[newY][newX] == MARKER); // Walkable or end point
    }

    return false;  // Not walkable
}

//check if the robot's forward is a determined position
bool forwardIsPosition(const Robot *robot, Point position) {
    int newX = robot->position.x;
    int newY = robot->position.y;

    // Determine the new position based on the direction
    switch (robot->direction) {
        case NORTH: newY -= 1; break;
        case EAST:  newX += 1; break;
        case SOUTH: newY += 1; break;
        case WEST:  newX -= 1; break;
    }

    // Check if the new position is a determined position
    return newX == position.x && newY == position.y;
}

//return the position of the front of the robot
Point forwardPosition (const Robot *robot) {
    int newX = robot->position.x;
    int newY = robot->position.y;

    // Determine the new position based on the direction
    switch (robot->direction) {
        case NORTH: newY -= 1; break;
        case EAST:  newX += 1; break;
        case SOUTH: newY += 1; break;
        case WEST:  newX -= 1; break;
    }
    Point forward;
    forward.x = newX;
    forward.y = newY;

    return forward;
}
// Check if the robot can move forward
bool forwardIsBarrier(const Maze *maze, const Robot *robot) {
    int newX = robot->position.x;
    int newY = robot->position.y;

    // Determine the new position based on the direction
    switch (robot->direction) {
        case NORTH: newY -= 1; break;
        case EAST:  newX += 1; break;
        case SOUTH: newY += 1; break;
        case WEST:  newX -= 1; break;
    }

    // Check if the new position is within bounds and is walkable
    if (newX >= 0 && newX < maze->cols && newY >= 0 && newY < maze->rows) {
        return (maze->grid[newY][newX] == BARRIER); // barrier
    }

    return false;  // Not a barrier
}

// Function to check if the robot is on a tile with a marker
bool atMarker(Maze* maze, Robot* robot) {
    int x = robot->position.x;
    int y = robot->position.y;
    return maze->grid[y][x] == MARKER;
}

// Function to pick up a marker from the current tile
void pickUpMarker(Maze* maze, Robot* robot) {
    if (atMarker(maze, robot)) {
        maze->grid[robot->position.y][robot->position.x] = WALKABLE;  // Remove the marker from the maze
        robot->markerCount++;
    }
    drawMaze(maze);
    drawRobot(robot);
}

// Function to drop a marker at the robot's current position
void dropMarker(Maze* maze, Robot* robot) {
    if (robot->markerCount > 0) {
        maze->grid[robot->position.y][robot->position.x] = MARKER;  // Place a marker in the maze
        robot->markerCount--;
    }
    drawMaze(maze);
    drawRobot(robot);
}

