// maze.c
#include <stdlib.h>
#include "maze.h"
#include "randomizer.h"
#include "algorithm.h"

// Create and initialize a new Maze (simple rectangle) instance with given dimensions
Maze createNormalMaze(int cols, int rows, int width, int height) {
    Maze maze;
    int rowsNum = rows+2;
    int colsNum = cols+2;
    maze.rows = rowsNum;
    maze.cols = colsNum;
    maze.width = width;
    maze.height = height;
    maze.markerNum = 0;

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

void fillRectangleWithWalls(Maze *maze, Point start, Point end) {
    // Find the min and max values for both x and y to determine the bounds of the rectangle
    int xMin = (start.x < end.x) ? start.x : end.x;
    int xMax = (start.x > end.x) ? start.x : end.x;
    int yMin = (start.y < end.y) ? start.y : end.y;
    int yMax = (start.y > end.y) ? start.y : end.y;

    // Loop through the rectangle's bounds and fill the area with walls
    for (int x = xMin; x <= xMax; x++) {
        for (int y = yMin; y <= yMax; y++) {
            maze->grid[y][x] = WALL;
            if (maze->grid[y+1][x] == WALKABLE || maze->grid[y-1][x] == WALKABLE
            || maze->grid[y][x+1] == WALKABLE || maze->grid[y][x-1] == WALKABLE) {
                if (rand() % 3 == 0) {
                    maze->grid[y][x] = WALKABLE;
                }
            }
        }
    }
    // Loop through the rectangle's bounds and make some holes
        for (int x = xMin; x <= xMax; x++) {
        for (int y = yMin; y <= yMax; y++) {
            if (maze->grid[y+1][x] == WALKABLE || maze->grid[y-1][x] == WALKABLE
            || maze->grid[y][x+1] == WALKABLE || maze->grid[y][x-1] == WALKABLE) {
                if (rand() % 3 == 0) {
                    maze->grid[y][x] = WALKABLE;
                }
            }
        }
    }
}

// Create and initialize a new Maze (simple rectangle) instance with given dimensions
Maze createIrragularMaze(int cols, int rows, int width, int height) {
    Maze maze;
    int rowsNum = rows+2;
    int colsNum = cols+2;
    maze.rows = rowsNum;
    maze.cols = colsNum;
    maze.width = width;
    maze.height = height;
    maze.markerNum = 0;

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

    int irregularities = (cols+rows)/5;
    for (int i = 0; i < irregularities; i++) {
        Point randomWall = randomPositionInsideNotNextToWall(&maze);
        Point closestCorner = findClosestCorner(&maze, randomWall);
        fillRectangleWithWalls(&maze, randomWall, closestCorner);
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

// Place a barrier at a specified position in the maze
void placeBarrier(Maze *maze, Point barrPos) {
    // Check if the position is within bounds and the position is walkable (represented by 1)
    if (barrPos.x >= 0 && barrPos.x < maze->cols && barrPos.y >= 0 && barrPos.y < maze->rows && maze->grid[barrPos.y][barrPos.x] == 1) {
        maze->grid[barrPos.y][barrPos.x] = BARRIER;  // Change the grid position to BARRIER
    }
}

// Place a marker at a specified position in the maze
void placeMarker(Maze *maze, Point endPos) {
    // Check if the position is within bounds and the position is walkable (represented by 1)
    if (endPos.x >= 0 && endPos.x < maze->cols && endPos.y >= 0 && endPos.y < maze->rows && maze->grid[endPos.y][endPos.x] == 1) {
        maze->grid[endPos.y][endPos.x] = MARKER;  // Change the grid position to MARKER
    }
    maze->markerNum++;  // Increment the marker count
}

// Function to create a deep copy of a Maze
Maze *copyMaze(const Maze *originalMaze) {
    // Allocate memory for the new Maze structure
    Maze *newMaze = malloc(sizeof(Maze));
    if (newMaze == NULL) {
        return NULL;
    }

    // Copy simple data fields
    newMaze->rows = originalMaze->rows;
    newMaze->cols = originalMaze->cols;
    newMaze->width = originalMaze->width;
    newMaze->height = originalMaze->height;
    newMaze->markerNum = originalMaze->markerNum;

    // Allocate memory for the 2D grid
    newMaze->grid = malloc(newMaze->rows * sizeof(Objects *));
    if (newMaze->grid == NULL) {
        free(newMaze);  // Free the Maze structure itself before returning
        return NULL;
    }

    for (int i = 0; i < newMaze->rows; i++) {
        newMaze->grid[i] = malloc(newMaze->cols * sizeof(Objects));
        if (newMaze->grid[i] == NULL) {

            // Free previously allocated rows and the Maze structure
            for (int j = 0; j < i; j++) {
                free(newMaze->grid[j]);
            }
            free(newMaze->grid);
            free(newMaze);
            return NULL;
        }

        // Copy each element of the original grid to the new grid
        for (int j = 0; j < newMaze->cols; j++) {
            newMaze->grid[i][j] = originalMaze->grid[i][j];
        }
    }

    return newMaze;  // Return the pointer to the new Maze copy
}

void setOuterWalls(Maze *maze, int thickness) {
    int rows = maze->rows;
    int cols = maze->cols;

    for (int t = 0; t < thickness; t++) {
        // Top and Bottom rows
        for (int i = t; i < cols - t; i++) {
            maze->grid[t][i] = WALL;                   // Top row of the current layer
            maze->grid[rows - 1 - t][i] = WALL;        // Bottom row of the current layer
        }
        
        // Left and Right columns
        for (int j = t; j < rows - t; j++) {
            maze->grid[j][t] = WALL;                   // Left column of the current layer
            maze->grid[j][cols - 1 - t] = WALL;        // Right column of the current layer
        }
    }
}

// Free the dynamically allocated memory for the maze
void freeMaze(Maze *maze) {
    for (int i = 0; i < maze->rows; i++) {
        free(maze->grid[i]);  // Free each row
    }
    free(maze->grid);  // Free the array of row pointers
}
