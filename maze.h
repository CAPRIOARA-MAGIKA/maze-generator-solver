#pragma once
#include <vector>
#include <utility>
#include <random>

class Maze {
    private:
        const int width;
        const int height;
        std::vector<std::vector<int>> grid;
        std::pair<int, int> start;
        std::pair<int, int> end;
    public:
        Maze(int w, int h);
        
        int getCell(int x, int y) const {return grid[x][y];}   //Aici is getters
        std::pair<int, int> getStart() const {return start;}       
        std::pair<int, int> getEnd() const {return end;}  
        int getWidth() const {return width;}
        int getHeight() const {return height;}       
        
        void setCell(int x, int y, int value) {grid[x][y] = value;} //Aici is setters
        void setStart(int x, int y) {start = {x, y};}
        void setEnd(int x, int y) {end = {x, y};}

        void printMaze();  //Functie sa arate maze-ul
        
        bool isWall(int x, int y);     //functie sa verifice daca e zid (Tehnic getCell face acelasi lucru, dar n-am chef sa il schimb.)
};