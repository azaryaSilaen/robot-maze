// mazeChecker.h
#ifndef MAZECHECKER_H
#define MAZECHECKER_H

#include "maze.h"  // This will bring in the definition of Point and Maze
#include <stdbool.h>  // For using bool

bool isNextToWall(Maze *maze, int x, int y);
bool isInCorner(Maze *maze, int x, int y);

#endif  // MAZECHECKER_H
