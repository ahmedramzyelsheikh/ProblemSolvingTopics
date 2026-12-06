package algorithms.flows;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.ArrayList;
import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class MinCostFlowTest {

    private static MinCostFlow example() {
        MinCostFlow f = new MinCostFlow(4);
        f.addEdge(0, 1, 2, 1);
        f.addEdge(0, 2, 1, 2);
        f.addEdge(1, 2, 1, 1);
        f.addEdge(1, 3, 1, 3);
        f.addEdge(2, 3, 2, 1);
        return f;
    }

    static long bruteAssignment(long[][] cost) {
        return search(cost, 0, 0, 0);
    }

    private static long search(long[][] cost, int row, int used, long total) {
        if (row == cost.length) return total;
        long best = Long.MAX_VALUE;
        for (int j = 0; j < cost[row].length; j++) {
            if ((used >> j & 1) == 0) best = Math.min(best, search(cost, row + 1, used | 1 << j, total + cost[row][j]));
        }
        return best;
    }

    @Test
    void smallExampleAndLimit() {
        assertEquals(new MinCostFlow.Result(3, 10), example().solve(0, 3));
        assertEquals(new MinCostFlow.Result(1, 3), example().solve(0, 3, 1));
    }

    @Test
    void maximumFlowWithNoNegativeResidualCycle() {
        Random random = new Random(11301);
        for (int iteration = 0; iteration < 300; iteration++) {
            int n = 2 + random.nextInt(9);
            int m = random.nextInt(25);
            int[][] arcs = new int[m][];
            MinCostFlow f = new MinCostFlow(n);
            FlowNetwork g = new FlowNetwork(n);
            int[] ids = new int[m];
            for (int i = 0; i < m; i++) {
                int u = random.nextInt(n);
                int v = random.nextInt(n);
                int cost = u < v ? random.nextInt(16) - 5 : 5 * n + random.nextInt(11);
                int capacity = random.nextInt(5);
                arcs[i] = new int[] {u, v, capacity, cost};
                ids[i] = f.addEdge(u, v, capacity, cost);
                g.addEdge(u, v, capacity);
            }
            MinCostFlow.Result result = f.solve(0, n - 1);
            assertEquals(Dinic.run(g, 0, n - 1), result.flow());
            long recomputed = 0;
            List<int[]> residual = new ArrayList<>();
            for (int i = 0; i < m; i++) {
                long used = f.flow(ids[i]);
                assertTrue(used >= 0 && used <= arcs[i][2]);
                recomputed += used * arcs[i][3];
                if (used < arcs[i][2]) residual.add(new int[] {arcs[i][0], arcs[i][1], arcs[i][3]});
                if (used > 0) residual.add(new int[] {arcs[i][1], arcs[i][0], -arcs[i][3]});
            }
            assertEquals(result.cost(), recomputed);
            long[] distance = new long[n];
            boolean stable = false;
            for (int round = 0; round < n && !stable; round++) {
                stable = true;
                for (int[] e : residual) {
                    if (distance[e[0]] + e[2] < distance[e[1]]) {
                        distance[e[1]] = distance[e[0]] + e[2];
                        stable = false;
                    }
                }
            }
            assertTrue(stable, "the residual network has a negative cycle");
        }
    }

    @Test
    void assignmentMatchesEveryPermutation() {
        Random random = new Random(11302);
        for (int iteration = 0; iteration < 200; iteration++) {
            int n = 1 + random.nextInt(6);
            long[][] cost = new long[n][n];
            for (long[] row : cost) {
                for (int j = 0; j < n; j++) row[j] = random.nextInt(41) - 20;
            }
            assertEquals(bruteAssignment(cost), MinCostFlow.assignment(cost));
        }
    }
}
