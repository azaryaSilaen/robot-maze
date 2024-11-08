#include "robot.h"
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

