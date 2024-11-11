// randomizer.c
#include "randomizer.h"
#include "mazeChecker.h"
#include <stdlib.h>
#include <time.h>

// Generates a random point within specified row and column ranges
Point randomSizes(int minRows, int minCols, int maxRows, int maxCols) {
    Point position;
    // Random column value between minCols and maxCols
    position.x = rand() % (maxCols - minCols) + minCols;
    // Random row value between minRows and maxRows
    position.y = rand() % (maxRows - minRows) + minRows;
    return position;
}

// Generates a random walkable position within the maze
Point randomPosition(Maze *maze) {
    Point position;
    do {
        // Randomly choose x and y coordinates within maze boundaries
        position.x = rand() % maze->cols;
        position.y = rand() % maze->rows;
    } while (maze->grid[position.y][position.x] != WALKABLE);  // Only return if position is walkable
    return position;
}

// Finds a random walkable position next to a wall in the maze
Point randomPositionNextToWall(Maze *maze) {
    Point position;
    do {
        // Choose random x and y within maze boundaries
        position.x = rand() % maze->cols;
        position.y = rand() % maze->rows;
    } while (maze->grid[position.y][position.x] != WALKABLE || !isNextTo4Wall(maze, position));  // Return only if walkable and next to a wall
    return position;
}

// Finds a random walkable position that is NOT next to a wall
Point randomPositionInsideNotNextToWall(Maze *maze) {
    Point position;
    do {
        // Choose random x and y within maze boundaries
        position.x = rand() % maze->cols;
        position.y = rand() % maze->rows;
    } while (maze->grid[position.y][position.x] != WALKABLE || isNextTo4Wall(maze, position));  // Return only if walkable and not next to a wall
    return position;
}
