# VECTOR

\<p align="center">   \<img src="docs/vector-logo-light.svg" alt="VECTOR Logo" width="500"/> \</p>

\<p align="center">   \<strong>A high-performance vector search engine built from scratch in C++.\</strong> \</p>

\<p align="center">   \<em>Built to explore the systems engineering behind modern vector databases.\</em> \</p>

---

## Overview

VECTOR is a C++20 vector search engine designed for storing, managing, and searching high-dimensional embeddings.

The project focuses on implementing the core components of a vector database from first principles, with an emphasis on performance, correctness, and understanding the underlying systems.

The core engine is written in C++, with a Python interface for interacting with collections and importing vector data.

## Current Features

- **Vector Collections** — Create and manage collections of fixed-dimensional vectors.
- **Vector Records** — Store vectors with unique identifiers.
- **Similarity Search** — Perform nearest-neighbour searches using supported distance metrics.
- **Distance Metrics** — Cosine similarity and Euclidean distance.
- **Python API** — Interact with the C++ engine through Python bindings built with pybind11.
- **Data Import** — Import vector data from:
  - CSV
  - JSONL
  - NumPy (`.npy`)
  - Raw float32 (`.f32`)
- **Input Validation** — Validate dimensions, identifiers, and input data during imports.
- **C++20 Core** — A native C++ implementation focused on efficient vector operations.

## Technology Stack

- **Core Language:** C++20
- **Python Bindings:** pybind11
- **Build System:** CMake
- **Build Generator:** Ninja
- **Compiler:** MSVC (Windows build)
- **JSON Parsing:** nlohmann/json
- **Testing:** pytest

## Testing

VECTOR includes tests for its core functionality and data import pipelines.

The current I/O test suite covers:

- CSV and JSONL parsing
- NumPy array imports
- Raw float32 imports
- Identifier preservation and validation
- Dimension mismatches
- Invalid and malformed input
- Edge cases and large input datasets

## Development & Attribution

VECTOR is primarily an independently developed project.

The core C++ implementation, including the collection logic, vector operations, search functionality, and underlying engine architecture, was written by me.

The following components were developed with AI assistance:

- `include/vector/core/vec_io.hpp`
- `src/core/vec_io.cpp`
- `CMakeLists.txt`
- Python build and packaging configuration
- Python test files

AI assistance was used for these supporting components; however, the core C++ engine and its underlying logic remain entirely human-written.

## Project Status

**Release coming soon.**

VECTOR is under active development. The initial release is being prepared, with a focus on validating the Python package, improving documentation, and ensuring a straightforward installation experience.

---

*VECTOR — Built from first principles.*
