"""Measure the calculator server under concurrent TCP requests.

Spawns several clients that each send a fixed number of expressions over one
connection, then reports throughput and latency statistics.

Think of it as a stress test: many pretend-users hammer the server at once
so we can measure how fast it responds and whether it breaks under load.
"""

import argparse
import math
import random
import socket
import statistics
import sys
import threading
import time
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
from dataclasses import dataclass, field

from tcp_client import (
    DEFAULT_HOST,
    DEFAULT_PORT,
    SOCKET_TIMEOUT_SECONDS,
    CalculationError,
    ProtocolError,
    calculate,
)


@dataclass
class ClientReport:
    """Per-client results: attempt count, latencies, and error/issue messages."""
    attempted: int = 0
    latencies_ms: list[float] = field(default_factory=list)
    issues: Counter[str] = field(default_factory=Counter)
    disconnected: bool = False


def random_calculation(generator):
    """Generate one deterministic (expression, expected_result) pair."""
    left, middle, right = (generator.randint(1, 100) for _ in range(3))
    return generator.choice((
        (f"{left}+{middle}*{right}", left + middle * right),
        (f"({left}+{middle})*{right}", (left + middle) * right),
        (f"{left}-{middle}-{right}", left - middle - right),
        (f"-({left}+{middle})/{right}", -(left + middle) / right),
        (f"{left}/{middle}/{right}", left / middle / right),
    ))


def run_client(options, client_number, start, cancelled):
    """Run one client session: connect, then send requests_per_client calculations.

    Each client waits on the `start` event so all clients begin at the same
    moment. If `cancelled` is set, the client stops early.
    """
    report = ClientReport()
    generator = random.Random(options.seed + client_number)
    start.wait()  # Wait for the starting gun.
    if cancelled.is_set():
        return report

    try:
        with socket.create_connection((options.host, options.port), SOCKET_TIMEOUT_SECONDS) as connection:
            with connection.makefile("rb") as responses:
                for _ in range(options.requests_per_client):
                    if cancelled.is_set():
                        break
                    expression, expected = random_calculation(generator)
                    report.attempted += 1
                    sent_at = time.perf_counter()
                    try:
                        actual = calculate(connection, responses, expression)
                    except CalculationError as error:
                        report.issues[f"Server error: {error}"] += 1
                        continue
                    latency_ms = (time.perf_counter() - sent_at) * 1000
                    if math.isclose(actual, expected, rel_tol=1e-12):
                        report.latencies_ms.append(latency_ms)
                    else:
                        report.issues[f"{expression} expected {expected}, got {actual}"] += 1
    except (OSError, ProtocolError) as error:
        report.disconnected = True
        report.issues[f"Connection or protocol error: {error}"] += 1
    return report


def run_load(options):
    """Run all clients concurrently and return (reports, elapsed_seconds).

    ThreadPoolExecutor runs each client in its own thread, so they all send
    requests at the same time.
    """
    # start lets us release all clients at once; cancelled lets us stop them early on error.
    start = threading.Event()
    cancelled = threading.Event()
    with ThreadPoolExecutor(max_workers=options.clients) as executor:
        try:
            futures = [
                executor.submit(run_client, options, number, start, cancelled)
                for number in range(options.clients)
            ]
            started_at = time.perf_counter()
            start.set()  # Release all clients at once.
            reports = [future.result() for future in futures]  # Wait for all to finish.
        except BaseException:
            cancelled.set()  # Tell all clients to stop.
            start.set()  # Unblock any waiting clients.
            raise
    return reports, time.perf_counter() - started_at


def print_summary(options, reports, elapsed):
    """Print the aggregate load-test report and return an exit status."""
    latencies = sorted(latency for report in reports for latency in report.latencies_ms)
    succeeded = len(latencies)
    attempted = sum(report.attempted for report in reports)
    failed = attempted - succeeded
    skipped = options.clients * options.requests_per_client - attempted
    disconnected = sum(report.disconnected for report in reports)

    print(f"Load test with {options.clients} clients, {options.requests_per_client} requests each, seed {options.seed}")
    print(f"Requests attempted={attempted} succeeded={succeeded} failed={failed} skipped={skipped}")
    print(f"Client sessions interrupted={disconnected}")
    print(f"Elapsed {elapsed:.3f} s, successful requests/s {succeeded / elapsed:.1f}")
    if latencies:
        p95 = latencies[math.ceil(0.95 * succeeded) - 1]
        print(f"Successful request latency (ms) min={latencies[0]:.2f} mean={statistics.fmean(latencies):.2f} "
              f"p95={p95:.2f} max={latencies[-1]:.2f}")

    issues = Counter()
    for report in reports:
        issues.update(report.issues)
    for message, count in issues.most_common(5):
        print(f"{count} × {message!r}", file=sys.stderr)

    return int(failed > 0 or skipped > 0 or disconnected > 0)


def positive_int(value):
    """argparse type checker: a positive integer."""
    number = int(value)
    if number < 1:
        raise argparse.ArgumentTypeError("must be a positive integer")
    return number


def main():
    parser = argparse.ArgumentParser(description="Measure the calculator server under concurrent TCP requests.")
    parser.add_argument("--host", default=DEFAULT_HOST, help="server hostname or IP address (default: %(default)s)")
    parser.add_argument("--port", type=positive_int, default=DEFAULT_PORT, help="server port (default: %(default)s)")
    parser.add_argument("--clients", type=positive_int, default=10, help="concurrent clients (default: %(default)s)")
    parser.add_argument("--requests-per-client", type=positive_int, default=10,
                        help="calculations per client (default: %(default)s)")
    parser.add_argument("--seed", type=int, default=0, help="seed for the expression generator (default: %(default)s)")
    options = parser.parse_args()
    if options.port > 65535:
        parser.error("--port must be between 1 and 65535")
    if not options.host.strip():
        parser.error("--host must be a hostname or IP address")

    try:
        reports, elapsed = run_load(options)
    except KeyboardInterrupt:
        print("Load test interrupted.", file=sys.stderr)
        return 130
    except RuntimeError as error:
        print(f"Could not run the load test: {error}", file=sys.stderr)
        return 2
    return print_summary(options, reports, elapsed)


if __name__ == "__main__":
    sys.exit(main())
