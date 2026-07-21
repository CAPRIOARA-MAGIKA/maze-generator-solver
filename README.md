# Maze Generator and Solver

A simple C++ console application built as a learning project to explore basic maze generation and pathfinding algorithms.

## Overview

This project generates a grid-based maze with random entry/exit points and solves it visually in the terminal.

- **Generation:** Uses **Recursive Backtracking (Randomized DFS)** to carve paths through the grid.
- **Solving:** Uses **Breadth-First Search (BFS)** to find the shortest path from start to end.
- **Rendering:** Displays walls, paths, and solutions directly in the terminal using ANSI escape codes for coloring.

## Features

- Custom maze dimensions (automatically formatted to odd dimensions for proper wall alignment).
- Randomized start and end points placed on maze outer edges.
- Visual solution path displayed in green `*` characters.

## Build and Run

Compile all `.cpp` files and then run the executable.