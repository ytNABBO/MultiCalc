package multicalc.server;

import java.io.PrintStream;
import java.net.InetAddress;
import java.util.Comparator;
import java.util.Map;
import java.util.concurrent.ConcurrentHashMap;
import java.util.concurrent.atomic.AtomicLong;

// Thread-safe calculation counters: global totals plus a per-client-IP
// breakdown. Printed to stdout after the worker pool drains on shutdown.
//
// A tiny Counts record holds (succeeded, failed) for one client address.
// AtomicLong protects the global totals; ConcurrentHashMap.merge combines
// per-client counts safely when several connections share one IP address.
final class ServerStats {
    private final AtomicLong succeeded = new AtomicLong();
    private final AtomicLong failed = new AtomicLong();
    // Keyed by client IP address; each value is a Counts record.
    private final ConcurrentHashMap<InetAddress, Counts> byClient = new ConcurrentHashMap<>();

    void recordCalculation(InetAddress client, boolean succeeded) {
        if (succeeded) {
            this.succeeded.incrementAndGet();
        } else {
            failed.incrementAndGet();
        }
        Counts added = succeeded ? new Counts(1, 0) : new Counts(0, 1);
        byClient.merge(client, added, Counts::plus);
    }

    // Call after worker shutdown so the global and per-client counts describe
    // the same completed work.
    void printSummary(PrintStream output) {
        printCounts(output, "Calculations", succeeded.get(), failed.get());
        byClient.entrySet().stream()
                .sorted(Map.Entry.comparingByKey(Comparator.comparing(InetAddress::getHostAddress)))
                .forEachOrdered(entry ->
                        printCounts(output, "Client " + entry.getKey().getHostAddress(),
                                entry.getValue().succeeded(), entry.getValue().failed()));
    }

    private static void printCounts(PrintStream output, String label, long succeeded, long failed) {
        output.println(label + " total=" + (succeeded + failed)
                + " succeeded=" + succeeded + " failed=" + failed);
    }

    // A simple pair of counters: how many calculations succeeded and failed.
    private record Counts(long succeeded, long failed) {
        Counts plus(Counts other) {
            return new Counts(succeeded + other.succeeded, failed + other.failed);
        }
    }
}
