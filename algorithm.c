#include <stdlib.h>
#include "robot.h"
#include "mazeChecker.h"
#include "graphics.h"
#include "draw.h"

// Function to make the robot follow a wall until it reaches a marker
void findAndFollowWall (Maze *maze, Robot *robot) {
    // Continue looping until the robot reaches the marker
    while (!atMarker(maze, robot))
    {
        // Check if the robot can move forward
        if (canMoveForward(maze, robot)) {
            // Move the robot forward if possible
            forward(robot);
        }
        else {
            // Otherwise, turn the robot to the right to follow the wall
            right(robot);
        }
    }
}

// Function to navigate the robot to a corner within the maze
void findCorner (Maze *maze, Robot *robot) {
    // Continue looping until the robot is positioned in a corner
    while (!isInCorner(maze, robot->position))
    {
        // Check if the robot can move forward
        if (canMoveForward(maze, robot)) {
            // Move the robot forward if possible
            forward(robot);
            // If the robot reaches the marker, exit the function
            if (atMarker(maze, robot)) {
                return;
            }
        }
        else {
            // If the robot can't move forward, turn it to the right
            right(robot);
        }
    }  
}

// Function to calculate the Manhattan distance
int manhattanDistance(Point p1, Point p2) {
    return abs(p2.x - p1.x) + abs(p2.y - p1.y);
}

// Find the closest corner to the given position
Point findClosestCorner(Maze *maze, Point position) {

    // Define the four corners of the maze (top-left, top-right, bottom-left, bottom-right)
    Point topLeft = {0, 0};
    Point topRight = {maze->cols - 2, 0};  // Assuming cols is the number of columns in the maze
    Point bottomLeft = {0, maze->rows - 2};  // Assuming rows is the number of rows in the maze
    Point bottomRight = {maze->cols - 2, maze->rows - 2};
    // Calculate distances to each corner
    int distanceToTopLeft = manhattanDistance(position, topLeft);
    int distanceToTopRight = manhattanDistance(position, topRight);
    int distanceToBottomLeft = manhattanDistance(position, bottomLeft);
    int distanceToBottomRight = manhattanDistance(position, bottomRight);

    // Find the minimum distance and return the corresponding corner
    if (distanceToTopLeft <= distanceToTopRight && distanceToTopLeft <= distanceToBottomLeft && distanceToTopLeft <= distanceToBottomRight) {
        return topLeft;
    } else if (distanceToTopRight <= distanceToTopLeft && distanceToTopRight <= distanceToBottomLeft && distanceToTopRight <= distanceToBottomRight) {
        return topRight;
    } else if (distanceToBottomLeft <= distanceToTopLeft && distanceToBottomLeft <= distanceToTopRight && distanceToBottomLeft <= distanceToBottomRight) {
        return bottomLeft;
    } else {
        return bottomRight;
    }
}

// Depth-First Search to find and pick up the marker in the maze
void depthSearch (Maze *maze, Robot *robot) {
    bool firstWall = true;  // Flag to store the first encountered wall position
    Point starting;  // Point to store the starting position when the robot hits a wall
    while (!atMarker(maze, robot))  // Loop until the robot reaches the marker
    {
        if (canMoveForward(maze, robot)) {
            forward(robot);  // Move the robot forward if possible
        }
        else {
            right(robot);  // Turn the robot to the right if it cannot move forward
        }

        // If the robot is not at the marker and is next to a wall in all four directions
        if (!atMarker(maze, robot) && isNextTo4Wall(maze, robot->position)) {
            if (firstWall) {
                // Record the robot's current position as the starting point
                starting.x = robot->position.x;
                starting.y = robot->position.y;
                firstWall = false;  // Mark the first wall encounter as processed
            }

            // Mark the robot's current position as a wall
            maze->grid[robot->position.y][robot->position.x] = WALL;

            // If the robot has moved back to its starting position, it is stuck
            if (forwardIsPosition(robot, starting)) {
                bool isForward = false;  // Flag to track if forward movement is successful
                if (isStuck(maze, robot->position)) {
                    right(robot);  // Turn the robot to the right if stuck
                    forward(robot);  // Move forward after turning
                }

                // Loop until the robot is able to move forward
                while (!isForward) {
                    if (canMoveForward(maze, robot)) {
                        forward(robot);  // Move forward if possible
                        isForward = true;  // Mark forward movement as successful
                        if (atMarker(maze, robot)) {  // If the robot reaches the marker, return
                            return;
                        }
                    }
                    else {
                        right(robot);  // Turn the robot to the right if it cannot move forward
                    }
                }

                // Look for the corner in the maze and attempt to reach the marker
                findCorner(maze, robot);
                if (atMarker(maze, robot)) {  // If the robot reaches the marker, return
                    return;
                }

                // Mark the current position as a wall (in case of another failed attempt)
                maze->grid[robot->position.y][robot->position.x] = WALL;
            }
            // drawMaze(maze);  // Uncomment this for debugging: draw the maze state
        }
    }
}


//TURNS OUT IT'S MUCH SIMPLER THAN I THOUGHT
//WHY DID I MAKE IT WAY MORE COMPLEX THAN IT NEEDS TO BE
//but I think the original one might be slightly more efficient (meaning less moves overall) and also cooler because it can actually backtrack

// Simplified Depth-First Search to find and pick up the marker in the maze
void depthSearchSimpler (Maze *maze, Robot *robot) {
    findCorner(maze, robot);  // Move the robot to a corner to start the search
    
    // Loop until the robot reaches the marker
    while (!atMarker(maze, robot)) 
    {
        if (canMoveForward(maze, robot)) {
            forward(robot);  // Move the robot forward if possible
        }
        else {
            right(robot);  // Turn the robot to the right if it cannot move forward
        }

        // If the robot reaches the marker, exit the loop
        if (atMarker(maze, robot)) { 
            return; 
        }

        // Mark the current position as a wall to avoid revisiting it
        maze->grid[robot->position.y][robot->position.x] = WALL;

        // drawMaze(maze);  // Uncomment this for debugging: draw the maze state
    }
}


// Function to pick up a marker in two versions of the maze at the robot's position
void doublePickUpMarker (Maze *originalMaze, Maze *maze, Robot *robot) {
    // Check if the robot is at a marker
    if (atMarker(maze, robot)) {
        // Pick up the marker in the current maze
        pickUpMarker(maze, robot);
        // Pick up the marker in the original maze
        pickUpMarker(originalMaze, robot);
        // Decrement the robot's marker count as it collects the marker
        robot->markerCount--;
    }
}

// Function to move the robot forward and attempt to pick up a marker from both mazes
void forwardDoublePickUpMarker (Maze *originalMaze, Maze *maze, Robot *robot) {
    // Move the robot forward
    forward(robot);
    // Attempt to pick up a marker at the robot's new position in both mazes
    doublePickUpMarker(originalMaze, maze, robot);
}

// Function to navigate the robot to a corner, picking up markers from both mazes as it moves
void findCornerModified (Maze *originalMaze, Maze *maze, Robot *robot) {
    // Continue looping until the robot reaches a corner position in the maze
    while (!isInCorner(maze, robot->position))
    {
        // Check if the robot can move forward
        if (canMoveForward(maze, robot)) {
            // Move the robot forward
            forward(robot);
            // Attempt to pick up a marker from both mazes at the robot's new position
            doublePickUpMarker(originalMaze, maze, robot);
        }
        else {
            // If the robot cannot move forward, turn it to the right
            right(robot);
        }
    }  
}

// Function to follow the wall while checking for barriers and markers
void huggingWall (Maze *originalMaze, Maze *maze, Robot *robot) {
    // Check if the robot is at a dead end
    if (isDeadEnd(maze, robot->position)) {
        // No action for dead ends in this function
    }
    else {
        int numOfBarrier = 0;  // Counter to track the number of barriers encountered

        // If the robot is facing NORTH
        if (robot->direction == NORTH) {

            // If there is a wall to the left of the robot
            if (isNextLeftWall(maze, robot->position)) {

                // Check if the robot is at a corner ahead
                if (isInCorner(maze, forwardPosition(robot))) {
                    // Keep turning right and moving forward until no barrier is ahead
                    while (forwardIsBarrier(maze, robot)) {
                        right(robot);
                        forwardDoublePickUpMarker(originalMaze, maze, robot);
                        left(robot);
                        numOfBarrier++;  // Increment barrier counter
                    }
                }
                else {
                    // If not at a corner, keep turning right, moving forward, and checking barriers
                    while (forwardIsBarrier(maze, robot)) {
                        right(robot);
                        forwardDoublePickUpMarker(originalMaze, maze, robot);
                        left(robot);
                        numOfBarrier++;
                    }
                    // After overcoming barriers, move forward and pick up markers
                    forwardDoublePickUpMarker(originalMaze, maze, robot);
                    forwardDoublePickUpMarker(originalMaze, maze, robot);
                    left(robot);
                    forwardDoublePickUpMarker(originalMaze, maze, robot);
                    left(robot);
                    
                    // Move forward the number of barriers previously encountered
                    for (int i = 0; i < numOfBarrier - 1; i++) {
                        forwardDoublePickUpMarker(originalMaze, maze, robot);
                    }
                    backward(robot);  // Move backward to avoid being stuck
                }
            }
            else {
                // If there's no wall to the left, handle the situation similarly
                if (isInCorner(maze, forwardPosition(robot))) {
                    while (forwardIsBarrier(maze, robot)) {
                        right(robot);
                        forwardDoublePickUpMarker(originalMaze, maze, robot);
                        left(robot);
                        numOfBarrier++;
                    }
                }
                else {
                    // Handle movement if there is no wall to the left, adjusting robot's direction
                    while (forwardIsBarrier(maze, robot)) {
                        left(robot);
                        forwardDoublePickUpMarker(originalMaze, maze, robot);
                        right(robot);
                        numOfBarrier++;
                    }
                    forwardDoublePickUpMarker(originalMaze, maze, robot);
                    forwardDoublePickUpMarker(originalMaze, maze, robot);
                    right(robot);
                    forwardDoublePickUpMarker(originalMaze, maze, robot);
                    right(robot);

                    // Again, move forward the number of barriers encountered earlier
                    for (int i = 0; i < numOfBarrier - 1; i++) {
                        forwardDoublePickUpMarker(originalMaze, maze, robot);
                    }
                    backward(robot);  // Move backward to get unstuck
                    }
                }
            }
                    else if (robot->direction == SOUTH) {
                        if (isNextRightWall(maze, robot->position)) {
                            if (isInCorner(maze, forwardPosition(robot))) {
                                while (forwardIsBarrier(maze, robot)) {
                                right(robot);
                                forwardDoublePickUpMarker(originalMaze, maze, robot);
                                left(robot);
                                numOfBarrier++;
                            }
                            }
                            else {
                         while (forwardIsBarrier(maze, robot)) {
                                right(robot);
                                forwardDoublePickUpMarker(originalMaze, maze, robot);
                                left(robot);
                                numOfBarrier++;
                            }
                            forwardDoublePickUpMarker(originalMaze, maze, robot);
                            forwardDoublePickUpMarker(originalMaze, maze, robot);
                            left(robot);
                            forwardDoublePickUpMarker(originalMaze, maze, robot);
                            left(robot);
                            for (int i = 0; i < numOfBarrier-1; i++) {
                                forwardDoublePickUpMarker(originalMaze, maze, robot);
                            }
                            backward(robot);
                            }
                        }
                        else {
                            if (isInCorner(maze, forwardPosition(robot))) {
                                while (forwardIsBarrier(maze, robot)) {
                                right(robot);
                                forwardDoublePickUpMarker(originalMaze, maze, robot);
                                left(robot);
                                numOfBarrier++;
                            }
                            }
                            else {
                            while (forwardIsBarrier(maze, robot)) {
                                left(robot);
                                forwardDoublePickUpMarker(originalMaze, maze, robot);
                                right(robot);
                                numOfBarrier++;
                            }
                            forwardDoublePickUpMarker(originalMaze, maze, robot);
                            forwardDoublePickUpMarker(originalMaze, maze, robot);
                            right(robot);
                            forwardDoublePickUpMarker(originalMaze, maze, robot);
                            right(robot);
                            for (int i = 0; i < numOfBarrier-1; i++) {
                                forwardDoublePickUpMarker(originalMaze, maze, robot);
                            }
                            backward(robot);
                            }
                        }
                    }
                      else if (robot->direction == EAST) {
                        if (isNextTopWall(maze, robot->position)) {
                            if (isInCorner(maze, forwardPosition(robot))) {
                                while (forwardIsBarrier(maze, robot)) {
                                right(robot);
                                forwardDoublePickUpMarker(originalMaze, maze, robot);
                                left(robot);
                                numOfBarrier++;
                            }
                            }
                            else {
                        while (forwardIsBarrier(maze, robot)) {
                                right(robot);
                                forwardDoublePickUpMarker(originalMaze, maze, robot);
                                left(robot);
                                numOfBarrier++;
                            }
                            forwardDoublePickUpMarker(originalMaze, maze, robot);
                            forwardDoublePickUpMarker(originalMaze, maze, robot);
                            left(robot);
                            forwardDoublePickUpMarker(originalMaze, maze, robot);
                            left(robot);
                            for (int i = 0; i < numOfBarrier-1; i++) {
                                forwardDoublePickUpMarker(originalMaze, maze, robot);
                            }
                            backward(robot);
                            }
                        }
                        else {
                            if (isInCorner(maze, forwardPosition(robot))) {
                                while (forwardIsBarrier(maze, robot)) {
                                right(robot);
                                forwardDoublePickUpMarker(originalMaze, maze, robot);
                                left(robot);
                                numOfBarrier++;
                            }
                            }
                            else {
                            while (forwardIsBarrier(maze, robot)) {
                                left(robot);
                                forward(robot);
                                right(robot);
                                numOfBarrier++;
                            }
                            forwardDoublePickUpMarker(originalMaze, maze, robot);
                            forwardDoublePickUpMarker(originalMaze, maze, robot);
                            right(robot);
                            forwardDoublePickUpMarker(originalMaze, maze, robot);
                            right(robot);
                            for (int i = 0; i < numOfBarrier-1; i++) {
                                forwardDoublePickUpMarker(originalMaze, maze, robot);
                            }
                            backward(robot);
                            }
                        }
                    }
                     else if (robot->direction == WEST) {
                        if (isNextBottomWall(maze, robot->position)) {
                            if (isInCorner(maze, forwardPosition(robot))) {
                                while (forwardIsBarrier(maze, robot)) {
                                right(robot);
                                forwardDoublePickUpMarker(originalMaze, maze, robot);
                                left(robot);
                                numOfBarrier++;
                            }
                            }
                            else {
                        while (forwardIsBarrier(maze, robot)) {
                                right(robot);
                                forwardDoublePickUpMarker(originalMaze, maze, robot);
                                left(robot);
                                numOfBarrier++;
                            }
                            forwardDoublePickUpMarker(originalMaze, maze, robot);
                            forwardDoublePickUpMarker(originalMaze, maze, robot);
                            left(robot);
                            forwardDoublePickUpMarker(originalMaze, maze, robot);
                            left(robot);
                            for (int i = 0; i < numOfBarrier-1; i++) {
                                forwardDoublePickUpMarker(originalMaze, maze, robot);
                            }
                            backward(robot);
                            }
                        }
                        else {
                            if (isInCorner(maze, forwardPosition(robot))) {
                                while (forwardIsBarrier(maze, robot)) {
                                right(robot);
                                forwardDoublePickUpMarker(originalMaze, maze, robot);
                                left(robot);
                                numOfBarrier++;
                            }
                            }
                            else {
                            while (forwardIsBarrier(maze, robot)) {
                                left(robot);
                                forward(robot);
                                right(robot);
                                numOfBarrier++;
                            }
                            forwardDoublePickUpMarker(originalMaze, maze, robot);
                            forwardDoublePickUpMarker(originalMaze, maze, robot);
                            right(robot);
                            forwardDoublePickUpMarker(originalMaze, maze, robot);
                            right(robot);
                            for (int i = 0; i < numOfBarrier-1; i++) {
                                forwardDoublePickUpMarker(originalMaze, maze, robot);
                            }
                            backward(robot);
                        }
                        }
                    }
                }
}

void depthSearchAdvanced (Maze *originalMaze, Maze *maze, Robot *robot, int thickness) {
    //drawMaze(originalMaze); //debugging purposes
    findCornerModified(originalMaze, maze, robot);
    bool isForward = false;
    bool firstExit = thickness > 1;
    Point starting = robot->position;
    while (!forwardIsPosition(robot, starting) && (robot->markerCount < maze->markerNum))
    {
        if (isForward & firstExit) {
            starting = robot->position;
            firstExit = false;
        }
        if (canMoveForward(maze, robot)) {
            forwardDoublePickUpMarker(originalMaze, maze, robot);
            isForward = true;
        }
        else {
            if (forwardIsBarrier(maze, robot)) {
                huggingWall(originalMaze, maze, robot);
            }
            else {
                right(robot);
            }
        }
        if (atMarker(maze, robot)) {return;}
        }
        if (robot->markerCount < maze->markerNum) {
            setOuterWalls(maze, thickness+1);
            depthSearchAdvanced(originalMaze, maze, robot, thickness+1);
        }
}

//stick with hugging wall idea
//scrap this wall idea and make a recursive formula (making the map smaller and smaller)
//make a function to check the closest walkable path to the smaller map > so if stuck then just walk to the nearest walkable
/*
void depthSearchAdvanced (Maze *maze, Robot *robot) {
    bool firstWall = true;
    Point starting;
    while (!atMarker(maze, robot))
    {
            while (forwardIsBarrier(maze, robot)) {
                maze->grid[robot->position.y][robot->position.x] = WALL;
                if (isStuck(maze, robot->position)) {
                    bool isForward = false;
                    right(robot);
                    forward(robot);
                    while (!isForward) {
                    if (canMoveForward(maze, robot)) {
                        forward(robot);
                        isForward = true;
                        if (atMarker(maze, robot)) {
                            return;
                        }
                        }
                    else {
                        right(robot);
                        }
                    }
                }
                else if (isDeadEnd(maze, robot->position)) {
                    backward(robot);
                    right(robot);
                    forward(robot);
                    maze->grid[robot->position.y][robot->position.x] = WALKABLE;
                    
                }
                else {
                    if (robot->direction == NORTH) {
                        if (isNextLeftWall(maze, robot->position)) {
                            right(robot);
                            forward(robot);
                            left(robot);
                        }
                        else {
                            left(robot);
                            forward(robot);
                            right(robot);
                        }
                    }
                    else if (robot->direction == SOUTH) {
                        if (isNextRightWall(maze, robot->position)) {
                            right(robot);
                            forward(robot);
                            left(robot);
                        }
                        else {
                            left(robot);
                            forward(robot);
                            right(robot);
                        }
                    }
                      else if (robot->direction == EAST) {
                        if (isNextTopWall(maze, robot->position)) {
                            right(robot);
                            forward(robot);
                            left(robot);
                        }
                        else {
                            left(robot);
                            forward(robot);
                            right(robot);
                        }
                    }
                     else if (robot->direction == WEST) {
                        if (isNextBottomWall(maze, robot->position)) {
                            right(robot);
                            forward(robot);
                            left(robot);
                        }
                        else {
                            left(robot);
                            forward(robot);
                            right(robot);
                        }
                    }

                    maze->grid[robot->position.y][robot->position.x] = WALL;
                }
            }
        if (canMoveForward(maze, robot)) {
            forward(robot);
        }
        else {
            right(robot);
        }
        if (!atMarker(maze, robot) && isNextTo4Wall(maze, robot->position)) {
            if (firstWall) {
                starting.x = robot->position.x;
                starting.y = robot->position.y;
                firstWall = false;
            }
            maze->grid[robot->position.y][robot->position.x] = WALL;

            if (forwardIsPosition(robot, starting)) {
                bool isForward = false;
                if (isStuck(maze, robot->position)) {
                    right(robot);
                    forward(robot);
                }
                while (!isForward) {
                    if (canMoveForward(maze, robot)) {
                        forward(robot);
                        isForward = true;
                        if (atMarker(maze, robot)) {
                            return;
                        }
                        }
                    else {
                        right(robot);
                        }
                    }
                findCorner(maze, robot);
                 if (atMarker(maze, robot)) {
                            return;
                        }
                maze->grid[robot->position.y][robot->position.x] = WALL;
            }
            drawMaze(maze); //draw maze for debugging purposes
        }
    }
}
*/


