package algorithms.dp;

import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertThrows;

import java.util.Random;
import org.junit.jupiter.api.Test;

class SosDpTest {

    @Test
    void transformsMatchDirectSums() {
        long[] small = {1, 2, 3, 4};
        SosDp.sumOverSubsets(small);
        assertArrayEquals(new long[] {1, 3, 4, 10}, small);
        SosDp.subsetMobius(small);
        assertArrayEquals(new long[] {1, 2, 3, 4}, small);
        assertThrows(IllegalArgumentException.class, () -> SosDp.sumOverSubsets(new long[] {1, 2, 3}));
        SosDp.BitCounts counts = SosDp.bitProblem(new int[] {3, 7, 2, 9, 2}, 4);
        assertArrayEquals(new long[] {3, 4, 2, 1, 2}, counts.subsets());
        assertArrayEquals(new long[] {2, 1, 4, 1, 4}, counts.supersets());
        assertArrayEquals(new long[] {5, 5, 4, 3, 4}, counts.intersecting());
        Random random = new Random(1002);
        for (int iteration = 0; iteration < 100; iteration++) {
            int bits = random.nextInt(7);
            int size = 1 << bits;
            long[] f = new long[size];
            for (int i = 0; i < size; i++) f[i] = random.nextInt(100) - 50;
            long[] below = f.clone();
            long[] above = f.clone();
            SosDp.sumOverSubsets(below);
            SosDp.sumOverSupersets(above);
            for (int mask = 0; mask < size; mask++) {
                long sub = 0;
                long sup = 0;
                for (int other = 0; other < size; other++) {
                    if ((other & mask) == other) sub += f[other];
                    if ((other & mask) == mask) sup += f[other];
                }
                assertEquals(sub, below[mask]);
                assertEquals(sup, above[mask]);
            }
            SosDp.subsetMobius(below);
            assertArrayEquals(f, below);
            int[] values = new int[1 + random.nextInt(30)];
            for (int i = 0; i < values.length; i++) values[i] = random.nextInt(size);
            SosDp.BitCounts got = SosDp.bitProblem(values, bits);
            for (int i = 0; i < values.length; i++) {
                long a = 0;
                long b = 0;
                long c = 0;
                for (int y : values) {
                    if ((values[i] | y) == values[i]) a++;
                    if ((values[i] & y) == values[i]) b++;
                    if ((values[i] & y) != 0) c++;
                }
                assertEquals(a, got.subsets()[i]);
                assertEquals(b, got.supersets()[i]);
                assertEquals(c, got.intersecting()[i]);
            }
        }
    }
}
