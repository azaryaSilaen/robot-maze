#ifndef ROBOT_H
#define ROBOT_H

#include "maze.h"
#include <stdbool.h>

// Enumeration for robot direction
typedef enum {
    NORTH,
    EAST,
    SOUTH,
    WEST,
} Direction;

// Robot structure to hold position, direction, and marker count
typedef struct {
    //sizes
    int width;
    int height;

    Point position;       // Robot's position in the maze
    Direction direction;  // Direction the robot is facing
    int markerCount;      // Number of markers the robot is carrying
} Robot;

// initialization
Robot initializeRobot(Point startPos, Direction startDirection, int width, int height);
Robot initializeRobotRandomNotWall(Maze *maze, int width, int height);
void randomDirection (Robot *robot);

//simple movement
void forward(Maze *maze, Robot *robot);
void left(Robot *robot);
void right(Robot *robot);

//complex movements
void backward(Maze *maze, Robot *robot);

//ifs
bool canMoveForward(const Maze *maze, const Robot *robot);
bool forwardIsPosition(const Robot *robot, Point position);
bool forwardIsBarrier(const Maze *maze, const Robot *robot);
bool atMarker(Maze* maze, Robot* robot);

//return
Point forwardPosition (const Robot *robot);

//actions
void pickUpMarker(Maze* maze, Robot* robot);
void dropMarker(Maze* maze, Robot* robot);

#endif