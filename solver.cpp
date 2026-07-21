#include "solver.h"
#include <utility>
#include <queue>
#include <array>
#include <vector>
#include <iostream>

Solver::Solver(Maze& maze) : m_maze(maze){}

std::pair<int,int> Solver::getNextCell(Direction dir, int x, int y){
    switch(dir){
        case Direction::UP:
            return {x,y-1};
            break;
        case Direction::DOWN:
            return {x,y+1};
            break;
        case Direction::LEFT:
            return {x-1,y};
            break;
        case Direction::RIGHT:
            return {x+1,y};
            break;
    }
    return {x,y};
}

std::pair<int,int> Solver::getWallPointInward(std::pair<int,int> Point){
    if(Point.first == 0){
        return {Point.first+1, Point.second};
    }
    if(Point.first == m_maze.getWidth()-1){
        return {Point.first-1, Point.second};
    }
    if(Point.second == 0){       
        return {Point.first, Point.second+1};          
    }
    if(Point.second == m_maze.getHeight()-1){
        return {Point.first, Point.second-1};
    }
    return Point;
}

void Solver::makeSolution(int startx, int starty){
    std::pair<int,int> end = getSolverEnd();

    std::array<Direction,4> directions = {
        Direction::UP,
        Direction::DOWN,
        Direction::LEFT,
        Direction::RIGHT
    };

    std::queue<std::pair<int,int>> queue;
    queue.push({startx,starty});

    std::vector<std::vector<bool>> visitedCell(m_maze.getWidth(), std::vector<bool>(m_maze.getHeight(), false));
    visitedCell[startx][starty] = true;

    std::vector<std::vector<std::pair<int,int>>> parent (m_maze.getWidth(), std::vector<std::pair<int,int>>(m_maze.getHeight(), {-1,-1}));

    bool found = false;

    while(!queue.empty()){
        std::pair<int,int> cell = queue.front();
        queue.pop();

        if(cell.first == end.first && cell.second == end.second){
            found = true;
            break;
        }

        for(Direction dir : directions){
            int nextX = getNextCell(dir, cell.first, cell.second).first;
            int nextY = getNextCell(dir, cell.first, cell.second).second;

            if(nextX >= 0 && nextX < m_maze.getWidth() && nextY >= 0 && nextY < m_maze.getHeight()){
                if(m_maze.getCell(nextX,nextY) == 0 && !visitedCell[nextX][nextY]){
                    visitedCell[nextX][nextY] = true;
                    parent[nextX][nextY] = cell;
                    queue.push({nextX,nextY});

                }
            }
        }
    }

    if(found){
        std::pair<int,int> cell = end;
        while(cell.first != startx || cell.second != starty){
            m_maze.setCell(cell.first,cell.second,2);
            std::pair<int,int> previousCell = parent[cell.first][cell.second];
            cell = previousCell;
        }
        m_maze.setCell(startx, starty, 2);
    }
}

void Solver::solveMaze(){
    setSolverStart(getWallPointInward(m_maze.getStart()));
    setSolverEnd(getWallPointInward(m_maze.getEnd()));
    m_maze.setCell(m_maze.getStart().first, m_maze.getStart().second, 2);
    makeSolution(getSolverStart().first, getSolverStart().second);
    m_maze.setCell(m_maze.getEnd().first, m_maze.getEnd().second, 2);
    m_maze.printMaze();
}