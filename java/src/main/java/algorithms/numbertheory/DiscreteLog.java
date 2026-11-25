package algorithms.numbertheory;

import java.util.HashMap;
import java.util.Map;
import java.util.OptionalLong;

public final class DiscreteLog {

    private DiscreteLog() {
    }

    public static OptionalLong solve(long a, long b, long m) {
        if (m < 1) throw new IllegalArgumentException("modulus must be positive");
        a = Math.floorMod(a, m);
        b = Math.floorMod(b, m);
        if (m == 1) return OptionalLong.of(0);
        long k = 1;
        long shift = 0;
        for (long g = Gcd.of(a, m); g > 1; g = Gcd.of(a, m)) {
            if (b == k) return OptionalLong.of(shift);
            if (b % g != 0) return OptionalLong.empty();
            b /= g;
            m /= g;
            shift++;
            k = ModularArithmetic.mulMod(k, a / g, m);
        }
        if (b == k % m) return OptionalLong.of(shift);
        long n = (long) Math.sqrt((double) m) + 1;
        long giant = 1;
        for (long i = 0; i < n; i++) giant = ModularArithmetic.mulMod(giant, a, m);
        Map<Long, Long> baby = new HashMap<>();
        long current = b;
        for (long q = 0; q <= n; q++) {
            baby.put(current, q);
            current = ModularArithmetic.mulMod(current, a, m);
        }
        current = k % m;
        for (long p = 1; p <= n; p++) {
            current = ModularArithmetic.mulMod(current, giant, m);
            Long q = baby.get(current);
            if (q != null) return OptionalLong.of(n * p - q + shift);
        }
        return OptionalLong.empty();
    }
}
