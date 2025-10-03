# Introduction to Computer Graphics – Practical Assignments (TU Dresden)

This repository contains my solutions for the practical exercises in the **"Einführung in die Computergrafik"** course at TU Dresden.  
The goal is to gradually implement key algorithms of computer graphics – from rasterization to ray tracing.

---

## 📂 Repository Structure

### Exercise 1 – Tree Data Structures
- **Core Implementations**:
  - Dynamic tree structure with the `node` class (creation, child management, RAII-style cleanup)
  - Construction of complete trees via `node::create_complete_tree()`
- **Traversal & Cycle Handling**:
  - Recursive printing through stream-operator overloading
  - Cycle-safe traversals (`traverseWithDetection`, `iterativeTraverse`)
- **Completed Tasks**: 1.1.1–1.3.3 including bonus tasks listed in `1/readme.txt`

### Exercise 2 – Rasterization and Filling Algorithms
- **Line Rasterization**:  
  - Digital Differential Analyzer (DDA)  
  - Bresenham’s Algorithm  
- **Fill Algorithms**:  
  - Recursive Flood-Fill  
  - Non-Recursive Filling (FIFO using `std::deque`)  
- **Bonus Tasks**: rectangle drawing, Bresenham circle, star rasterizer, scanline filling, sweep-line triangle filling.

### Exercise 3 – OpenGL 3D Programming
- **Cubes and Transformations**:  
  - Manual cube rendering (no `glutSolidCube`)  
  - Multiple transformed cubes using `glPushMatrix` / `glPopMatrix`  
- **Terrain Visualization**:  
  - Grid generation  
  - Heightmap and wireframe terrain  
  - Normal calculation & lighting  
  - Texturing  
- **Bonus Tasks**: Marching Squares, display lists, orthographic views, recursive cubes, Core Profile with shaders.

### Exercise 4 – Curves
- **Parametric Curves**:  
  - Lagrange, Bézier, Hermite, BSpline  
- **Basis Function Evaluation & Visualization**  
- **Rendering of Curves**  
- **Bonus Tasks**:  
  - De Casteljau scheme for Bézier curves  
  - Interactive knot vector for BSplines  
  - Fast De Boor algorithm  
  - Extended Hermite splines

### Exercise 5 – Ray Tracing
- **Intersection Calculations**: ray-sphere, ray-triangle  
- **Shading Models**: Phong, Blinn-Phong  
- **Light Sources**: point light, spot light  
- **Recursive Ray Tracing**: reflections  
- **Bonus Tasks**: cone, torus, area lights, refraction, kd-tree with SAH, scene description format.

---

## ⚙️ Technologies
- **C++11/14**  
- **OpenGL (Legacy + Core Profile)**  
- **CMake / Visual Studio**  
- **BMP/TGA textures, OBJ models**  
- **Standard computer graphics algorithms as taught in TU Dresden course**

---

## 🎓 Course Context
This work is part of the **Introduction to Computer Graphics** course at **Technische Universität Dresden**.  
It demonstrates step-by-step implementations of fundamental algorithms and rendering techniques.
