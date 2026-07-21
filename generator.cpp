#include "generator.h"
#include <algorithm>
#include <random>
#include <array>

Generator::Generator(Maze& maze) : m_maze(maze){}

std::array<Generator::Direction, 4> Generator::getRandomDirection(){
    static std::random_device rd;
    static std::mt19937 g(rd());
    std::array<Direction,4> directions = {
        Direction::UP, 
        Direction::DOWN, 
        Direction::LEFT, 
        Direction::RIGHT
    };

    std::shuffle(directions.begin(), directions.end(), g);
    return directions;
}

void Generator::makePath(int x, int y){
    std::array<Direction,4> dir = getRandomDirection();

    for(Direction direction : dir){
        if(direction == Direction::UP && y > 2 && m_maze.isWall(x,y-2) ) {
            m_maze.setCell(x,y-2,0);
            m_maze.setCell(x,y-1,0);
            makePath(x,y-2);
        }
        if(direction == Direction::DOWN && y < m_maze.getHeight()-3 && m_maze.isWall(x,y+2) ) {
            m_maze.setCell(x,y+2,0);
            m_maze.setCell(x,y+1,0);
            makePath(x,y+2);
        }
        if(direction == Direction::LEFT && x > 2 && m_maze.isWall(x-2,y) ) {
            m_maze.setCell(x-2,y,0);
            m_maze.setCell(x-1,y,0);
            makePath(x-2,y);
        }
        if(direction == Direction::RIGHT && x < m_maze.getWidth()-3 && m_maze.isWall(x+2,y) ) {
            m_maze.setCell(x+2,y,0);
            m_maze.setCell(x+1,y,0);
            makePath(x+2,y);
        }
    }
}

void Generator::makeStartEnd(){
    std::array<Edge,4> edges = {
        Edge::TOP,
        Edge::BOTTOM,
        Edge::LEFT,
        Edge::RIGHT
    };

    int random1 = randomNumber(3);
    int random2 = randomNumber(2);

    if(random1 == random2){
        random2++;
    }

    m_maze.setStart(getPointFromEdge(edges[random1]).first, getPointFromEdge(edges[random1]).second);
    m_maze.setEnd(getPointFromEdge(edges[random2]).first, getPointFromEdge(edges[random2]).second);

    std::pair<int,int> newStart = m_maze.getStart();
    std::pair<int,int> newEnd = m_maze.getEnd();

    checkPathInward(newStart);
    checkPathInward(newEnd);

    m_maze.setCell(newStart.first, newStart.second, 0);
    m_maze.setCell(newEnd.first, newEnd.second, 0);

    m_maze.setStart(newStart.first, newStart.second);
    m_maze.setEnd(newEnd.first, newEnd.second);

}

std::pair<int, int> Generator::getPointFromEdge(Edge edge) {
    if(edge == Edge::TOP){
        return {1+randomNumber(m_maze.getWidth()-3), 0};
    }   
    if(edge == Edge::BOTTOM){
        return {1+randomNumber(m_maze.getWidth()-3), m_maze.getHeight()-1};
    } 
    if(edge == Edge::LEFT) {
        return {0, 1+randomNumber(m_maze.getHeight()-3)};
    }   
    return {m_maze.getWidth()-1, 1+randomNumber(m_maze.getHeight()-3)};
}

void Generator::checkPathInward(std::pair<int, int>& point){
    if(point.first == 0 && m_maze.isWall(1,point.second)){
        if(point.second < m_maze.getHeight()/2){
            point.second++;
        } 
        else {
            point.second--;     
        }
    }
    else if(point.first == m_maze.getWidth()-1 && m_maze.isWall(m_maze.getWidth()-2,point.second)){
        if(point.second < m_maze.getHeight()/2){
            point.second++;
        } 
        else {
            point.second--;     
        }
    }
    else if(point.second == 0 && m_maze.isWall(point.first,1)){
        if(point.first < m_maze.getWidth()/2){
            point.first++;
        } 
        else {
            point.first--;     
        }
    }
    else if(point.second == m_maze.getHeight()-1 && m_maze.isWall(point.first,m_maze.getHeight()-2)){
        if(point.first < m_maze.getWidth()/2){
            point.first++;
        } 
        else {
            point.first--;     
        }
    }
}

int Generator::randomNumber(int x){
    std::uniform_int_distribution<int> distr(0, x);
    return distr(g);
}

void Generator::generateMaze(){
    makeStartEnd();
    makePath(1,1);
    m_maze.printMaze();
}


