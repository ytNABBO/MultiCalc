# MultiCalc release notes

## v1.0.0

MultiCalc runs the same C++ calculator from the terminal, Java Swing, C# WPF, and the browser. The Java server can write to MySQL for the PHP history dashboard. [Tag](https://github.com/ytNABBO/MultiCalc/tree/v1.0.0) · [Local setup](https://github.com/ytNABBO/MultiCalc/blob/v1.0.0/README.md#local-setup)

### Changes since v0.3.0

- GitHub Actions builds the C++, Java, and WPF components and runs the C++ tests and Python CLI regressions.
- The standalone CLI caps expressions at 4,091 bytes. The Java server shares a configurable calculation budget across clients. PHP reports rate limiting with HTTP `429` and `Retry-After: 1`.
- The architecture, TCP protocol, setup guide, and threat model document how the components fit together and how to run them locally.

A clean archive passed 25 C++ tests, 16 Python regression cases, and a 2,000-request load test. Both jobs passed on the tag, including the Windows WPF build. [Tag CI](https://github.com/ytNABBO/MultiCalc/actions/runs/45966660926) · [Full changes](https://github.com/ytNABBO/MultiCalc/compare/v0.3.0...v1.0.0)

## v0.3.0

MultiCalc adds a browser calculator and can save shared calculation history in MySQL. [Tag](https://github.com/ytNABBO/MultiCalc/tree/v0.3.0) · [Browser setup](https://github.com/ytNABBO/MultiCalc/blob/v0.3.0/README.md#run-the-browser-calculator)

- The browser calculator sends expressions to the PHP JSON API, which forwards them to the Java TCP server. It keeps recent successful calculations in the browser.
- The Java server can save successful and failed calculations through JDBC. It keeps answering requests during a database outage.
- The PHP dashboard displays shared history, daily activity, common expressions, and the error rate.

A clean archive passed 25 C++ tests and 16 Python regression cases, plus live browser, API, and database checks. [Verification](https://github.com/ytNABBO/MultiCalc/issues/19) · [Changes since v0.2.0](https://github.com/ytNABBO/MultiCalc/compare/v0.2.0...v0.3.0)

## v0.2.0

MultiCalc adds networking and concurrency: a Java TCP server serves the Swing and WPF desktop clients and the Python load tester. [Tag](https://github.com/ytNABBO/MultiCalc/tree/v0.2.0) · [TCP protocol](https://github.com/ytNABBO/MultiCalc/blob/v0.2.0/docs/protocol.md)

- The Java TCP server runs the C++ calculator over a line-based TCP protocol with a thread pool, socket timeouts, and graceful shutdown.
- Java Swing and C# WPF clients connect to the server over TCP instead of running the engine locally.
- A Python TCP load tester checks results and measures throughput and latency across clients.
- The concurrency report documents benchmark results for 1, 10, 50, and 100 clients.

All 25 C++ tests and 16 Python regression cases passed on a clean archive. [Changes since v0.1.0](https://github.com/ytNABBO/MultiCalc/compare/v0.1.0...v0.2.0)

## v0.1.0

MultiCalc starts with a C++ command-line calculator, a Python regression runner, and a Swing interface that runs the engine locally. [Tag](https://github.com/ytNABBO/MultiCalc/tree/v0.1.0)

- The C++ recursive-descent parser handles operator precedence, parentheses, unary minus, decimals, and scientific notation, with clear errors for invalid expressions and division by zero.
- C++ unit tests cover parsing and arithmetic.
- A Python CLI regression runner exercises the compiled calculator against a case file.
- The first Swing client runs the C++ executable directly through `ProcessBuilder`.

All 25 C++ tests and 16 Python regression cases passed on a clean archive.
