# CMU 15-418/618 — Fall 2026  
## Assignment 4 Parallel Wire Routing using MPI

This repository contains the starter code for **Assignment 4** of **CMU 15-418/618 (Fall 2026)**.

Please review the course policy on **academic integrity**:  
- [Academic Integrity Policy](http://www.cs.cmu.edu/~418/academicintegrity.html)

You are obligated to keep your own solutions private from now until eternity.

---

## Starter Code Structure

- [`code/`](code/) — core code you will modify/extend for this assignment  
- [`examples/`](examples/) — example MPI code  
- [`tutorials/`](tutorials/) — PSC tutorial
- [`CMakeLists.txt`](CMakeLists.txt) — CMake build for `code/` and `examples/`;
  the `handin` target packages the submission
- [`README.md`](README.md) — this file

---

## Build

Requires CMake ≥ 3.20, `g++` with C++20 support, and an MPI implementation
(MPICH or OpenMPI, e.g. `sudo apt install mpich libmpich-dev`).

```bash
cmake -B build
cmake --build build -j
```

This builds `build/code/wireroute` (also copied to `code/wireroute`) and the
example program under `build/examples/`. To create the submission archive:

```bash
cmake --build build --target handin
```

---

## Get Started

- [`code/README.md`](code/README.md) — overview of the codebase + how to build/run  
- [`code/input/README.md`](code/input/README.md) — description of the input file formats
