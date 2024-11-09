// randomizer.c
#include "randomizer.h"
#include "mazeChecker.h"
#include <stdlib.h>
#include <time.h>

Point randomSizes(int minRows, int minCols, int maxRows, int maxCols) {
    Point position;
    position.x = rand() % (maxCols-minCols) + minCols;
    position.y = rand() % (maxRows-minRows) + minRows;
    return position;
}

Point randomPosition(Maze *maze) {
    Point position;
    do {
        position.x = rand() % maze->cols;
        position.y = rand() % maze->rows;
    } while (maze->grid[position.y][position.x] != WALKABLE);  // Only return walkable positions
    return position;
}

Point randomPositionNextToWall(Maze *maze) {
    Point position;
    do {
        // Pick a random position and check if it's next to a wall
        position.x = rand() % maze->cols;
        position.y = rand() % maze->rows;
    } while (maze->grid[position.y][position.x] != WALKABLE || !isNextTo4Wall(maze, position.x, position.y));  // Ensure it's walkable and next to a wall
    return position;
}

Point randomPositionInsideNotNextToWall(Maze *maze) {
    Point position;
    do {
        position.x = rand() % maze->cols;
        position.y = rand() % maze->rows;
    } while (maze->grid[position.y][position.x] != WALKABLE || isNextTo4Wall(maze, position.x, position.y));  // Ensure it's walkable and not next to a wall
    return position;
}
