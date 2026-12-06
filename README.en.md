🌎 **Leia em [Português](README.md)**

# 3D Engine

A 3D engine in development, implemented in C++17 with SDL2, that can already load and display three-dimensional models in the OBJ format.

## About the Project

The project aims to build a custom 3D engine from the ground up, covering mathematical and graphics fundamentals up to the systems required to run games.

Currently, the focus is on building the core structure of the engine and implementing a 3D rendering pipeline.

## Technologies

- **C++17** — programming language.
- **SDL2** — window creation, event handling, and application support.
- **CMake** — build configuration and management.
- **OBJ** — format used to load 3D models.

## OBJ Model Loading

The current loader parses vertex positions and faces from the OBJ file. Faces are converted into triangles, allowing models with triangular faces or polygons with more than three vertices to be represented by the engine's mesh structure.

Texture coordinate indices (`vt`) and normal indices (`vn`) are not stored yet. Although the parser can extract position indices from references such as `v`, `v/vt`, `v//vn`, and `v/vt/vn`, only position indices are used.

Consequently, the loader does not yet preserve texture, normal, or material data from the OBJ file. Fan triangulation is also a simplified approach, better suited to convex polygons.

## How to Run

### Prerequisites

- A C++ compiler with C++17 support;
- CMake 3.28 or higher;
- SDL2 installed and configured so CMake can find it.

### Building

From the project root, run:

```bash
cmake -S . -B build
cmake --build build
```

### Running

The executable takes the path to an OBJ model as an argument. For example, on Linux:

```
./build/Engine3D 3Dmodel.obj
```

On Windows, the executable path depends on the generator used by CMake. With Visual Studio, for example:

```
.\build\Debug\Engine3D.exe 3Dmodel.obj
```

Relative model paths are resolved from the working directory where the program is run. Therefore, run the commands from the project root or provide an appropriate path.