# CMU 15-418/618 — Fall 2026  
## Assignment 3 Parallel Wire Routing using OpenMP

This repository contains the starter code for **Assignment 3** of **CMU 15-418/618 (Fall 2026)**.

Please review the course policy on **academic integrity**:  
- [Academic Integrity Policy](http://www.cs.cmu.edu/~418/academicintegrity.html)

You are obligated to keep your own solutions private from now until eternity.

---

## Starter Code Structure

- [`code/`](code/) — core code you will modify/extend for this assignment  
- [`examples/`](examples/) — example OpenMP code  
- [`tutorials/`](tutorials/) — OpenMP and PSC tutorials  
- [`CMakeLists.txt`](CMakeLists.txt) — CMake build for `code/` and `examples/`;
  the `handin` target packages the submission
- [`README.md`](README.md) — this file

---

## Build

Requires CMake ≥ 3.20 and `g++` with C++17 and OpenMP support.

```bash
cmake -B build
cmake --build build -j
```

This builds `build/code/wireroute` (also copied to `code/wireroute`) and the
example programs under `build/examples/`. To create the submission archive:

```bash
cmake --build build --target handin
```

---

## Get Started

- [`code/README.md`](code/README.md) — overview of the codebase + how to build/run  
- [`code/input/README.md`](code/input/README.md) — description of the input file formats
