// draw.h
#ifndef DRAW_H
#define DRAW_H

#include "maze.h"
#include "robot.h"

// Function to create and initialize a Maze instance with specified dimensions
void windowSize(const Maze *maze);
void drawMaze(const Maze *maze);
void drawRobot(const Robot *robot);

// Function to free dynamically allocated memory in the maze
void freeMaze(Maze *maze);

#endif // DRAW_H
