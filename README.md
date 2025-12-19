# Maze Generator & Pathfinding Visualizer

![Maze Generator and Pathfinding Demo](MazeGenGif.gif)

A C++ project that generates mazes using a **depth-first search (recursive backtracker)** algorithm and visualizes the process step-by-step using **raylib**.  
After generation, the maze is solved and the solution path is revealed gradually.
This project was built to explore:
- algorithm visualization
- state-based animation
- logic and rendering
- interactive controls

---

## Features

- **Menu screen**
- **Step-by-step maze generation**
- **Adjustable generation speed at runtime**
- **Maze solving with animated path reveal**

---

## Controls

### Menu
- **ENTER** – Start maze generation

### During Generation
- **UP Arrow** – Increase generation speed
- **DOWN Arrow** – Decrease generation speed

### After Generation
- **SPACE** – Solve the maze
- **Hold SPACE** – Reveal the solution path step-by-step

### General
- **M** – Return to menu
- **R** – Restart

---

## Build Instructions

### Requirements
- C++17 compatible compiler
- **raylib**
- CMake