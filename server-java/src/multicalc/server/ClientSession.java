package multicalc.server;

import java.io.BufferedInputStream;
import java.io.IOException;
import java.io.OutputStream;
import java.net.Socket;
import java.util.function.BooleanSupplier;
import multicalc.engine.CalculatorEngine;

// Handles one TCP client connection: reads CALC requests, runs them through
// the engine (subject to the shared rate limit), and writes OK/ERR replies.
// Each session lives on a worker thread from the server's thread pool.
final class ClientSession implements Runnable {
    private static final int READ_TIMEOUT_MILLIS = 5000;

    private final Socket socket;
    private final CalculatorEngine engine;
    private final RequestRateLimiter rateLimiter;
    private final ServerStats stats;
    private final CalculationHistory history;
    private final BooleanSupplier stopping;

    ClientSession(Socket socket, CalculatorEngine engine, RequestRateLimiter rateLimiter, ServerStats stats,
                  CalculationHistory history, BooleanSupplier stopping) {
        this.socket = socket;
        this.engine = engine;
        this.rateLimiter = rateLimiter;
        this.stats = stats;
        this.history = history;
        this.stopping = stopping;
    }

    @Override
    public void run() {
        try (socket) {
            socket.setSoTimeout(READ_TIMEOUT_MILLIS);
            var input = new BufferedInputStream(socket.getInputStream());
            var output = socket.getOutputStream();

            while (!stopping.getAsBoolean()) {
                var request = Protocol.readRequest(input);
                if (request == null || stopping.getAsBoolean()) {
                    // End of stream or server shutdown: end this session.
                    return;
                }
                if (request.error() != null) {
                    // Malformed request: report it and keep the connection open
                    // so the client can send another request.
                    Protocol.writeError(output, request.error());
                } else if (rateLimiter.tryAcquire()) {
                    calculate(output, request.expression());
                } else {
                    Protocol.writeError(output, "Rate limit exceeded");
                }
            }
        } catch (IOException disconnected) {
            // Socket errors and read timeouts end this session only.
        } catch (InterruptedException interrupted) {
            Thread.currentThread().interrupt();
        }
    }

    // Evaluates one expression, records the outcome (stats + history), and
    // writes the OK result or ERR message back to the client.
    private void calculate(OutputStream output, String expression) throws IOException, InterruptedException {
        String result;
        try {
            result = engine.calculate(expression);
        } catch (IOException failure) {
            recordOutcome(expression, null);
            Protocol.writeError(output, failure.getMessage());
            return;
        }
        recordOutcome(expression, result);
        Protocol.writeResult(output, result);
    }

    private void recordOutcome(String expression, String result) {
        var client = socket.getInetAddress();
        stats.recordCalculation(client, result != null);
        history.record(client, expression, result);
    }
}
