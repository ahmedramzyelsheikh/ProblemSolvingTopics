package algorithms.flows;

import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;

import java.util.Arrays;
import java.util.Random;
import org.junit.jupiter.api.Test;

class HungarianTest {

    private static long[][] randomMatrix(Random random, int n, int m, int low, int high) {
        long[][] a = new long[n][m];
        for (long[] row : a) {
            for (int j = 0; j < m; j++) row[j] = low + random.nextInt(high - low + 1);
        }
        return a;
    }

    @Test
    void classicMatrix() {
        long[][] cost = {{9, 2, 7, 8}, {6, 4, 3, 7}, {5, 8, 1, 8}, {7, 6, 9, 4}};
        Hungarian.Result result = Hungarian.solve(cost);
        assertEquals(13, result.value());
        assertArrayEquals(new int[] {1, 0, 2, 3}, result.assignment());
        assertEquals(5, Hungarian.maxWeight(new long[][] {{1, 2}, {3, 4}}).value());
    }

    @Test
    void matchesBruteForceOnRectangularMatrices() {
        Random random = new Random(11501);
        for (int iteration = 0; iteration < 400; iteration++) {
            int n = 1 + random.nextInt(6);
            long[][] cost = randomMatrix(random, n, n + random.nextInt(3), -20, 20);
            Hungarian.Result result = Hungarian.solve(cost);
            assertEquals(MinCostFlowTest.bruteAssignment(cost), result.value());
            assertEquals(n, Arrays.stream(result.assignment()).distinct().count());
            long recomputed = 0;
            for (int i = 0; i < n; i++) recomputed += cost[i][result.assignment()[i]];
            assertEquals(result.value(), recomputed);
        }
    }

    @Test
    void agreesWithMinCostFlow() {
        Random random = new Random(11502);
        for (int iteration = 0; iteration < 40; iteration++) {
            int n = 1 + random.nextInt(40);
            long[][] cost = randomMatrix(random, n, n, 0, 1_000_000);
            assertEquals(MinCostFlow.assignment(cost), Hungarian.solve(cost).value());
        }
    }
}
