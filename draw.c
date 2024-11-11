#include <stdio.h>
#include "maze.h"
#include "robot.h"
#include "graphics.h"


// Draw the entire maze on the screen with different colors representing different cell types
void drawMaze(const Maze *maze) {
    background(); // Set the initial background
    clear();      // Clear the screen before drawing

    Point point;  // Starting point for drawing each cell
    int width = maze->width;   // Width of each cell in the maze
    int height = maze->height; // Height of each cell in the maze

    point.x = 2 * width; // Initial x-coordinate for drawing cells
    point.y = 2 * height; // Initial y-coordinate for drawing cells

    // Loop through each cell in the maze grid
    for (int i = 0; i < maze->rows; i++) {
        for (int j = 0; j < maze->cols; j++) {
           
            if (maze->grid[i][j] == WALKABLE) { // If cell is walkable
                setColour(black);                // Set color to black
                drawRect(point.x, point.y, width, height); // Draw outline of the cell
           }

            else if (maze->grid[i][j] == WALL) { // If cell is a wall
                setColour(red);                  // Set color to red
                fillRect(point.x, point.y, width, height); // Fill cell with color
           }
           
            else if (maze->grid[i][j] == MARKER) { // If cell contains a marker
                setColour(gray);                  // Set color to gray
                fillRect(point.x, point.y, width, height); // Fill cell with color
            }
            
            else if (maze->grid[i][j] == BARRIER) { // If cell is a barrier
                setColour(black);                  // Set color to black
                fillRect(point.x, point.y, width, height); // Fill cell with color
            }
            
            point.x = point.x + width; // Move to the next column's x-coordinate
        }

        point.x = 2 * width;           // Reset x-coordinate for the new row
        point.y = point.y + height;    // Move to the next row's y-coordinate
    }
}


// Function to draw the robot as a triangle
void drawRobot(const Robot *robot) {
    foreground();
    clear();
    Point point = robot->position;  // Get the robot's current position
    int width = robot->width;
    int height = robot->height;

    // Scale the robot's position by the tile size (width and height of each cell)
    int robotX = 2 * width + point.x * width;   // Horizontal position
    int robotY = 2 * height + point.y * height; // Vertical position

    // Define the points for the triangle based on the robot's direction
    Point points[3];
    
        switch (robot->direction) {
        case NORTH:
            // Pointing up (north)
            points[0].x = robotX + width / 2;
            points[0].y = robotY;  // Top of the triangle
            points[1].x = robotX + width;
            points[1].y = robotY + height;
            points[2].x = robotX;
            points[2].y = robotY + height;
            break;
        case EAST:
            // Pointing right (east)
            points[0].x = robotX + width;
            points[0].y = robotY + height / 2;
            points[1].x = robotX;
            points[1].y = robotY + height;
            points[2].x = robotX;
            points[2].y = robotY;
            break;
        case SOUTH:
            // Pointing down (south)
            points[0].x = robotX + width / 2;
            points[0].y = robotY + height;  // Bottom of the triangle
            points[1].x = robotX;
            points[1].y = robotY;
            points[2].x = robotX + width;
            points[2].y = robotY;
            break;
        case WEST:
            // Pointing left (west)
            points[0].x = robotX;
            points[0].y = robotY + height / 2;
            points[1].x = robotX + width;
            points[1].y = robotY;
            points[2].x = robotX + width;
            points[2].y = robotY + height;
            break;
    }

    // Create arrays for the x and y coordinates of the points
    int xCor[] = {points[0].x, points[1].x, points[2].x};
    int yCor[] = {points[0].y, points[1].y, points[2].y};

    // Set the color for the robot and draw the triangle
    setColour(yellow);  // Change the color to yellow or any color of your choice
    fillPolygon(3, xCor, yCor);  // Draw the filled triangle with 3 points
}

//set window size appropriate for the maze
void windowSize(const Maze *maze) {
    int widthWindow = (maze->cols+4)*maze->width;
    int heightWindow = (maze->rows+4)*maze->height;
   setWindowSize(widthWindow, heightWindow);
}