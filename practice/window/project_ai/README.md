# ElectroLab — DC Resistive Circuit Analyzer

C++17 / Qt Widgets application that analyses series or parallel resistor circuits driven by one DC source.
The circuit logic (validation, Ohm's-law analysis, save/load) lives in a Qt-independent header,
`include/circuit.hpp`, and is covered by automatic acceptance tests.

## Layout

    CMakeLists.txt
    include/circuit.hpp      Core: data model, validation, analysis, save/load (no Qt)
    src/main.cpp             Qt entry point
    src/mainwindow.*         Main window (toolbar, editor, dashboard, result table)
    src/schematicwidget.*    Series/parallel schematic painter
    tests/test.cpp           Acceptance tests (no Qt, no framework)
    docs/algorithm.md        Algorithm and file format

## Requirements

* CMake >= 3.16
* A C++17 compiler (GCC >= 8, Clang >= 7, MSVC 2019+)
* Qt 6 (preferred) or Qt 5.15 with the Widgets module — only for the GUI

Installing Qt:

    # Ubuntu / Debian
    sudo apt install build-essential cmake qt6-base-dev
    # Fedora
    sudo dnf install gcc-c++ cmake qt6-qtbase-devel
    # macOS (Homebrew)
    brew install cmake qt
    # Windows: install Qt from https://www.qt.io and use the "Qt 6.x MSVC/MinGW" kit.

## Build and run

    cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
    cmake --build build -j
    ./build/electrolab            # Windows: build\Release\electrolab.exe

If CMake cannot find Qt, point it to the installation:
`-DCMAKE_PREFIX_PATH=/path/to/Qt/6.x/gcc_64` (macOS Homebrew: `$(brew --prefix qt)`).

## Tests only (no Qt needed)

    cmake -S . -B build -DELECTROLAB_BUILD_GUI=OFF
    cmake --build build -j
    ctest --test-dir build --output-on-failure
    # or run directly: ./build/electrolab_tests

Without CMake:

    g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude tests/test.cpp -o electrolab_tests && ./electrolab_tests

Treat warnings as errors with `-DELECTROLAB_WERROR=ON`.

## Using the application

| Action | What it does |
|---|---|
| **New** (Ctrl+N) | Starts an empty circuit (12 V, series). |
| **Analyze** (F5) | Shows R_eq, I_total, P_total, the per-resistor table, and the conservation-law checks. |
| **Save** (Ctrl+S) | Writes the circuit to a text file (default name `circuit.txt`). |
| **Load** (Ctrl+O) | Reads a circuit file. On any error the current circuit is kept and the error is shown. |
| **Exit** (Ctrl+Q) | Closes the program. |

1. Enter the source voltage (0 … 1e6 V) and choose Series or Parallel.
2. Enter a unique name (no spaces) and a value (0.001 … 1e12 Ω), then press **Add**.
   Select a table row to **Update** or **Remove** it.
3. Press **Analyze**.

Invalid input (out-of-range values, duplicate or spaced names, corrupt files) is rejected with an
explicit message and never alters the existing circuit.

## Reference example

12 V with 100 Ω and 200 Ω:

| | R_eq | I_total | P_total |
|---|---|---|---|
| Series | 300 Ω | 0.04 A | 0.48 W |
| Parallel | 66.667 Ω | 0.18 A | 2.16 W |

