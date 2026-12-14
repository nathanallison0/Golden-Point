# Golden Point

A game engine using the graphics library SDL3 with a raycasting algorithm to simulate a 3D space on a 2D plane. A demo of the project can be found [here](https://nathanallison0.github.io).

## Features:
- A two-dimensional map that can be traversed by the player in first person
- Customizable sprites that inhabit the world
- A top-down view where the camera can move independently from the player
- Textures for the walls, floor, and ceiling, including a sky texture
- A terminal for debugging where the user can make save states and change variables during runtime

## In the works:
- A GUI system similar to HTML
- Networked play
- GPU shaders

## Significant files and modules:
- [Main project file](realRaycast/src/engine.c)
- [Raycasting algorithm](realRaycast/src/raycasts.c)
- [Pathfinding](realRaycast/src/pathfind.c)
- [GUI](GUI/src)

**First person view:**\
<img src="media/fpv.png" width="640">

**Top-down view:**\
<img src="media/map.png" width="640">

**Terminal:**\
<img src="media/terminal.png" width="640">
