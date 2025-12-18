#include <iostream>
#include <cstdlib>
#include <ctime>
#include "Maze.h"


int main(int argc, char* argv[]) {
    if (argc != 3 && argc != 4) {
        std::cout << "Usage: mazegen <rows> <columns> [seed]\n";
        return 1;
    }

    int rows = std::atoi(argv[1]);
    int columns = std::atoi(argv[2]);

    if (rows <= 0 || columns <= 0) {
        std::cerr << "Error: rows and columns must be positive integers.\n";
        return 1;
    }

    if (argc == 4) {
        int seed = std::atoi(argv[3]);
        std::srand(seed);
    }
    else {
        unsigned int randomSeed = static_cast<unsigned>(std::time(nullptr));
        std::srand(randomSeed);
        std::cout << "Seed used: " << randomSeed << "\n";
    }

    Maze maze(rows, columns);
    maze.Generate();
    if (maze.Solve() == true) {
        maze.PrintMaze();
    }
    else {
        std::cout << "Alert: Couldn't find path!" << std::endl;
    }

    return 0;
}