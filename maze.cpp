#include "maze.h"
#include <iostream>
#include <random>
#include <algorithm>
#include <array>
#include <vector>

Maze::Maze(int w, int h) : width(w), height(h){
    grid = std::vector<std::vector<int>>(width, std::vector<int>(height, 1));
}

void Maze::printMaze(){
    for(int i=0; i<height; i++){
        for(int j=0; j<width; j++){
            switch(grid[j][i]){
                case 0:
                    std::cout << ' '; //Celula goala
                    break;
                case 1:
                    std::cout << "\033[90m" << '#' << "\033[0m"; //Zid
                    break;
                case 2:
                    std::cout << "\033[92m" << '*' << "\033[0m"; //Ce pune solver-ul
                    break;
            }
        }
        std::cout << std::endl;
    }
}

bool Maze::isWall(int x, int y){
    return grid[x][y];
}
