# MultiCalc

[![Download MultiCalc v1.0.0](https://img.shields.io/badge/Download-v1.0.0-green?style=for-the-badge)](https://github.com/ytNABBO/MultiCalc/releases/latest)

I want to build a calculator that I can use from a desktop app, a terminal, or a browser. All three should use the same calculation engine, so an expression like `2 + 3 * (4 - 1)` gives me `11` wherever I enter it.

I'm using this project to bring together the languages and tools I study at school. I want to see how a parser, a network service, a database, and different user interfaces can work together in one application.

## Download

The easiest way to get MultiCalc is from the [GitHub Releases page](https://github.com/ytNABBO/MultiCalc/releases).

1. Go to the [Releases page](https://github.com/ytNABBO/MultiCalc/releases).
2. Pick the latest release (`v1.0.0` is the current stable version).
3. Download the file for your platform:
   - **Linux** — `MultiCalc` (C++ calculator) or `.deb` (Java Swing desktop app)
   - **Mac** — `MultiCalc` (C++ calculator) or `.dmg` (Java Swing desktop app)
   - **Windows** — `multicalc.exe` (C++ calculator), `.exe` installer (Java Swing), or WPF `.exe` (desktop app)
4. Extract it and run it. No installation required for the C++ calculator.

If you want to build from source yourself, see the **Quick start** section below.

> **Note:** The C# WPF desktop client is Windows-only. The Java Swing desktop client and C++ calculator work on Linux, Mac, and Windows.

## What it does

MultiCalc runs the same C++ calculator from the terminal, Java Swing, C# WPF, and the browser. A Java TCP server serves the clients and can save results to MySQL for the PHP history dashboard.

- **C++ engine** — recursive-descent parser with operator precedence, parentheses, unary minus, decimals, and scientific notation, plus clear errors for invalid input and division by zero.
- **Java TCP server** — thread pool, socket timeouts, graceful shutdown, request rate limiting, and optional MySQL history.
- **Desktop clients** — Java Swing and C# WPF over TCP.
- **Browser** — HTML/JS calculator sending JSON to a PHP API that forwards to the Java server.
- **Python** — regression runner, TCP client, and load tester.

## Quick start

Build and run the C++ calculator from the repository root:

```sh
g++ -std=c++17 core-cpp/main.cpp core-cpp/parser.cpp core-cpp/calculator.cpp -o calc
./calc "2 + 3 * (4 - 1)"
```

Run the C++ unit tests:

```sh
g++ -std=c++17 -Icore-cpp core-cpp/tests/calculator_tests.cpp \
    core-cpp/parser.cpp core-cpp/calculator.cpp -o calc-tests
./calc-tests
```

Run the Python regression cases:

```sh
python3 tools-python/regression.py ./calc tools-python/cases.txt
```

## Documentation

- [Architecture](docs/architecture.md) — how the components fit together
- [TCP protocol](docs/protocol.md) — client-server line protocol
- [Threat model](docs/threat-model.md) — input and rate limits, trust boundaries
- [Release notes](docs/release-notes.md) — v0.1.0 through v1.0.0
- [Exam report](docs/exam-report.md) — final exam report and live demo

## CI

GitHub Actions builds the C++, Java, and C# components and runs the C++ tests and Python regressions on every push and pull request. [CI workflow](.github/workflows/ci.yml)