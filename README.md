# MultiCalc

[![Download v1.0.0](https://img.shields.io/badge/Download-v1.0.0-green?style=for-the-badge)](https://github.com/ytNABBO/MultiCalc/releases/latest)
[![CI](https://img.shields.io/github/actions/workflow/status/ytNABBO/MultiCalc/ci.yml?branch=main&label=CI)](https://github.com/ytNABBO/MultiCalc/actions/workflows/ci.yml)
[![Release](https://img.shields.io/github/actions/workflow/status/ytNABBO/MultiCalc/release.yml?branch=main&label=Release)](https://github.com/ytNABBO/MultiCalc/actions/workflows/release.yml)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)

A calculator you can use from a terminal, desktop app, or browser — all sharing the same calculation engine. An expression like `2 + 3 * (4 - 1)` always gives `11`, wherever you enter it.

Built as a learning project to explore how a parser, network service, database, and multiple user interfaces work together in one application.

---

## Download

Get the latest release from [GitHub Releases](https://github.com/ytNABBO/MultiCalc/releases):

1. Go to the [Releases page](https://github.com/ytNABBO/MultiCalc/releases).
2. Pick the latest release (`v1.0.0` is the current stable version).
3. Download the file for your platform:
   - **Linux** — `multicalc` (C++ calculator) or `.deb` (Java Swing desktop app)
   - **Mac** — `multicalc` (C++ calculator) or `.dmg` (Java Swing desktop app)
   - **Windows** — `multicalc.exe` (C++ calculator), `.exe` installer (Java Swing), or WPF `.exe` (desktop app)
4. Extract it and run it. No installation required for the C++ calculator.

> **Note:** The C# WPF desktop client is Windows-only. The Java Swing desktop client and C++ calculator work on Linux, Mac, and Windows.

If you want to build from source yourself, see **Quick start** below.

---

## Table of Contents

- [What it does](#what-it-does)
- [Quick start](#quick-start)
- [Project structure](#project-structure)
- [Documentation](#documentation)
- [CI / Releases](#ci--releases)
- [Contributing](#contributing)
- [License](#license)
- [Code of Conduct](#code-of-conduct)
- [Security](#security)

---

## What it does

MultiCalc runs the same C++ calculator engine across multiple interfaces:

| Component | Description |
|-----------|-------------|
| **C++ engine** | Recursive-descent parser with operator precedence, parentheses, unary minus, decimals, scientific notation, and clear errors for invalid input and division by zero |
| **Java TCP server** | Thread pool, socket timeouts, graceful shutdown, request rate limiting, optional MySQL history |
| **Desktop clients** | Java Swing and C# WPF over TCP |
| **Browser** | HTML/JS calculator sending JSON to a PHP API that forwards to the Java server |
| **Python** | Regression runner, TCP client, and load tester |

---

## Quick start

Build and run the C++ calculator from the repository root:

```sh
g++ -std=c++17 core-cpp/main.cpp core-cpp/parser.cpp core-cpp/calculator.cpp -o calc
./calc "2 + 3 * (4 - 1)"
# => 11
```

Run the C++ unit tests:

```sh
g++ -std=c++17 -Icore-cpp core-cpp/tests/calculator_tests.cpp \
    core-cpp/parser.cpp core-cpp/calculator.cpp -o calc-tests
./calc-tests
# => All 25 tests passed
```

Run the Python regression cases:

```sh
python3 tools-python/regression.py ./calc tools-python/cases.txt
# => 16/16 cases passed
```

---

## Project structure

```
MultiCalc/
├── core-cpp/             # C++ calculator engine + unit tests
├── engine-java/          # Java calculation engine
├── server-java/          # Java TCP server
├── client-java/          # Java Swing desktop client
├── client-csharp/        # C# WPF desktop client (Windows)
├── web-php-mysql/        # PHP API, browser frontend, MySQL dashboard
├── tools-python/         # Python regression runner, TCP client, load tester
├── database/             # MySQL schema and sample data
├── docs/                 # Architecture, protocol, threat model, release notes
├── .github/              # CI/release workflows, issue/PR templates
├── LICENSE               # MIT License
├── README.md             # This file
└── CONTRIBUTING.md       # Contribution guide
```

---

## Documentation

- [Architecture](docs/architecture.md) — how the components fit together
- [TCP protocol](docs/protocol.md) — client-server line protocol
- [Threat model](docs/threat-model.md) — input and rate limits, trust boundaries
- [Release notes](docs/release-notes.md) — v0.1.0 through v1.0.0
- [Exam report](docs/exam-report.md) — final exam report and live demo
- [Changelog](CHANGELOG.md) — version history

---

## CI / Releases

GitHub Actions builds the C++, Java, and C# components and runs the C++ tests and Python regressions on every push and pull request.

Releases are built automatically for Linux, Windows, and Mac when you push a tag (e.g. `v1.0.0`). See [`.github/workflows/release.yml`](.github/workflows/release.yml).

---

## Contributing

See [CONTRIBUTING.md](CONTRIBUTING.md) for how to get started.

## Code of Conduct

See [CODE_OF_CONDUCT.md](CODE_OF_CONDUCT.md).

## Security

See [SECURITY.md](SECURITY.md) for our security policy and how to report vulnerabilities.

## License

This project is licensed under the [MIT License](LICENSE).