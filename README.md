# CSE 528 Final Project (Fall 2025)

Pranav Sista
115603084

## Overview
This is the code for running the cel-shading algorithm that has been proposed in the research paper "Cartoon-Looking Rendering of 3D-Scenes" by Phillipe Decaudin. The algorithm has been implemented as a modern OpenGL program with GLFW as the windowing toolkit. The user can move the camera around to view the scene from various perspectives. While doing so, the user can toggle between cel-shaded mode and regular mode. There are multiple scenes that can be viewed.

## Usage
Moving the camera:
The camera can be moved using 'W', 'A', 'S', and 'D' keys. To rotate the camera, left click and drag the mouse around the scene.

Instructions for toggling to cel-shading mode:
To view the scene in cel-shaded mode, press 'C'. The scene can be viewed in cel-shaded mode from any perspective, and while moving the camera.

Switching between different scenes:
Different number buttons correspond to different scenes that can be viewed.
Press '1' to view a scene with 2 spheres, with one occluded by the other.
Press '2' to view a scene that shows off how shadows are projected onto a surface.
Press '3' to view a scene where intersections between various objects are outlined.
Press '4' to view a scene where cones, cubes, and a sphere are arranged in a line and spaced such that they are projecting shadows onto each other.

Toggling the Line Axis:
To toggle whether the coordinate axes should be displayed, press 'T'

## Notes
The shadow projection may not be accurate as I was not able to fully resolve peter panning.
If you want to add your own scenes using sphere, cuboid, and cone primitives, modify src/shape/sceneBuilder.cpp and include/shape/sceneBuilder.h. You can also add multiple lights if you wish.

## Dependencies

- OpenGL (Required for Both Versions):
```bash
sudo add-apt-repository ppa:kisak/kisak-mesa
sudo apt update
sudo apt-get dist-upgrade
sudo reboot
```
- Further Needed for the C/C++ Version: 
  - [GLAD](https://glad.dav1d.de/)
    - Configuration w.r.t. results of `sudo glxinfo | grep "OpenGL`
    - Command `glxinfo` needs `mesa-utils`
  - Remaining dependencies could be installed via apt:
  ```bash
  apt install libopencv-dev libglm-dev libglew-dev libglfw3-dev mesa-utils libx11-dev libxi-dev libxrandr-dev
  ```
- Further Needed for the Python Version (from PyPI):
```bash
pip install numpy PyOpenGL PyGLM glfw
```

## Compile & Run

- C/C++ Version (Run inside `CSE-528-Computer-Graphics-Final-Project/`): 
```bash
mkdir build
cd build
cmake -DMAKE_BUILD_TYPE=Release ..
make 
cd ..
./build/fp
```

## External Resources
The following external resources were used extensively for implementing this algorithm.

- Decaudin, Philippe (1996). “Cartoon-looking rendering of 3D-scenes”. In: Syntim Project Inria 6.4.
- Vries, Joey de (2019). Shadow Mapping. URL: https://learnopengl.com/Advanced-Lighting/Shadows/Shadow-Mapping
- Vries, Joey de (2014a). Deferred Shading. URL: https://learnopengl.com/advanced-lighting/deferred-shading.
- Vries, Joey de (2014b). Depth Testing. URL: https://learnopengl.com/Advanced-OpenGL/Depth-testing.