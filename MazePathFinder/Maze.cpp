#include "Maze.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <algorithm>


Maze::Maze(int rows, int cols) : rows(rows), cols(cols) {
    verticalWalls.assign(rows, std::vector<bool>(cols - 1, false));
    horizontalWalls.assign(rows - 1, std::vector<bool>(cols, false));
    visited.assign(rows, std::vector<bool>(cols, false));
    path.assign(rows, std::vector<bool>(cols, false));
}

void Maze::Generate() {
    verticalWalls.assign(rows, std::vector<bool>(cols - 1, false));
    horizontalWalls.assign(rows - 1, std::vector<bool>(cols, false));
    visited.assign(rows, std::vector<bool>(cols, false));

    std::stack<Position> st;
    st.push(Position(0, 0));
    visited[0][0] = true;

    int visitedCount = 1;
    const int total = rows * cols;

    int dx[4] = { -1,1,0,0 };
    int dy[4] = { 0,0,1,-1 };

    while (visitedCount < total) {
        Position cur = st.top();
        int x = cur.X(), y = cur.Y();

        std::vector<int> valid;
        for (int d = 0; d < 4; d++) {
            int nx = x + dx[d];
            int ny = y + dy[d];
            if (nx >= 0 && nx < rows &&
                ny >= 0 && ny < cols &&
                !visited[nx][ny])
            {
                valid.push_back(d);
            }
        }

        if (valid.empty()) {
            st.pop();
            continue;
        }

        int d = valid[rand() % valid.size()];
        int nx = x + dx[d];
        int ny = y + dy[d];

        // Carve walls
        if (d == 0)      horizontalWalls[nx][ny] = true;  // north
        else if (d == 1) horizontalWalls[x][y] = true;    // south
        else if (d == 2) verticalWalls[x][y] = true;      // east
        else if (d == 3) verticalWalls[x][y - 1] = true;    // west

        visited[nx][ny] = true;
        st.push(Position(nx, ny));
        visitedCount++;
    }
}

bool Maze::Solve() {
    visited.assign(rows, std::vector<bool>(cols, false));
    path.assign(rows, std::vector<bool>(cols, false));
    solutionPath.clear();

    bool ok = FindPath(0, 0);

    if (ok) {
        std::reverse(solutionPath.begin(), solutionPath.end());
    }

    return ok;
}


bool Maze::FindPath(int x, int y) {
    if (x < 0 || x >= rows || y < 0 || y >= cols) return false;
    if (visited[x][y]) return false;

    visited[x][y] = true;
    path[x][y] = true;

    // Goal
    if (x == rows - 1 && y == cols - 1) {
        solutionPath.push_back(Position(x, y));  // record goal
        return true;
    }

    // East
    if (y + 1 < cols && verticalWalls[x][y] && FindPath(x, y + 1)) {
        solutionPath.push_back(Position(x, y));
        return true;
    }
    // South
    if (x + 1 < rows && horizontalWalls[x][y] && FindPath(x + 1, y)) {
        solutionPath.push_back(Position(x, y));
        return true;
    }
    // North
    if (x - 1 >= 0 && horizontalWalls[x - 1][y] && FindPath(x - 1, y)) {
        solutionPath.push_back(Position(x, y));
        return true;
    }
    // West
    if (y - 1 >= 0 && verticalWalls[x][y - 1] && FindPath(x, y - 1)) {
        solutionPath.push_back(Position(x, y));
        return true;
    }

    path[x][y] = false;
    return false;
}


void Maze::prepareGeneration() {
    stepStack.push(Position(0, 0));
    visited[0][0] = true;
}

bool Maze::GenerateStep() {
    const int total = rows * cols;

    constexpr int dx[4] = { -1,1,0,0 };
    constexpr int dy[4] = { 0,0,1,-1 };

    if (visitedCountStep < total) {
        Position cur = stepStack.top();
        int x = cur.X(), y = cur.Y();

        std::vector<int> valid;
        for (int d = 0; d < 4; d++) {
            int nx = x + dx[d];
            int ny = y + dy[d];
            if (nx >= 0 && nx < rows &&
                ny >= 0 && ny < cols &&
                !visited[nx][ny])
            {
                valid.push_back(d);
            }
        }

        if (valid.empty()) {
            stepStack.pop();

            if (stepStack.empty()) {
                return true;
            }
            return false;
        }

        int d = valid[rand() % valid.size()];
        int nx = x + dx[d];
        int ny = y + dy[d];

        // Carve walls
        if (d == 0)      horizontalWalls[nx][ny] = true;  // north
        else if (d == 1) horizontalWalls[x][y] = true;    // south
        else if (d == 2) verticalWalls[x][y] = true;      // east
        else if (d == 3) verticalWalls[x][y - 1] = true;    // west

        visited[nx][ny] = true;
        stepStack.push(Position(nx, ny));
        visitedCountStep++;
    }
    else {
        return true;
    }

    return false;
}

void Maze::PrintMaze() {
    Solve();

    std::cout << "+";
    for (int j = 0; j < cols; j++) std::cout << "---+";
    std::cout << "\n";

    for (int i = 0; i < rows; i++) {
        std::cout << "|";
        for (int j = 0; j < cols; j++) {
            if (path[i][j]) std::cout << " . ";
            else std::cout << "   ";

            if (j < cols - 1) {
                if (verticalWalls[i][j]) std::cout << " ";
                else                     std::cout << "|";
            }
            else {
                std::cout << "|";
            }
        }
        std::cout << "\n+";

        for (int j = 0; j < cols; j++) {
            if (i < rows - 1) {
                if (horizontalWalls[i][j]) std::cout << "   ";
                else                        std::cout << "---";
            }
            else {
                std::cout << "---";
            }
            std::cout << "+";
        }
        std::cout << "\n";
    }
}
