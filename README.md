*This project has been created as part of the 42 curriculum by rchaumei, lchambos.*

# Cub3D

## Description

Cub3D is a graphical project inspired by early first-person shooter games such as Wolfenstein 3D. Its primary objective is to implement a basic 3D rendering engine using raycasting, allowing the player to navigate a maze from a first-person perspective.

The project is built using the MiniLibX graphical library and focuses on understanding low-level rendering techniques, including projection, texture mapping, and real-time input handling.

Key features include:

- Real-time 3D rendering using raycasting
- Player movement and camera rotation
- Wall textures and sprite management
- Basic collision detection
- Configurable map parsing from a .cub file

This project emphasizes mathematical concepts such as vector calculations, trigonometry, and coordinate transformations, as well as structured programming and performance optimization.

## Instructions

### Requirements

Clone the repository and compile the project using:
```bash
git clone <repository_url>
cd cub3d
make
```

Available Makefile rules:
- make — compile the project
- make clean — remove object files
- make fclean — remove object files and executable
- make re — rebuild the project

### Execution

Run the program with a valid map file:
```bash
./cub3D maps/example.cub
```

Controls
- W, A, S, D — move the player
- ← / → — rotate the camera
- ESC — exit the program


## Resources

### General References
- Raycasting principles:
https://lodev.org/cgtutor/raycasting.html
- MiniLibX documentation:
https://harm-smits.github.io/42docs/libs/minilibx
- Trigonometry and vectors:
https://www.khanacademy.org/math/trigonometry
- Wolfenstein 3D architecture overview:
https://fabiensanglard.net/gebbwolf3d/

Project-Specific Concepts
- Grid-based map parsing and validation
- DDA (Digital Differential Analysis) algorithm for ray traversal
- Texture mapping techniques
- Event-driven programming with MiniLibX

### Use of AI

AI tools were used as supplementary aids during the development of this project. Their usage includes:

- Clarifying theoretical concepts such as raycasting and DDA
- Assisting in debugging specific issues and edge cases
- Providing guidance on structuring code and improving readability
- Suggesting optimizations for rendering and memory management

All core logic, implementation, and validation were designed, written, and reviewed manually to ensure full understanding of the project requirements.