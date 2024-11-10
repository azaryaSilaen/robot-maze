#include <stdlib.h>
#include "robot.h"
#include "mazeChecker.h"
#include "graphics.h"
#include "draw.h"

void findAndFollowWall (Maze *maze, Robot *robot) {
    while (!atMarker(maze, robot))
    {
        if (canMoveForward(maze, robot)) {
            forward(maze, robot);
        }
        else {
            right(robot);
        }
    }
    
}

void findCorner (Maze *maze, Robot *robot) {
    while (!isInCorner(maze, robot->position))
    {
        if (canMoveForward(maze, robot)) {
            forward(maze, robot);
            if (atMarker(maze, robot)) {
                return;
                }
        }
        else {
            right(robot);
        }
    }  
}

//under development
void findClosestCorner(Maze *maze, Robot *robot) {
    Point corners[4] = {
        {0, 0},                                 // Top-left corner
        {0, maze->rows - 1},                    // Bottom-left corner
        {maze->cols - 1, 0},                    // Top-right corner
        {maze->cols - 1, maze->rows - 1}        // Bottom-right corner
    };

    // Find the closest corner
    Point *nearestCorner = &corners[0];
    int minDistance = abs(robot->position.x - corners[0].x) + abs(robot->position.y - corners[0].y);

    for (int i = 1; i < 4; i++) {
        int distance = abs(robot->position.x - corners[i].x) + abs(robot->position.y - corners[i].y);
        if (distance < minDistance) {
            minDistance = distance;
            nearestCorner = &corners[i];
        }
    }

    // Move towards the nearest corner
    while (!isInCorner(maze, robot->position)) {
        // Determine the ideal direction to move
        Direction idealDirection;
        if (robot->position.x < nearestCorner->x) {
            idealDirection = EAST;
        } else if (robot->position.x > nearestCorner->x) {
            idealDirection = WEST;
        } else if (robot->position.y < nearestCorner->y) {
            idealDirection = SOUTH;
        } else {
            idealDirection = NORTH;
        }

        // Adjust orientation towards the ideal direction
        if (robot->direction != idealDirection) {
            // Turn right or left until facing the ideal direction
            if ((robot->direction + 1) % 4 == idealDirection) {
                right(robot);
            } else {
                left(robot);
            }
        } else {
            // Move forward if facing the correct direction
            if (canMoveForward(maze, robot)) {
                forward(maze, robot);
                if (atMarker(maze, robot)) {
                    return;
                }
            } else {
                // If blocked, try turning and continue
                right(robot);
            }
        }
    }
}

//technically slightly more efficient BUT AT WHAT COST????
void depthSearch (Maze *maze, Robot *robot) {
    bool firstWall = true;
    Point starting;
    while (!atMarker(maze, robot))
    {
        if (canMoveForward(maze, robot)) {
            forward(maze, robot);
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
                    forward(maze, robot);
                }
                while (!isForward) {
                    if (canMoveForward(maze, robot)) {
                        forward(maze, robot);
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

//**** TURNS OUT IT'S MUCH SIMPLER THAN I THOUGHT
//AHHHH WHY DID I MAKE IT WAY MORE COMPLEX THAN IT NEEDS TO BE
void depthSearchSimpler (Maze *maze, Robot *robot) {
    findCorner(maze, robot);
    while (!atMarker(maze, robot))
    {
        if (canMoveForward(maze, robot)) {
            forward(maze, robot);
        }
        else {
            right(robot);
        }
        if (atMarker(maze, robot)) { return;}
        
        maze->grid[robot->position.y][robot->position.x] = WALL;
        drawMaze(maze); //draw maze for debugging purposes
        }
    }

void doublePickUpMarker (Maze *originalMaze, Maze *maze, Robot *robot) {
    if (atMarker(maze, robot)) {
        pickUpMarker(maze, robot);
        pickUpMarker(originalMaze, robot);
        robot->markerCount--;
            }
}

void forwardDoublePickUpMarker (Maze *originalMaze, Maze *maze, Robot *robot) {
    forward(maze, robot);
    doublePickUpMarker(originalMaze, maze, robot);
}

void findCornerModified (Maze *originalMaze, Maze *maze, Robot *robot) {
    while (!isInCorner(maze, robot->position))
    {
        if (canMoveForward(maze, robot)) {
            forward(maze, robot);
            doublePickUpMarker(originalMaze, maze, robot);
        }
        else {
            right(robot);
        }
    }  
}

//BUG: fix situation when barrier is next to corner
void huggingWall (Maze *originalMaze, Maze *maze, Robot *robot) {
                if (isDeadEnd(maze, robot->position)) {
                    backward(maze, robot);
                    right(robot);
                    forwardDoublePickUpMarker(originalMaze, maze, robot);
                }
                else {
                    int numOfBarrier = 0;
                    if (robot->direction == NORTH) {
                        if (isNextLeftWall(maze, robot->position)) {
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
                            backward(maze, robot);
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
                            backward(maze, robot);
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
                            backward(maze, robot);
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
                            backward(maze, robot);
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
                            backward(maze, robot);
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
                                forward(maze, robot);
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
                            backward(maze, robot);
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
                            backward(maze, robot);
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
                                forward(maze, robot);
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
                            backward(maze, robot);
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
                    forward(maze, robot);
                    while (!isForward) {
                    if (canMoveForward(maze, robot)) {
                        forward(maze, robot);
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
                    backward(maze, robot);
                    right(robot);
                    forward(maze, robot);
                    maze->grid[robot->position.y][robot->position.x] = WALKABLE;
                    
                }
                else {
                    if (robot->direction == NORTH) {
                        if (isNextLeftWall(maze, robot->position)) {
                            right(robot);
                            forward(maze, robot);
                            left(robot);
                        }
                        else {
                            left(robot);
                            forward(maze, robot);
                            right(robot);
                        }
                    }
                    else if (robot->direction == SOUTH) {
                        if (isNextRightWall(maze, robot->position)) {
                            right(robot);
                            forward(maze, robot);
                            left(robot);
                        }
                        else {
                            left(robot);
                            forward(maze, robot);
                            right(robot);
                        }
                    }
                      else if (robot->direction == EAST) {
                        if (isNextTopWall(maze, robot->position)) {
                            right(robot);
                            forward(maze, robot);
                            left(robot);
                        }
                        else {
                            left(robot);
                            forward(maze, robot);
                            right(robot);
                        }
                    }
                     else if (robot->direction == WEST) {
                        if (isNextBottomWall(maze, robot->position)) {
                            right(robot);
                            forward(maze, robot);
                            left(robot);
                        }
                        else {
                            left(robot);
                            forward(maze, robot);
                            right(robot);
                        }
                    }

                    maze->grid[robot->position.y][robot->position.x] = WALL;
                }
            }
        if (canMoveForward(maze, robot)) {
            forward(maze, robot);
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
                    forward(maze, robot);
                }
                while (!isForward) {
                    if (canMoveForward(maze, robot)) {
                        forward(maze, robot);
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


