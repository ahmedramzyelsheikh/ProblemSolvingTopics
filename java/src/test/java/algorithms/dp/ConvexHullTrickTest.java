package algorithms.dp;

import static org.junit.jupiter.api.Assertions.assertEquals;

import algorithms.dp.ConvexHullTrick.Line;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class ConvexHullTrickTest {

    private static long minimum(List<Line> lines, long x) {
        long best = Long.MAX_VALUE;
        for (Line l : lines) best = Math.min(best, l.at(x));
        return best;
    }

    @Test
    void minimumOfLinesMatchesBruteForce() {
        Random random = new Random(1102);
        for (int iteration = 0; iteration < 200; iteration++) {
            ConvexHullTrick.LiChaoTree tree = new ConvexHullTrick.LiChaoTree(-50, 50);
            List<Line> lines = new ArrayList<>();
            for (int step = 0; step < 40; step++) {
                if (lines.isEmpty() || random.nextBoolean()) {
                    Line line = new Line(random.nextInt(41) - 20, random.nextInt(201) - 100);
                    lines.add(line);
                    tree.addLine(line.slope(), line.intercept());
                }
                long x = random.nextInt(101) - 50;
                assertEquals(minimum(lines, x), tree.query(x));
            }
            ConvexHullTrick.MonotoneCht hull = new ConvexHullTrick.MonotoneCht();
            List<Line> sorted = new ArrayList<>();
            long slope = 30;
            long at = -40;
            for (int step = 0; step < 40; step++) {
                if (sorted.isEmpty() || random.nextBoolean()) {
                    slope -= random.nextInt(3);
                    Line line = new Line(slope, random.nextInt(201) - 100);
                    sorted.add(line);
                    hull.addLine(line.slope(), line.intercept());
                }
                at += random.nextInt(3);
                assertEquals(minimum(sorted, at), hull.query(at));
            }
        }
    }

    @Test
    void frogMatchesQuadraticDp() {
        assertEquals(20, ConvexHullTrick.frogMinCost(new long[] {1, 2, 3, 4, 5}, 6));
        Random random = new Random(1103);
        for (int iteration = 0; iteration < 100; iteration++) {
            int n = 1 + random.nextInt(25);
            long[] h = new long[n];
            long current = random.nextInt(10);
            for (int i = 0; i < n; i++) h[i] = current += 1 + random.nextInt(10);
            long c = random.nextInt(50);
            long[] best = new long[n];
            Arrays.fill(best, Long.MAX_VALUE);
            best[0] = 0;
            for (int j = 1; j < n; j++) {
                for (int i = 0; i < j; i++) best[j] = Math.min(best[j], best[i] + (h[j] - h[i]) * (h[j] - h[i]) + c);
            }
            assertEquals(best[n - 1], ConvexHullTrick.frogMinCost(h, c));
        }
    }
}
