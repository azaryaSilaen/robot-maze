// algorithm.h
#ifndef ALGORITHM_H
#define ALGORITHM_H

#include "maze.h"
#include "robot.h"

//finding
void findAndFollowWall (Maze *maze, Robot *robot);
void findCorner (Maze *maze, Robot *robot);
Point findClosestCorner(Maze *maze, Point position);

// algorithms/search used
void depthSearch (Maze *maze, Robot *robot);
void depthSearchSimpler (Maze *maze, Robot *robot);
void depthSearchAdvanced (Maze *originalMaze, Maze *maze, Robot *robot, int thickness);

#endif // ALGORITHM_H
