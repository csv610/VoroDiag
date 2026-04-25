# VoroDiag User Guide

Voro++ is a powerful C++ library and command-line utility for calculating 3D Voronoi tessellations. This guide provides an overview of how to use the Voro++ command-line tool and how to integrate the library into your C++ projects.

---

## 1. Installation

Refer to the `README.md` in the project root for detailed build instructions using **CMake** (recommended) or **GNU Make**.

```bash
mkdir build && cd build
cmake ..
make
```

The build process generates:
- `voro++`: The command-line utility.
- `libvoro++.a`: The static library for C++ development.

---

## 2. Command-Line Utility (`voro++`)

The `voro++` utility processes text files containing particle positions and outputs Voronoi cell statistics.

### Basic Syntax
```bash
voro++ [options] <x_min> <x_max> <y_min> <y_max> <z_min> <z_max> <filename>
```
- `<x_min> <x_max> ...`: Defines the bounding box for the tessellation.
- `<filename>`: A text file where each line contains: `ID x y z` (or `ID x y z r` with the `-r` option).

### Common Options
| Option | Description |
|--------|-------------|
| `-h`   | Show help message. |
| `-g`   | Generate Gnuplot output (`.gnu`). |
| `-p`   | Enable periodic boundary conditions in all directions. |
| `-r`   | Assume the input file includes particle radii (Radical Voronoi). |
| `-y`   | Save POV-Ray files for high-quality rendering. |
| `-c`   | Specify a custom output string (see below). |

### Example
```bash
voro++ -g 0 10 0 10 0 10 particles.txt
```
This computes the Voronoi cells for particles in a 10x10x10 box and generates `particles.txt.vol` (volumes) and `particles.txt.gnu` (visualization).

---

## 3. Custom Output Formats

The `-c` option allows you to extract specific statistics using control sequences:

- `%i`: Particle ID
- `%q`: Position (`x y z`)
- `%v`: Cell volume
- `%s`: Number of faces
- `%w`: Number of vertices
- `%F`: Total surface area
- `%P`: List of vertex coordinates (global)

**Example:**
```bash
voro++ -c "%i %q %v %s" 0 10 0 10 0 10 particles.txt
```

---

## 4. C++ Library Usage

To use Voro++ in your own C++ code, include the `voro++.hh` header and link against `libvoro++.a`.

### Simple Example: Single Cell
This example initializes a cubic cell and cuts it with random planes to approximate a sphere.

```cpp
#include "voro++.hh"
using namespace voro;

int main() {
    VoroCell v;

    // Initialize as a cube from -1 to 1 in all dimensions
    v.init(-1, 1, -1, 1, -1, 1);

    // Cut the cell with a plane: normal (x, y, z) and displacement
    v.plane(1.0, 1.0, 1.0, 1.0);

    // Output to Gnuplot format
    PlotUtils::draw_cells_gnuplot(v, 0, 0, 0, "cell.gnu");
}
```

### Container Example
For multiple particles, use the `Container` class.

```cpp
#include "voro++.hh"
using namespace voro;

int main() {
    // Define container: bounds, grid size, and periodicity
    container con(0, 10, 0, 10, 0, 10, 5, 5, 5, false, false, false, 8);

    // Add particles: ID, x, y, z
    con.put(1, 1.5, 2.0, 3.5);
    con.put(2, 4.0, 5.0, 6.0);

    // Calculate and save volumes
    con.draw_cells_gnuplot("tessellation.gnu");
    con.print_custom("%i %v", "results.vol");
}
```

---

## 5. Visualization

Voro++ supports several visualization formats:

### Gnuplot
Files generated with `-g` or `draw_cells_gnuplot()` can be viewed in Gnuplot:
```gnuplot
set term x11
splot "filename.gnu" with lines
```

### POV-Ray
For professional-quality rendering, use the `-y` flag to generate `.pov` files, which can be rendered using the [POV-Ray](http://www.povray.org/) raytracer.

---

## 6. Advanced Features

- **Wall Objects**: Use `Wall` classes (Sphere, Cylinder, Cone, Plane) to define non-rectangular boundaries.
- **Periodic Boundaries**: Handle toroidal topologies for bulk simulations.
- **Radical Voronoi**: Also known as Power Diagrams, these account for polydisperse systems where particles have different radii.
