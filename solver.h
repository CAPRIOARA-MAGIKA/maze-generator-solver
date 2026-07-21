#pragma once
#include "maze.h"
#include <utility>

class Solver{
    private:
        Maze& m_maze;

        std::pair<int,int> solverStart;
        std::pair<int,int> solverEnd;

        enum class Direction{
            UP,
            DOWN,
            LEFT,
            RIGHT
        };

        std::pair<int,int> getNextCell(Direction dir, int x, int y);
    public:
        Solver(Maze& maze);

        std::pair<int, int> getSolverStart() const {return solverStart;}       
        std::pair<int, int> getSolverEnd() const {return solverEnd;}

        void setSolverStart(std::pair<int,int> start) {solverStart = start;}
        void setSolverEnd(std::pair<int,int> end) {solverEnd = end;}

        std::pair<int,int> getWallPointInward(std::pair<int,int> start);

        void makeSolution(int x, int y);
        void solveMaze();
};