*This project has been created as part of the 42 curriculum by dkittaya.*

# Description

 Cub3d is a 3D graphical project inspired by Wolfenstein 3D. 
 
 The goal of this project is to create a simple 3D maze engine using raycasting, reproducing a first-person perspective from a 2D map.

# Features

* 3D rendering using raycasting.

* First-person player movement.

* Camera rotation.

* Wall collision detection.

* Textured walls.

* Different textures depending on wall orientation.

* Floor and ceiling color configuration.

* Map parsing and validation.

* Error handling and resource management

* Event handling and keyboard input.

# Technical Concepts

## Raycasting

Raycasting is the core technique used to generate the 3D environment.

For each vertical column of pixels on the screen, a ray is cast from the player's position into the 2D map.

The engine calculates the distance between the player and the first wall hit by the ray. This distance is then used to determine the height of the corresponding wall slice on screen.

## DDA Algorithm

The Digital DIfferential Analyzer (DDA) algorithm is used to efficiently determine which grid cell a ray enters next.

Instead of checking every point along the ray, DDA advances from one grid cell to another until it detects a wall.

## Vector

The rendering engine relies on vector operations and trigonometry to calculate :

* Ray directions.
* Player orientation.
* Distances between the player and walls.
* Wall projection heights.
* Texture coordinates.

## MiniLibX

MiniLibX is the graphical library provided by 42.

It is used to :

* Create and manage windows.
* Display images.
* Handle keyboard and mouse events.
* Render the final frame.

---

# Configuration File

The game uses `.cub` configuration files to define the evironment.

A configuration file contains :
* `NO`: North wall texture path.
* `SO`: South wall texture path.
* `WE`: West wall texture path.
* `EA`: East wall texture path.
* `F`: Floor color (RGB).
* `C`: Ceiling color (RGB).

And the 2D map, defining the structure of the maze and the player's starting position and direction.

```
NO ./texture/north.xpm
SO ./texture/south.xpm
WE ./texture/west.xpm
EA ./texture/east.xpm

F 220,100,0
C 225,30,0

111111111
100000001
100N00001
100000001
111111111
```

---

# Instructions

## Requirements

* git
* GCC or Clang
* make
* MiniLibX
* X11 libraries (Linux)

---

## Installation

* Clone project :

```
git clone git@github.com:SunburnGG/cub3d.git
cd cub3d
```

## MiniLibX Configuration

```
cd minilibx-linux
make
cd ..
```

## Compile

* Compile the application :
```
make
```

* Clean .obj from compilation :
```
make clean
```

* Clean the application :
```
make fclean
```

* Recompile the application :
```
make re
```

## Usage

Run the application using :
```
./cub3d <map.cub>
```

### Controls


Key	| Action      			|
--- |---------------------- |
W	| Move Forward 			|
S	| Move Backward			|
A	| Move Left    			|
D	| Move Right   			|
J	| Rotate camera left	|
L	| Rotate camera right	|
ESC	| Exit the game			|

---

# Project Structure

```
.
├── include
├── libft
│   └── src
├── minilibx-linux
│   ├── man
│   │   ├── man1
│   │   └── man3
│   └── test
├── src
│   └── exec
└── texture
```

---

# Resources

* **Raycasting**
	- https://lodev.org/cgtutor/raycasting.html
	- 

* **DDA Algorithm**
	- https://en.wikipedia.org/wiki/Digital_differential_analyzer_(graphics_algorithm)

* **MiniLibX**
	- https://harm-smits.github.io/42docs/libs/minilibx

---

# AI Usage

AI tools were used as a learning and documentation aid, but not to automatically generate the final project code.

AI assistance was used for:

* Understanding Raycasting
* Clarifying technical engine behavior
* Debugging specific issues
* Generating examples for documentation and testing

All architectural decisions, implementation, debugging, and testing were performed manually by the project authors.

---

# Author

- Denis Kittayaso `dkittaya`

---

# License

This project was developed as part of the 42 School curriculum and is intended for educational purposes.
