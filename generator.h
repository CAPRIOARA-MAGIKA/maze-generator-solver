#pragma once
#include "maze.h"
#include <utility>

class Generator{
    private:
        Maze& m_maze;
        std::mt19937 g{std::random_device{}()};
        enum class Direction{
            UP,
            DOWN,
            LEFT,
            RIGHT
        };

        enum class Edge {
            TOP,
            BOTTOM,
            LEFT,
            RIGHT
        };

        int randomNumber(int x);   //Alege un numar random de la 1 la x
        void checkPathInward(std::pair<int, int>& point);  //Verifica daca iesirea si intrarea sunt deschise (daca nu, alege un punct la -1 sau +1 distanta)
        std::pair<int, int> getPointFromEdge(Edge edge);   //Ia 2 puncte random de pe conturul maze-ului (Sa fie pe muchii diferite)
        std::array<Direction, 4> getRandomDirection();   //Ia o directie random pentru makePath()

    public:
        Generator(Maze& maze);

        void generateMaze(); //Sa genereze maze-ul folosind toate functiile din generate + print-ul din maze
        void makeStartEnd();
        void makePath(int x, int y);
};