package algorithms.geometry;

import static org.junit.jupiter.api.Assertions.assertEquals;

import java.util.ArrayList;
import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class ClosestPairTest {

    @Test
    void smallSet() {
        ClosestPair.Result result = ClosestPair.find(List.of(new Point(0, 0), new Point(10, 10), new Point(3, 4), new Point(7, 7), new Point(20, 0)));
        assertEquals(18, result.distance2());
        assertEquals(18, Vectors.norm2(result.b().subtract(result.a())));
        assertEquals(0, ClosestPair.find(List.of(new Point(5, 5), new Point(1, 2), new Point(5, 5))).distance2());
    }

    @Test
    void matchesAllPairs() {
        Random random = new Random(12601);
        for (int iteration = 0; iteration < 400; iteration++) {
            long range = iteration % 3 == 0 ? 5 : iteration % 3 == 1 ? 1000 : 1_000_000_000L;
            List<Point> points = new ArrayList<>();
            int count = 2 + random.nextInt(200);
            for (int i = 0; i < count; i++) {
                points.add(new Point(random.nextLong(-range, range + 1), random.nextLong(-range, range + 1)));
            }
            long best = Long.MAX_VALUE;
            for (int i = 0; i < points.size(); i++) {
                for (int j = i + 1; j < points.size(); j++) best = Math.min(best, Vectors.norm2(points.get(j).subtract(points.get(i))));
            }
            ClosestPair.Result result = ClosestPair.find(points);
            assertEquals(best, result.distance2());
            assertEquals(best, Vectors.norm2(result.b().subtract(result.a())));
        }
    }
}
