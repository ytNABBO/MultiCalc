# Changelog

All notable changes to MultiCalc are documented in this file.

## [v1.0.0] - 2026-12-01

### Added
- C++ recursive-descent calculator engine with unit tests
- Java TCP server with thread pool, rate limiting, and graceful shutdown
- Java Swing desktop client over TCP
- C# WPF desktop client (Windows)
- PHP API and browser calculator frontend
- MySQL calculation history dashboard
- Python regression runner, TCP client, and load tester
- GitHub Actions CI for C++, Java, and C#
- Cross-platform release workflow (Linux, Windows, Mac)

### Changed
- Slimmed down README, removed roadmap file
- Simplified code comments for easier reading

### Fixed
- Rate limiter edge cases
- TCP session handling

## [v0.3.0] - 2026-11-20

### Added
- Browser calculator (HTML/JS + PHP)
- MySQL history dashboard
- Input and rate limits at CLI, TCP, and PHP entry points

## [v0.2.0] - 2026-11-10

### Added
- Java TCP server with thread pool and socket timeouts
- Java Swing and C# WPF clients over TCP
- Python TCP load tester
- Concurrency report (1/10/50/100 clients)

## [v0.1.0] - 2026-11-01

### Added
- Initial C++ calculator engine (parser, precedence, parentheses, unary minus)
- C++ unit tests (25 tests)
- Python CLI regression runner (16 cases)
- First Swing client running the engine via ProcessBuilder