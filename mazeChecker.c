#include "mazeChecker.h"
#include <stdlib.h>
#include <time.h>

bool isNextTopWall(Maze *maze, Point position) {
    int x = position.x;
    int y = position.y;
    return (y - 1 >= 0 && maze->grid[y - 1][x] == WALL);
}

bool isNextBottomWall(Maze *maze, Point position) {
    int x = position.x;
    int y = position.y;
    return (y + 1 < maze->rows && maze->grid[y + 1][x] == WALL);
}

bool isNextLeftWall(Maze *maze, Point position) {
    int x = position.x;
    int y = position.y;
    return (x - 1 >= 0 && maze->grid[y][x - 1] == WALL);
}

bool isNextRightWall(Maze *maze, Point position) {
    int x = position.x;
    int y = position.y;
    return (x + 1 < maze->cols && maze->grid[y][x + 1] == WALL);
}

/*
bool isNextTo4Wall(Maze *maze, Point position) {
    int x = position.x;
    int y = position.y;
    bool isTopWall = (y - 1 >= 0 && maze->grid[y - 1][x] == WALL);  // Wall above
    bool isBottomWall = (y + 1 < maze->rows && maze->grid[y + 1][x] == WALL);  // Wall below
    bool isLeftWall = (x - 1 >= 0 && maze->grid[y][x - 1] == WALL);  // Wall on the left
    bool isRightWall = (x + 1 < maze->cols && maze->grid[y][x + 1] == WALL);  // Wall on the right

    return isTopWall || isBottomWall || isLeftWall || isRightWall;
}
*/
bool isNextTo4Wall(Maze *maze, Point position) {

    return isNextTopWall(maze, position) || isNextBottomWall(maze, position) 
    || isNextLeftWall(maze, position) || isNextRightWall(maze, position);
}

// Helper function to check for dead ends
bool isDeadEnd(Maze *maze, Point position) {
    int wallCount = 0;
    int x = position.x;
    int y = position.y;

    if (maze->grid[y][x+1] == WALL || maze->grid[y][x+1] == BARRIER) wallCount++;
    if (maze->grid[y][x-1] == WALL || maze->grid[y][x-1] == BARRIER) wallCount++;
    if (maze->grid[y+1][x] == WALL || maze->grid[y+1][x] == BARRIER) wallCount++;
    if (maze->grid[y-1][x] == WALL || maze->grid[y-1][x] == BARRIER) wallCount++;

    return wallCount == 4;  // Dead end if surrounded by 3 or more walls
}

bool isNextTo8Wall(Maze *maze, Point position) {
    int x = position.x;
    int y = position.y;
    // Check the 8 surrounding tiles of the position
    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            int newX = x + dx;
            int newY = y + dy;
            // Ensure we stay within bounds
            if (newX >= 0 && newX < maze->cols && newY >= 0 && newY < maze->rows) {
                if (maze->grid[newY][newX] == WALL) {
                    return true;  // Return true if next to a wall
                }
            }
        }
    }
    return false;  // Return false if not next to a wall
}

// Function to check if the robot is in a corner
bool isInCorner(Maze *maze, Point position) {
    int x = position.x;
    int y = position.y;
    // Check if there are walls on both the horizontal and vertical axes
    bool isTopWall = (y - 1 >= 0 && maze->grid[y - 1][x] == WALL);  // Wall above
    bool isBottomWall = (y + 1 < maze->rows && maze->grid[y + 1][x] == WALL);  // Wall below
    bool isLeftWall = (x - 1 >= 0 && maze->grid[y][x - 1] == WALL);  // Wall on the left
    bool isRightWall = (x + 1 < maze->cols && maze->grid[y][x + 1] == WALL);  // Wall on the right

    // The robot is in a corner if there are two adjacent walls around it
    if ((isTopWall && isLeftWall) || (isTopWall && isRightWall) ||
        (isBottomWall && isLeftWall) || (isBottomWall && isRightWall)) {
        return true;  // The robot is in a corner
    }
    return false;  // The robot is not in a corner
}

// Function to check if the robot is stuck (surrounded by 4 walls)
bool isStuck(Maze *maze, Point position) {
    int x = position.x;
    int y = position.y;
    // Check if there are walls on both the horizontal and vertical axes
    bool isTopWall = (y - 1 >= 0 && maze->grid[y - 1][x] == WALL);  // Wall above
    bool isBottomWall = (y + 1 < maze->rows && maze->grid[y + 1][x] == WALL);  // Wall below
    bool isLeftWall = (x - 1 >= 0 && maze->grid[y][x - 1] == WALL);  // Wall on the left
    bool isRightWall = (x + 1 < maze->cols && maze->grid[y][x + 1] == WALL);  // Wall on the right

    // The robot is stuck if there are 4 adjacent walls around it
    if (isTopWall && isLeftWall && isBottomWall && isRightWall) {
        return true;  // The robot is stuck
    }
    return false;  // The robot is not stuck
}