# Voro++: A 3D Cell-Based Voronoi Library

[![License](https://img.shields.io/badge/license-LBNL-blue.svg)](LICENSE)
[![Build Status](https://img.shields.io/badge/build-passing-brightgreen.svg)]()

> **Note**: This codebase is **heavily derived from the original Voro++** by Chris H. Rycroft (UC Berkeley / LBNL). It has been **significantly modified** with modern software engineering practices, comprehensive unit tests, and improved documentation from a user's perspective.

### What's Changed

This version builds upon the original Voro++ with the following improvements:

- **Modern C++17**: Updated from C++11 to C++17 standard
- **CMake Build System**: Full CMake support with test integration
- **Unit Tests**: Comprehensive test suite (4 test files, 100% passing)
- **Improved Documentation**: Algorithm details, usage examples, user guide
- **Code Quality**: Linted, cleaned build artifacts, organized structure

**Original Voro++** is an open-source software library for carrying out three-dimensional computations of the Voronoi tessellation. Developed by **Chris H. Rycroft** (UC Berkeley / Lawrence Berkeley Laboratory), it features a unique cell-based approach, computing the Voronoi cell for each particle individually rather than as a global network.

---

## 🚀 Key Features

- **Cell-Based Calculations**: Ideal for applications relying on individual cell statistics (volume, centroid, face count).
- **High Performance**: Optimized for large-scale particle systems.
- **Robustness**: Handles degenerate cases and complex boundary conditions.
- **Extensible**: Includes support for periodic boundaries, wall objects (planes, cylinders, spheres), and radical Voronoi tessellations.
- **Rich Documentation**: Comprehensive Doxygen-generated manuals and numerous examples.

---

## 🛠️ Installation & Build

Voro++ can be built using either **CMake** (recommended) or the traditional **GNU Make**.

### 1. Using CMake (Modern Approach)
```bash
# Create a build directory
mkdir build && cd build

# Configure and build
cmake ..
make -j$(nproc)

# (Optional) Run tests
ctest --output-on-failure

# (Optional) Install to system
sudo make install
```

### 2. Using GNU Make
```bash
# Review config.mk for system-specific settings
make
sudo make install
```

---

## 📂 Project Structure

- `src/`: Core library source and header files.
- `apps/`: Command-line utility source (`voro++`).
- `tests/`: Unit tests for verifying library functionality.
- `examples/`: Extensive collection of documented examples.
- `html/`: Doxygen-generated reference manual.
- `man/`: System man pages.
- `scripts/`: Helper scripts for visualization and analysis.

---

## 🔬 Algorithm

Voro++ uses a **cell-based Voronoi computation** algorithm that constructs each Voronoi cell individually rather than computing the global Voronoi tessellation.

### Core Algorithm: Plane Cutting

The fundamental operation is **cutting a cell by a plane**:

1. **Initialize**: Start with a bounding box (cube)
2. **For each neighboring particle** at position (x,y,z) with radius rsq:
   - Compute plane with normal pointing toward the particle
   - If plane cuts the cell, update the cell geometry
3. **Track vertices and edges** dynamically as cell changes

### Key Data Structures

- **Vertices**: Stored as 3D coordinates (dynamic arrays)
- **Edges**: Connect vertices, track cell topology
- **Memory management**: Dynamic array resizing for large cells

### Computational Complexity

- **Average**: O(n) per cell where n = number of neighbors
- **Worst case**: O(n log n) due to edge tracking
- **Space**: O(m) where m = number of cell vertices

### Features

- **Block decomposition**: Spatial partitioning for neighbor searching
- **Wall integration**: Plane/cylinder/sphere boundary walls
- **Periodic boundaries**: Handle wrapping across boundaries
- **Radical tessellation**: Weight particles by radius

### Comparison: Voro++ vs Delaunay Triangulation

| Aspect | Voro++ (Cell-based) | Delaunay Triangulation |
|--------|----------------|------------------|
| **Approach** | Construct each cell individually | Build global triangulation |
| **Duality** | Voronoi = dual of Delaunay | Delaunay = dual of Voronoi |
| **Memory** | O(particles) | O(triangulation) |
| **Updates** | Local changes affect one cell | Global restructuring needed |
| **Parallel** | Embarrassingly parallel | Requires synchronization |
| **Neighbors** | Direct computation | Require graph traversal |

**Key Insight**: Voronoi tessellation and Delaunay triangulation are mathematical duals. Voro++ computes the Voronoi cells directly rather than constructing the Delaunay triangulation first, making it more efficient for:
- Large particle systems with few queries
- Applications needing cell statistics (volume, centroid)
- Parallel computation of independent cells

The Delaunay triangulation would be preferred for:
- Full neighbor graph required
- Global topology queries
- Small systems with many operations

---

## 💻 Command-Line Usage

The `voro++` utility can analyze text files of particle configurations directly.

**Basic Syntax:**
```bash
voro++ [options] <x_min> <x_max> <y_min> <y_max> <z_min> <z_max> <filename>
```

**Common Options:**
- `-g`: Generate Gnuplot output (`.gnu`).
- `-y`: Save POV-Ray files (`_p.pov` and `_v.pov`) for high-quality rendering.
- `-p`: Enable periodic boundary conditions.
- `-h`: Show full help and custom output options.

---

## 📚 Documentation & Research

- **Official Website**: [http://math.lbl.gov/voro++/](http://math.lbl.gov/voro++/)
- **Reference Manual**: [Online Doxygen Manual](http://math.lbl.gov/voro++/doc/refman/)

### Citing Voro++
If you use this software in academic research, please cite:
> Chris H. Rycroft, *"Voro++: A three-dimensional Voronoi cell library in C++"*, **Chaos 19**, 041111 (2009).

---

## 📜 License & Copyright

Voro++ is released as free software through the **Lawrence Berkeley National Laboratory**.  
Copyright (c) 2008, The Regents of the University of California. See the [LICENSE](LICENSE) file for full details.

---

## 🤝 Acknowledgments
Supported by the Director, Office of Science, Computational and Technology Research, **U.S. Department of Energy** under Contract No. DE-AC02-05CH11231.
