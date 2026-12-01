# Contributing to MultiCalc

MultiCalc is a personal school project — a calculator that runs in the terminal, as a desktop app, and in the browser, all using the same C++ calculation engine.

## How to contribute

1. Fork the repo and create a branch:
   ```sh
   git checkout -b feature/your-feature
   ```

2. Make your changes.

3. Test them:
   - C++: `g++ -std=c++17 core-cpp/main.cpp core-cpp/parser.cpp core-cpp/calculator.cpp -o calc && ./calc "2 + 3 * (4 - 1)"`
   - Unit tests: `./calc-tests`
   - Python regressions: `python3 tools-python/regression.py ./calc tools-python/cases.txt`

4. Commit and push:
   ```sh
   git commit -m "Short description of your change"
   git push origin feature/your-feature
   ```

5. Open a pull request.

## Code style

- C++: compile cleanly with `-Wall -Wextra -Wpedantic -Werror`
- Java: `--release 17`, no warnings
- Python: PEP 8, files must pass `py_compile`
- Comments: plain English, easy to read for someone learning