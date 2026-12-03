# Constrained Delaunay Triangulation (CDT) in C

[![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.24789018.svg)](https://doi.org/10.5281/zenodo.24789018)

A lightweight, self-contained C implementation for computing 2D Constrained Delaunay Triangulations (edge-constrained), originally developed at the Universitat Politècnica de Catalunya (UPC).

## Overview

This repository preserves the original C implementation of the incremental constrained Delaunay triangulation algorithm described in Vigo-Anglada (1997). It has zero external dependencies beyond the standard C math library (`-lm`), making it straightforward to inspect, benchmark, or embed into larger computational geometry, finite element meshing, or GIS projects.

* **Language:** Standard C (C99 / C11 / C17 compatible)
* **Dependencies:** None (`-lm` only)
* **Status:** Historical release (`v1.0.0`) updated for modern 64-bit C compilers with zero warnings.

## Compilation

Build the example executable (`bin/cdt`) using the included `Makefile`:

```bash
make
```

To compile only the static library (`bin/libcdt.a`):

```bash
make library
```

## Example Usage

Running the compiled binary executes a sample triangulation (two concentric discretized circles with constrained boundary edges plus random interior vertices) and writes the resulting mesh in Open Inventor 1.0 ASCII format to `out.iv`:

```bash
./bin/cdt
```

### API Quick Reference

* **High-level face triangulation** (supports exterior boundary polygon, holes, and optional interior Steiner points):
  * `cdtDelaunayFace(cdtFace face, RutCC Circumcercle, void *userData)`
  * `cdtDelaunayFaceInteriorVertices(cdtFace face, Llista2D interiorPts, RutCC Circumcercle, void *userData)`
* **Low-level incremental construction** (requires normalized vertex coordinates in $[0, 1]^2$):
  * `cdtSuperTrianIni()`
  * `cdtAddPointDelaunayTriangulation(...)`
  * `cdtAddEdgeDelaunayTriangulation(...)`
  * `cdtDeleteExteriorTriangles(...)`

## Citation

If you use this software in your research, please cite the original journal article:

> Marc Vigo-Anglada. *"An improved incremental algorithm for constructing restricted Delaunay triangulations"*. **Computers & Graphics**, 21(2):215–223, March/April 1997. DOI: [10.1016/S0097-8493(96)00085-4](https://doi.org/10.1016/S0097-8493(96)00085-4)

See `CITATION.cff` for machine-readable citation metadata (also available via GitHub's *"Cite this repository"* button).

## License

This project is licensed under the MIT License — see the [LICENSE](LICENSE) file for details.
