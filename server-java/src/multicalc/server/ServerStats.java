package multicalc.server;

import java.io.PrintStream;
import java.net.InetAddress;
import java.util.Comparator;
import java.util.Map;
import java.util.concurrent.ConcurrentHashMap;
import java.util.concurrent.atomic.AtomicLong;

// Thread-safe calculation counters: global totals plus a per-client-IP
// breakdown. Printed to stdout after the worker pool drains on shutdown.
final class ServerStats {
    private final AtomicLong succeeded = new AtomicLong();
    private final AtomicLong failed = new AtomicLong();
    // Keyed by client IP address; each value is (succeeded, failed).
    private final ConcurrentHashMap<InetAddress, long[]> byClient = new ConcurrentHashMap<>();

    void recordCalculation(InetAddress client, boolean succeeded) {
        if (succeeded) {
            this.succeeded.incrementAndGet();
        } else {
            failed.incrementAndGet();
        }
        byClient.merge(client, new long[] { succeeded ? 1 : 0, succeeded ? 0 : 1 },
                (a, b) -> new long[] { a[0] + b[0], a[1] + b[1] });
    }

    // Call after worker shutdown so the global and per-client counts describe
    // the same completed work.
    void printSummary(PrintStream output) {
        printCounts(output, "Calculations", succeeded.get(), failed.get());
        byClient.entrySet().stream()
                .sorted(Map.Entry.comparingByKey(Comparator.comparing(InetAddress::getHostAddress)))
                .forEachOrdered(entry ->
                        printCounts(output, "Client " + entry.getKey().getHostAddress(),
                                entry.getValue()[0], entry.getValue()[1]));
    }

    private static void printCounts(PrintStream output, String label, long succeeded, long failed) {
        output.println(label + " total=" + (succeeded + failed)
                + " succeeded=" + succeeded + " failed=" + failed);
    }
}
