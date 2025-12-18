#pragma once
#include <vector>
#include <stack>

class Position {
public:
    Position() : x(0), y(0) {}
    Position(int x, int y) : x(x), y(y) {}

    int X() const { return x; }
    int Y() const { return y; }

private:
    int x, y;
};

class Maze {
public:
    Maze(int rows, int cols);

    bool generationDone{ false };
    bool solvingDone{ false };

    void Generate();            // Backtracker (maze generation in one go)
    bool Solve();               // Solves the maze in one go
    void prepareGeneration();   // Prepares first GenerateStep()
    bool GenerateStep();        // Backtracker (maze generation step by step) 
    void PrintMaze();           // CLI print

    // For raylib
    int Rows() const { return rows; }
    int Cols() const { return cols; }
    const auto& VWalls() const { return verticalWalls; }
    const auto& HWalls() const { return horizontalWalls; }
    const auto& Path() const { return path; }
    const auto& SolutionPath() { return solutionPath; }

private:
    int rows, cols;
   
    std::vector<std::vector<bool>> verticalWalls;
    std::vector<std::vector<bool>> horizontalWalls;

    std::vector<std::vector<bool>> visited;
    std::vector<std::vector<bool>> path;

    std::vector<Position> solutionPath;
    std::stack<Position> stepStack;
    
    int visitedCountStep { 1 };
    
    bool FindPath(int x, int y);
};
