package algorithms.rangequeries;

import static org.junit.jupiter.api.Assertions.assertEquals;

import java.util.Random;
import org.junit.jupiter.api.Test;

class SegmentTreeBeatsTest {

    @Test
    void chminChmaxAddMatchBruteForce() {
        Random random = new Random(727);
        for (int iteration = 0; iteration < 100; iteration++) {
            int n = 1 + random.nextInt(50);
            long[] a = new long[n];
            for (int i = 0; i < n; i++) a[i] = random.nextInt(41) - 20;
            SegmentTreeBeats tree = new SegmentTreeBeats(a);
            for (int step = 0; step < 200; step++) {
                int l = random.nextInt(n);
                int r = l + 1 + random.nextInt(n - l);
                long x = random.nextInt(41) - 20;
                switch (random.nextInt(4)) {
                    case 0 -> {
                        tree.chmin(l, r, x);
                        for (int k = l; k < r; k++) a[k] = Math.min(a[k], x);
                    }
                    case 1 -> {
                        tree.chmax(l, r, x);
                        for (int k = l; k < r; k++) a[k] = Math.max(a[k], x);
                    }
                    case 2 -> {
                        long d = random.nextInt(11) - 5;
                        tree.add(l, r, d);
                        for (int k = l; k < r; k++) a[k] += d;
                    }
                    default -> {
                        long s = 0;
                        long hi = Long.MIN_VALUE;
                        long lo = Long.MAX_VALUE;
                        for (int k = l; k < r; k++) {
                            s += a[k];
                            hi = Math.max(hi, a[k]);
                            lo = Math.min(lo, a[k]);
                        }
                        assertEquals(s, tree.sum(l, r));
                        assertEquals(hi, tree.max(l, r));
                        assertEquals(lo, tree.min(l, r));
                    }
                }
            }
        }
    }
}
