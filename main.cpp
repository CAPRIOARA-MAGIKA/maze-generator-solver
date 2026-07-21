#include "maze.h"
#include "generator.h"
#include "solver.h"
#include <iostream>

void checkMazeSize(int& width, int& height){
    bool changed = false;
    if(width%2 == 0){
        width++;
        changed = true;
    }
    if(height%2 == 0){
        height++;
        changed = true;
    }
    if(changed){
        std::cout << "Maze size changed! Width: " << width << ", Height: " << height <<std::endl;
    } 
}

int main(){
    int width, height,response;
    std::cout << "How big should the maze be? Sizes must be odd!" <<std::endl;
    std::cout << "Insert Width: "; std::cin >> width;
    std::cout << "Insert Height: "; std::cin >> height;
    checkMazeSize(width, height);

    Maze myMaze(width, height);
    Generator myGenerator(myMaze);
    Solver mySolver(myMaze);
    myGenerator.generateMaze();

    std::cout << "Do you want to solve the maze: "; std::cin >> response;
    std::cout << std::endl << std::endl << std::endl;

    mySolver.solveMaze();
}