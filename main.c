#include <stdio.h>
#include "maze.h"
#include "robot.h"
#include "randomizer.h"
#include "graphics.h"
#include "draw.h"
#include "algorithm.h"
#include "time.h"

//all
int widthSize = 30;
int heightSize = 30;

//stage 2
int colNum = 15;
int rowNum = 15;

//stage 2+
Point sizes;

void drawEverything(Maze *maze, Robot *robot) {
    drawMaze(maze);
    drawRobot(robot);
}

void stage1(void) {
    srand(time(NULL));

    // Create and initialize the maze with the specified dimensions
    Maze maze = createNormalMaze(colNum, rowNum, widthSize, heightSize);
    windowSize(&maze);

    // Place the marker
    for (int i = 0; i < 1; i++) {
    Point endPos = randomPositionNextToWall(&maze);  // End point
    placeMarker(&maze, endPos);
    }

    drawMaze(&maze);
    freeMaze(&maze);
}

void stage2(void) {
    srand(time(NULL));
    sizes = randomSizes(5, 5, 20, 20);

    // Create and initialize the maze with the specified dimensions
    Maze maze = createNormalMaze(colNum, rowNum, widthSize, heightSize);
    windowSize(&maze);
    
    // place the robot
    Robot robot = initializeRobotRandomNotWall(&maze, widthSize, heightSize);

    // Place the marker
    for (int i = 0; i < 1; i++) {
    Point endPos = randomPositionNextToWall(&maze);  // End point
    placeMarker(&maze, endPos);
    }
    
    drawEverything(&maze, &robot);
    
    findAndFollowWall(&maze, &robot);
    freeMaze(&maze);
}

void stage3(void) {
    srand(time(NULL));
    sizes = randomSizes(5, 5, 20, 20);

    // Create and initialize the maze with the specified dimensions
    Maze maze = createNormalMaze(sizes.x, sizes.y, widthSize, heightSize);
    windowSize(&maze);
    
    // place the robot
    Robot robot = initializeRobotRandomNotWall(&maze, widthSize, heightSize);

    // Place the marker
    for (int i = 0; i < 1; i++) {
    Point endPos = randomPositionNextToWall(&maze);  // End point
    placeMarker(&maze, endPos);
    }
    
    drawEverything(&maze, &robot);
    findAndFollowWall(&maze, &robot);
    pickUpMarker(&maze, &robot);
    findCorner(&maze, &robot);
    dropMarker(&maze, &robot);
    freeMaze(&maze);
}

//fix edge case where if the robot get to a starting position xxx
//and move forward but is still also next to a wall that it shouldn't leave a gap xxx
//FIXED
void stage4(void) {
    srand(time(NULL));
    sizes = randomSizes(5, 5, 20, 20);

    // Create and initialize the maze with the specified dimensions
    Maze maze = createNormalMaze(sizes.x, sizes.y, widthSize, heightSize);
    //Maze maze = createNormalMaze(5, 5, widthSize, heightSize);
    windowSize(&maze);
    
    // place the robot
    Robot robot = initializeRobotRandomNotWall(&maze, widthSize, heightSize);
    //Point testing = {5, 2};
    //Robot robot = initializeRobot(testing, SOUTH, widthSize, heightSize);

    // Place the marker
    for (int i = 0; i < 1; i++) {
    Point endPos = randomPositionInsideNotNextToWall(&maze);  // End point
    placeMarker(&maze, endPos);
    //Point testingEndPos = {3, 3};
    //placeMarker(&maze, testingEndPos);
    
    }

    Maze *newMaze = copyMaze(&maze);
    
    drawEverything(&maze, &robot);
    //depthSearch(newMaze, &robot);
    depthSearchSimpler(newMaze, &robot);
    pickUpMarker(&maze, &robot);
    findCorner(&maze, &robot);
    dropMarker(&maze, &robot);
    freeMaze(&maze);
    freeMaze(newMaze);
}

//needs new extended algorithm (one where it doesn't get stuck and able to go to nearest walkable path) 
//and be able to recognize multiple markers
void stage5(void) {
    srand(time(NULL));
    sizes = randomSizes(6, 6, 10, 10);

    // Create and initialize the maze with the specified dimensions
    Maze maze = createNormalMaze(sizes.x, sizes.y, widthSize, heightSize);
    windowSize(&maze);
    
    // place the robot
    Robot robot = initializeRobotRandomNotWall(&maze, widthSize, heightSize);

    // Place the marker
    for (int i = 0; i < 3; i++) {
    Point endPos = randomPositionInsideNotNextToWall(&maze);  // End point
    placeMarker(&maze, endPos);
    }

    // Place the obstacles
    for (int i = 0; i < 1; i++) {
    Point barPos = randomPositionNextToWall(&maze);  // barrier point
    placeBarrier(&maze, barPos);
    }

    Maze *newMaze = copyMaze(&maze);
    
    drawEverything(&maze, &robot);
    depthSearchAdvanced(&maze, newMaze, &robot, 1);
    findCorner(&maze, &robot);
    dropMarker(&maze, &robot);
    
    freeMaze(&maze);
    freeMaze(newMaze);
}

//needs new extended algorithm (one where it doesn't get stuck and able to go to nearest walkable path) 
//and be able to recognize multiple markers
void stage6(void) {
    srand(time(NULL));
    sizes = randomSizes(6, 6, 10, 10);

    // Create and initialize the maze with the specified dimensions
    Maze maze = createIrragularMaze(sizes.x, sizes.y, widthSize, heightSize);
    windowSize(&maze);
    
    // place the robot
    Robot robot = initializeRobotRandomNotWall(&maze, widthSize, heightSize);

    // Place the marker
    for (int i = 0; i < 3; i++) {
    Point endPos = randomPositionInsideNotNextToWall(&maze);  // End point
    placeMarker(&maze, endPos);
    }

    // Place the obstacles
    for (int i = 0; i < 1; i++) {
    Point barPos = randomPositionNextToWall(&maze);  // barrier point
    placeBarrier(&maze, barPos);
    }

    Maze *newMaze = copyMaze(&maze);
    
    drawEverything(&maze, &robot);
    depthSearchAdvanced(&maze, newMaze, &robot, 1);
    findCorner(&maze, &robot);
    dropMarker(&maze, &robot);

    freeMaze(&maze);
    freeMaze(newMaze);
}

//needs new extended algorithm (one where it doesn't get stuck and able to go to nearest walkable path) 
//and be able to recognize multiple markers
void stage7(void) {
    srand(time(NULL));
    sizes = randomSizes(6, 6, 10, 10);

    // Create and initialize the maze with the specified dimensions
    Maze maze = createIrragularMaze(sizes.x, sizes.y, widthSize, heightSize);
    windowSize(&maze);
    
    // place the robot
    Robot robot = initializeRobotRandomNotWall(&maze, widthSize, heightSize);

    // Place the marker
    for (int i = 0; i < 3; i++) {
    Point endPos = randomPositionInsideNotNextToWall(&maze);  // End point
    placeMarker(&maze, endPos);
    }

    // Place the obstacles
    for (int i = 0; i < 1; i++) {
    Point barPos = randomPositionNextToWall(&maze);  // barrier point
    placeBarrier(&maze, barPos);
    }

    Maze *newMaze = copyMaze(&maze);
    
    drawEverything(&maze, &robot);
    depthSearchAdvanced(&maze, newMaze, &robot, 1);
    findCorner(&maze, &robot);
    dropMarker(&maze, &robot);

    freeMaze(&maze);
    freeMaze(newMaze);
}

int main(void) {
    
    //stage1();
    //stage2();
    //stage3();
    //stage4();
    
    /*
    for (int i = 0; i < 5; i++) {
        stage5();
    }
    */
   //stage5();
   stage6();


    return 0;
}
