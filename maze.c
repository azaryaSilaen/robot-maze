// maze.c
#include <stdlib.h>
#include "maze.h"

// Create and initialize a new Maze instance with given dimensions
Maze createNormalMaze(int rows, int cols, int width, int height) {
    Maze maze;
    int rowsNum = rows+2;
    int colsNum = cols+2;
    maze.rows = rowsNum;
    maze.cols = colsNum;
    maze.width = width;
    maze.height = height;

    // Step 1: Allocate memory for the rows (an array of pointers)
    maze.grid = (Objects**)malloc(rowsNum * sizeof(int *));  // maze.grid is a pointer to an array of pointers

    // Step 2: Allocate memory for each row (an array of integers)
    for (int i = 0; i < rowsNum; i++) {
        maze.grid[i] = (Objects*)malloc(colsNum * sizeof(int));  // Each maze.grid[i] is a pointer to an array of integers
    }

    // Step 3: Initialize the maze (set boundaries and paths)
    for (int i = 0; i < rowsNum; i++) {
        for (int j = 0; j < colsNum; j++) {
            if (i == 0 || i == rowsNum - 1 || j == 0 || j == colsNum - 1) {
                maze.grid[i][j] = WALL;  // Boundary (wall)
            } else {
                maze.grid[i][j] = WALKABLE;  // Walkable path
            }
        }
    }
    return maze;
}

/*
void placeRobot(Maze *maze, Point robotPos) {
    if (robotPos.x >= 0 && robotPos.x < maze->rows && robotPos.y >= 0 && robotPos.y < maze->cols && maze->grid[robotPos.x][robotPos.y] == 1) {
        maze->grid[robotPos.x][robotPos.y] = 3;  // Place the robot (starting point)
    }
}
*/

void placeBarrier(Maze *maze, Point barrPos) {
    if (barrPos.x >= 0 && barrPos.x < maze->rows && barrPos.y >= 0 && barrPos.y < maze->cols && maze->grid[barrPos.x][barrPos.y] == 1) {
        maze->grid[barrPos.x][barrPos.y] = BARRIER;  // Place the end point (check)
    }
}

void placeMarker(Maze *maze, Point endPos) {
    if (endPos.x >= 0 && endPos.x < maze->rows && endPos.y >= 0 && endPos.y < maze->cols && maze->grid[endPos.x][endPos.y] == 1) {
        maze->grid[endPos.x][endPos.y] = MARKER;  // Place the end point (check)
    }
}

// Free the dynamically allocated memory for the maze
void freeMaze(Maze *maze) {
    for (int i = 0; i < maze->rows; i++) {
        free(maze->grid[i]);  // Free each row
    }
    free(maze->grid);  // Free the array of row pointers
}
