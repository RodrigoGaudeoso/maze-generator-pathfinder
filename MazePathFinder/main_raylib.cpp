#include "raylib.h"
#include <ctime>
#include <cstdlib>
#include <string>
#include "Maze.h"

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 800

enum class AppState {
    Menu,
    Running
};

int main() {
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Maze Generator & Path Finder");
    SetTargetFPS(60);
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    unsigned int mazeRows = 20;
    unsigned int mazeCols = 20;

    Maze maze(mazeRows, mazeCols);

    int cell = 30;
    int offset = 20;
    int offsetPath = cell / 2;
    int visiblePathLength = 0;

    float genSpeed = 60.0f;
    float genAccumulator = 0.0f;

    AppState state = AppState::Menu;

    auto startRun = [&]() {
        visiblePathLength = 0;
        genSpeed = 60.0f;
        genAccumulator = 0.0f;

        // Reset maze run state
        maze.generationDone = false;
        maze.solvingDone = false;
        maze.prepareGeneration();
        };

    while (!WindowShouldClose()) {
        if (state == AppState::Menu) {
            if (IsKeyPressed(KEY_ENTER)) {
                startRun();
                state = AppState::Running;
            }
        }
        else if (state == AppState::Running) {

            genAccumulator += GetFrameTime();

            if (IsKeyPressed(KEY_UP))   genSpeed *= 2.0f;
            if (IsKeyPressed(KEY_DOWN)) genSpeed /= 2.0f;
            if (genSpeed <= 0.0f) genSpeed = 1.0f;

            // Step-by-step generation
            if (!maze.generationDone) {
                const float stepInterval = 1.0f / genSpeed;

                while (genAccumulator >= stepInterval && !maze.generationDone) {
                    maze.generationDone = maze.GenerateStep();
                    genAccumulator -= stepInterval;
                }
            }
            else {
                if (!maze.solvingDone && IsKeyPressed(KEY_SPACE)) {
                    maze.Solve();
                    maze.solvingDone = true;
                    visiblePathLength = 0;
                }

                if (maze.solvingDone && IsKeyDown(KEY_SPACE)) {
                    if (visiblePathLength < (int)maze.SolutionPath().size()) {
                        visiblePathLength++;
                    }
                }
            }

            if (IsKeyPressed(KEY_R)) {
                startRun();
            }

            if (IsKeyPressed(KEY_M)) {
                state = AppState::Menu;
            }
        }

        BeginDrawing();
        ClearBackground(BLACK);

        if (state == AppState::Menu) {
            const char* title = "Maze Generator & Path Finder";
            DrawText(title, 80, 120, 40, RAYWHITE);

            DrawText("ENTER  - Start", 80, 220, 24, RAYWHITE);
            DrawText("UP/DOWN - Generate faster/slower", 80, 260, 24, RAYWHITE);
            DrawText("SPACE  - Solve generated maze + reveal path", 80, 300, 24, RAYWHITE);
            DrawText("M      - Menu", 80, 340, 24, RAYWHITE);

            EndDrawing();
            continue;
        }

        int hudY = offset + (int)mazeRows * cell + 30;

        DrawText("UP/DOWN: gen speed | SPACE: solve/reveal | R: restart | M: menu", 20, hudY, 18, RAYWHITE);
        DrawText(TextFormat("Gen speed: %.1f steps/s", genSpeed), 20, hudY + 25, 18, RAYWHITE);



        if (!maze.generationDone) {
            DrawText("Generating...", 20, hudY + 50, 18, GREEN);
        }
        else if (!maze.solvingDone) {
            DrawText("Generation done. Press SPACE to solve.", 20, hudY + 50, 18, GREEN);
        }
        else {
            DrawText("Solved. Hold SPACE to reveal the path.", 20, hudY + 50, 18, GREEN);
        }

        DrawLine(offset, offset, offset, offset + mazeRows * cell, RAYWHITE);
        DrawLine(offset, offset, offset + mazeCols * cell, offset, RAYWHITE);
        DrawLine(offset + mazeCols * cell, offset, offset + mazeCols * cell, offset + mazeRows * cell, RAYWHITE);
        DrawLine(offset, offset + mazeRows * cell, offset + mazeCols * cell, offset + mazeRows * cell, RAYWHITE);

        for (int i = 0; i < maze.Rows(); i++) {
            for (int j = 0; j < maze.Cols() - 1; j++) {
                if (!maze.VWalls()[i][j]) {
                    DrawLine(offset + (j + 1) * cell,
                        offset + i * cell,
                        offset + (j + 1) * cell,
                        offset + (i + 1) * cell,
                        RAYWHITE);
                }
            }
        }

        for (int i = 0; i < maze.Rows() - 1; i++) {
            for (int j = 0; j < maze.Cols(); j++) {
                if (!maze.HWalls()[i][j]) {
                    DrawLine(offset + j * cell,
                        offset + (i + 1) * cell,
                        offset + (j + 1) * cell,
                        offset + (i + 1) * cell,
                        RAYWHITE);
                }
            }
        }

        for (int i = 0; i < visiblePathLength; i++) {
            auto p = maze.SolutionPath()[i];

            float screenX = offset + offsetPath + p.Y() * cell;
            float screenY = offset + offsetPath + p.X() * cell;

            DrawCircle(screenX, screenY, cell / 12.0f, GREEN);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
