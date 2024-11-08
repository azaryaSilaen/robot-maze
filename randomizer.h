// randomizer.h
#ifndef RANDOMIZER_H
#define RANDOMIZER_H

#include "maze.h"  // This will bring in the definition of Point and Maze
#include <stdlib.h>

// Function declarations
Point randomSizes(int minRows, int minCols, int maxRows, int maxCols); //create maze with random sizes
Point randomPosition(Maze *maze);  // Random position inside maze
Point randomPositionNextToWall(Maze *maze);  // Random position next to the wall
Point randomPositionInsideNotNextToWall(Maze *maze);  // Random position inside maze, not next to wall

#endif  // RANDOMIZER_H
