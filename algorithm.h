// algorithm.h
#ifndef ALGORITHM_H
#define ALGORITHM_H

#include "maze.h"
#include "robot.h"

// simple
void findAndFollowWall (Maze *maze, Robot *robot);
void findCorner (Maze *maze, Robot *robot);
void depthSearch (Maze *maze, Robot *robot);
void depthSearchAdvanced (Maze *maze, Robot *robot);

#endif // ALGORITHM_H
