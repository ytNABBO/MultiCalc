# Contributing to MultiCalc

Thanks for wanting to contribute! MultiCalc is a learning project that brings together a C++ calculator engine, a Java TCP server, desktop clients, a browser frontend, and Python test tools.

## How to contribute

1. **Fork the repo** and create a new branch from `main`:
   ```sh
   git checkout -b feature/your-feature-name
   ```

2. **Make your changes** — keep them small and focused.

3. **Test your changes**:
   - C++: `g++ -std=c++17 core-cpp/main.cpp core-cpp/parser.cpp core-cpp/calculator.cpp -o calc && ./calc "2 + 3 * (4 - 1)"`
   - Run the unit tests: `./calc-tests`
   - Python regressions: `python3 tools-python/regression.py ./calc tools-python/cases.txt`

4. **Commit with a clear message**:
   ```sh
   git commit -m "Add feature: short description"
   ```

5. **Push and open a pull request**:
   ```sh
   git push origin feature/your-feature-name
   ```

## Code style

- C++: follow the existing style, compile with `-Wall -Wextra -Wpedantic -Werror`
- Java: `--release 17`, no warnings
- Python: PEP 8, files must pass `py_compile`
- Comments: plain English, easy to read for someone learning

## Questions?

Open an issue or start a discussion — we're happy to help.