#include <stdio.h>
#include "maze.h"
#include "robot.h"
#include "randomizer.h"
#include "graphics.h"
#include "draw.h"
#include "algorithm.h"
#include "time.h"

int main() {
    int widthSize = 30;
    int heightSize = 30;
    srand(time(NULL));
    Point sizes = randomSizes(5, 5, 20, 20);

    // Create and initialize the maze with the specified dimensions
    Maze maze = createNormalMaze(sizes.y, sizes.x, widthSize, heightSize);
    windowSize(&maze);
    
    // place the robot
    Robot robot = initializeRobotRandomNotWall(&maze, widthSize, heightSize);

    // Place the marker
    for (int i = 0; i < 1; i++) {
    Point endPos = randomPositionNextToWall(&maze);  // End point
    placeMarker(&maze, endPos);
    }

    // draw everything
    drawMaze(&maze);
    drawRobot(&robot);

    findAndFollowWall(&maze, &robot);

    return 0;
}