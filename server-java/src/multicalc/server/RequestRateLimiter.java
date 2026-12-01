package multicalc.server;

import java.util.concurrent.TimeUnit;

// Token-bucket rate limiter shared by all client connections.
//
// One token is required per admitted CALC request. Tokens refill at
// `requestsPerSecond` per second and the bucket holds up to
// `requestsPerSecond` tokens (burst capacity equals the sustained rate).
//
// All credit math is done in nanoseconds using integers to avoid floating
// point while keeping sub-second refill precision.
final class RequestRateLimiter {
    private static final String RATE_SETTING = "MULTICALC_REQUESTS_PER_SECOND";
    private static final int DEFAULT_RATE = 100;
    private static final long NANOS_PER_SECOND = TimeUnit.SECONDS.toNanos(1);

    private final int requestsPerSecond;
    // Maximum credits the bucket can hold (= burst capacity in nanoseconds).
    private final long capacity;
    private long credits;
    private long lastRefill = System.nanoTime();

    private RequestRateLimiter(int requestsPerSecond) {
        this.requestsPerSecond = requestsPerSecond;
        capacity = NANOS_PER_SECOND * requestsPerSecond;
        credits = capacity; // Start with a full bucket.
    }

    static RequestRateLimiter fromEnvironment() {
        String setting = System.getenv(RATE_SETTING);
        if (setting == null) {
            return new RequestRateLimiter(DEFAULT_RATE);
        }

        int rate;
        try {
            rate = Integer.parseInt(setting);
        } catch (NumberFormatException invalidRate) {
            rate = 0;
        }
        if (rate <= 0) {
            throw new IllegalArgumentException(RATE_SETTING + " must be a positive 32-bit integer.");
        }
        return new RequestRateLimiter(rate);
    }

    // Attempts to consume one token. Returns true if a token was available
    // and consumed, false if the bucket is empty (client is rate limited).
    synchronized boolean tryAcquire() {
        long now = System.nanoTime();
        // Refill tokens for elapsed time, capped at one second so a long
        // pause can't dump more than a full bucket's worth at once.
        long elapsed = Math.min(now - lastRefill, NANOS_PER_SECOND);
        lastRefill = now;
        credits = Math.min(capacity, credits + elapsed * requestsPerSecond);
        if (credits < NANOS_PER_SECOND) {
            return false; // Not enough credits for one request.
        }
        credits -= NANOS_PER_SECOND; // Spend one token.
        return true;
    }
}
