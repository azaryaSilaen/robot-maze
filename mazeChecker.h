// mazeChecker.h
#ifndef MAZECHECKER_H
#define MAZECHECKER_H

#include "maze.h"  // This will bring in the definition of Point and Maze
#include <stdbool.h>  // For using bool

//wall
bool isNextTopWall(Maze *maze, Point position);
bool isNextBottomWall(Maze *maze, Point position);
bool isNextLeftWall(Maze *maze, Point position);
bool isNextRightWall(Maze *maze, Point position);
bool isNextTo4Wall(Maze *maze, Point position);
bool isNextTo8Wall(Maze *maze, Point position);

bool isNextToPosition(Maze *maze, Point position);

bool isDeadEnd(Maze *maze, Point position);
bool isInCorner(Maze *maze, Point position);
bool isStuck(Maze *maze, Point position);

#endif  // MAZECHECKER_H
