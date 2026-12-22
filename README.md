# VECTOR

<p align="center">
  <img src="docs/vector-logo-light.svg" alt="VECTOR Logo" width="500"/>
</p>

<p align="center">
  <strong>A high-performance vector search engine built from scratch in C++.</strong>
</p>

<p align="center">
  <em>Built to explore the systems engineering behind modern vector databases.</em>
</p>

<p align="center">
  <a href="https://github.com/Utkarsh-creates/Vector/releases">
    <img src="https://img.shields.io/badge/Release-v0.1.0-blue" alt="Latest Release"/>
  </a>
  <img src="https://img.shields.io/badge/C%2B%2B-20-blue" alt="C++20"/>
  <img src="https://img.shields.io/badge/Python-3.13-yellow" alt="Python 3.13"/>
  <img src="https://img.shields.io/badge/Platform-Windows%20x64-lightgrey" alt="Windows x64"/>
</p>

---
---

## Overview

VECTOR is a C++20 vector search engine designed for storing, managing, and searching high-dimensional embeddings.

The project focuses on implementing the core components of a vector database from first principles, with an emphasis on performance, correctness, and understanding the underlying systems.

The core engine is written in C++, with a Python interface for interacting with collections and importing vector data.

## Documentation

[**Read the VECTOR Documentation**](https://utkarsh-creates.github.io/Vector/)

The documentation covers installation, getting started, core concepts, Python API, supported data formats, and VECTOR Studio.

> **Documentation status:** The documentation website is currently an early, AI-assisted draft and has not yet undergone a complete manual review. Some sections may be incomplete or require corrections. It will be reviewed, refined, and expanded over time. Feedback and corrections are welcome!

## Current Features

- **Vector Collections** — Create and manage collections of fixed-dimensional vectors.
- **Vector Records** — Store and manage vectors using unique identifiers.
- **Similarity Search** — Perform nearest-neighbour searches.
- **Distance Metrics** — Cosine similarity and Euclidean distance.
- **Python API** — Interact with the C++ engine through Python bindings built with pybind11.
- **Data Import** — Import vector data from CSV, JSONL, NumPy (`.npy`), and raw float32 (`.f32`) files.
- **Input Validation** — Validate dimensions, identifiers, and imported data.
- **C++20 Core** — A native C++ implementation focused on efficient vector operations.

## Technology Stack

- **Core Language:** C++20
- **Python Bindings:** pybind11
- **Build System:** CMake
- **Build Generator:** Ninja
- **Compiler:** MSVC (Windows build)
- **JSON Parsing:** nlohmann/json
- **Testing:** pytest

## Installation

### System Requirements

| Requirement      | Supported Version                    |
| ---------------- | ------------------------------------ |
| Operating System | Windows 10/11, 64-bit                |
| Python           | CPython 3.13, 64-bit                 |
| NumPy            | 1.24 or newer                        |
| Installation     | Dedicated Python virtual environment |

**Important:** Install VECTOR inside a dedicated Python virtual environment. This isolates its dependencies and prevents conflicts with your system Python installation and other projects.

### 1. Create a virtual environment

```cmd
py -3.13 -m venv .venv
```

### 2. Activate it

```cmd
.venv\Scripts\activate
```

### 3. Upgrade pip

```cmd
python -m pip install --upgrade pip
```

### 4. Install VECTOR

Download the Windows wheel from the [GitHub Releases](https://github.com/Utkarsh-creates/Vector/releases) page.

```cmd
pip install vector_engine-0.1.0-cp313-cp313-win_amd64.whl
```

NumPy is declared as a package dependency and will be installed automatically by pip if required.

### 5. Verify installation

```python
import vector

print(vector.Collection)
print("VECTOR installed successfully!")
```

**Compatibility:** The v0.1.0 wheel is built specifically for Windows x64 and CPython 3.13. Other operating systems and Python versions are not supported by this release.

## VECTOR Studio

\<a href="[https://vector-studio-psi.vercel.app/](https://vector-studio-psi.vercel.app/)" target="\_blank" rel="noopener noreferrer">
&#x20; \<strong>Open VECTOR Studio ↗\</strong>
\</a>

VECTOR Studio is a web application built on top of the VECTOR Python library, providing a web-based interface for interacting with the engine.

### Architecture

- **Core Engine:** VECTOR C++ engine
- **Python Integration:** VECTOR Python library
- **Backend:** FastAPI
- **Frontend:** Web application
- **Frontend Hosting:** Vercel
- **Backend Hosting:** Render (free tier)

### Development

VECTOR Studio was **vibe-coded**. AI tools were used extensively during its development, including the frontend and application integration.

## Testing

VECTOR includes tests for its core functionality and data import pipelines.

The initial I/O test suite contains **48 passing tests**, covering:

- CSV and JSONL parsing
- NumPy array imports
- Raw float32 imports
- Identifier preservation and validation
- Dimension mismatches
- Invalid and malformed inputs
- Edge cases and larger datasets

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

**v0.1.0 — Initial Release**

The first public release of VECTOR is available on GitHub. This release introduces the core engine, Python bindings, and four supported data import formats.

VECTOR remains under active development. Future work will focus on documentation, performance improvements, additional indexing capabilities, and broader platform support.

## Feedback & Contributions

Feedback, bug reports, suggestions, and contributions are welcome!

If you encounter an issue or have an idea for improving VECTOR, feel free to open a [GitHub Issue](https://github.com/Utkarsh-creates/Vector/issues) or submit a Pull Request.

---


**Hi, this is Utkarsh. I know a lot of the documentation, README, and release notes are AI-generated, but as a student, it's hard to manage both coding and documentation, so please bear with any poor wording or other issues in the AI-generated parts of the project.**

**Enjoy building with Vector.😊**
