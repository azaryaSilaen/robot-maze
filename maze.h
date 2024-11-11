// maze.h
#ifndef MAZE_H
#define MAZE_H

// Enumeration for maze objects
typedef enum {
    WALL,
    WALKABLE,
    BARRIER,
    MARKER,
    ROBOT,
} Objects;

// Define a Point structure to store x and y coordinates
typedef struct {
    int x;  // x-coordinate
    int y;  // y-coordinate
} Point;

// Maze structure to hold the grid
typedef struct {
    Objects **grid;
    int rows;
    int cols;
    int width;
    int height;
    int markerNum;
} Maze;

// Function to create and initialize a Maze instance with specified dimensions
Maze createNormalMaze(int rows, int cols, int width, int height);
Maze createIrragularMaze(int cols, int rows, int width, int height);

//placing objects
void placeBarrier(Maze *maze, Point barrPos);
void placeMarker(Maze *maze, Point endPos);

//additionals
void setOuterWalls(Maze *maze, int thickness);
Maze *copyMaze(const Maze *originalMaze);

// Function to free dynamically allocated memory in the maze
void freeMaze(Maze *maze);

#endif // MAZE_H
