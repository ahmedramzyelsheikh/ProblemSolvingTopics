package algorithms.dp;

import static org.junit.jupiter.api.Assertions.assertEquals;

import java.util.Arrays;
import java.util.Random;
import org.junit.jupiter.api.Test;

class SlopeTrickTest {

    private static final int LOW = -300;
    private static final int HIGH = 300;

    private static long at(long[] table, long x) {
        if (x < LOW) return table[0] + (table[0] - table[1]) * (LOW - x);
        if (x > HIGH) return table[table.length - 1] + (table[table.length - 1] - table[table.length - 2]) * (x - HIGH);
        return table[(int) (x - LOW)];
    }

    @Test
    void functionsMatchAnExplicitTable() {
        Random random = new Random(1107);
        for (int iteration = 0; iteration < 150; iteration++) {
            SlopeTrick f = new SlopeTrick();
            long[] table = new long[HIGH - LOW + 1];
            for (int step = 0; step < 40; step++) {
                long a = random.nextInt(21) - 10;
                long[] next = table.clone();
                switch (random.nextInt(7)) {
                    case 0 -> {
                        f.addXMinusA(a);
                        for (int x = LOW; x <= HIGH; x++) next[x - LOW] += Math.max(0, x - a);
                    }
                    case 1 -> {
                        f.addAMinusX(a);
                        for (int x = LOW; x <= HIGH; x++) next[x - LOW] += Math.max(0, a - x);
                    }
                    case 2 -> {
                        f.addAbs(a);
                        for (int x = LOW; x <= HIGH; x++) next[x - LOW] += Math.abs(x - a);
                    }
                    case 3 -> {
                        f.clearRight();
                        long running = Long.MAX_VALUE;
                        for (int x = LOW; x <= HIGH; x++) next[x - LOW] = running = Math.min(running, table[x - LOW]);
                    }
                    case 4 -> {
                        f.clearLeft();
                        long running = Long.MAX_VALUE;
                        for (int x = HIGH; x >= LOW; x--) next[x - LOW] = running = Math.min(running, table[x - LOW]);
                    }
                    case 5 -> {
                        long d = random.nextInt(5) - 2;
                        f.shift(d);
                        for (int x = LOW; x <= HIGH; x++) next[x - LOW] = at(table, x - d);
                    }
                    default -> {
                        f.addConstant(a);
                        for (int i = 0; i < next.length; i++) next[i] += a;
                    }
                }
                table = next;
                for (int x = -40; x <= 40; x += 3) assertEquals(table[x - LOW], f.evaluate(x));
                assertEquals(Arrays.stream(table).min().orElseThrow(), f.minValue());
            }
        }
    }

    @Test
    void monotoneSequencesWithMinimumChange() {
        assertEquals(2, SlopeTrick.minCostNonDecreasing(new long[] {3, 1, 2}));
        assertEquals(9, SlopeTrick.minCostStrictlyIncreasing(new long[] {2, 1, 5, 11, 5, 9, 11}));
        assertEquals(12, SlopeTrick.minCostStrictlyIncreasing(new long[] {5, 4, 3, 2, 1}));
        Random random = new Random(1108);
        for (int iteration = 0; iteration < 200; iteration++) {
            int n = 1 + random.nextInt(12);
            long[] a = new long[n];
            for (int i = 0; i < n; i++) a[i] = random.nextInt(15);
            long[] values = Arrays.stream(a).distinct().sorted().toArray();
            long[] best = new long[values.length];
            for (long x : a) {
                long running = Long.MAX_VALUE;
                for (int j = 0; j < values.length; j++) {
                    running = Math.min(running, best[j]);
                    best[j] = running + Math.abs(x - values[j]);
                }
            }
            assertEquals(Arrays.stream(best).min().orElseThrow(), SlopeTrick.minCostNonDecreasing(a));
        }
    }
}
