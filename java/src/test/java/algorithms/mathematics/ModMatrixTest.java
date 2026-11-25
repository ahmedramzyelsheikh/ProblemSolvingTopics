package algorithms.mathematics;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertThrows;

import java.util.Arrays;
import java.util.Random;
import org.junit.jupiter.api.Test;

class ModMatrixTest {

    private static final long MOD = 1_000_000_007L;

    @Test
    void fibonacciAndLinearRecurrences() {
        long a = 0;
        long b = 1;
        for (int n = 0; n <= 90; n++) {
            assertEquals(a % MOD, ModMatrix.fibonacci(n, MOD));
            long next = (a + b) % MOD;
            a = b;
            b = next;
        }
        assertEquals(209_783_453L, ModMatrix.fibonacci(1_000_000_000_000_000_000L, MOD));
        long[] t = new long[41];
        t[1] = 1;
        t[2] = 1;
        for (int n = 3; n <= 40; n++) t[n] = t[n - 1] + t[n - 2] + t[n - 3];
        for (int n = 0; n <= 40; n++) assertEquals(t[n] % MOD, ModMatrix.linearRecurrence(new long[] {1, 1, 1}, new long[] {0, 1, 1}, n, MOD));
        long[] dice = new long[31];
        dice[0] = 1;
        for (int n = 1; n <= 30; n++) {
            long ways = 0;
            for (int face = 1; face <= 6 && face <= n; face++) ways += dice[n - face];
            dice[n] = ways % MOD;
        }
        long[] ones = {1, 1, 1, 1, 1, 1};
        for (int n = 6; n <= 30; n++) assertEquals(dice[n], ModMatrix.linearRecurrence(ones, Arrays.copyOf(dice, 6), n, MOD));
        assertThrows(IllegalArgumentException.class, () -> ModMatrix.linearRecurrence(new long[] {1}, new long[] {1, 2}, 5, MOD));
    }

    @Test
    void countWalksMatchesStepByStep() {
        int[][] cycle = {{0, 1, 0, 1}, {1, 0, 1, 0}, {0, 1, 0, 1}, {1, 0, 1, 0}};
        assertEquals(2, ModMatrix.countWalks(cycle, 0, 0, 2, MOD));
        assertEquals(0, ModMatrix.countWalks(cycle, 0, 1, 2, MOD));
        Random random = new Random(171);
        for (int iteration = 0; iteration < 50; iteration++) {
            int n = 1 + random.nextInt(5);
            int[][] adjacency = new int[n][n];
            for (int[] row : adjacency)
                for (int j = 0; j < n; j++) row[j] = random.nextInt(2);
            int length = random.nextInt(8);
            long[] ways = new long[n];
            ways[0] = 1;
            for (int step = 0; step < length; step++) {
                long[] next = new long[n];
                for (int u = 0; u < n; u++)
                    for (int v = 0; v < n; v++) next[v] += ways[u] * adjacency[u][v];
                ways = next;
            }
            for (int v = 0; v < n; v++) assertEquals(ways[v], ModMatrix.countWalks(adjacency, 0, v, length, MOD));
        }
    }
}
