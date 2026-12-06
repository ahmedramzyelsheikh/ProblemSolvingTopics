package algorithms.geometry;

import static org.junit.jupiter.api.Assertions.assertEquals;

import java.util.ArrayList;
import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class RotatingCalipersTest {

    @Test
    void rectangle() {
        List<Point> rectangle = List.of(new Point(0, 0), new Point(6, 0), new Point(6, 2), new Point(0, 2), new Point(3, 1));
        RotatingCalipers.FarthestPair pair = RotatingCalipers.farthestPair(rectangle);
        assertEquals(40, pair.distance2());
        assertEquals(40, Vectors.norm2(pair.b().subtract(pair.a())));
        assertEquals(2.0, RotatingCalipers.width(rectangle), 1e-9);
        assertEquals(0.0, RotatingCalipers.width(List.of(new Point(0, 0), new Point(5, 5))));
    }

    @Test
    void matchBruteForce() {
        Random random = new Random(12501);
        for (int iteration = 0; iteration < 500; iteration++) {
            int range = 1 + random.nextInt(iteration % 2 == 1 ? 1000 : 6);
            List<Point> points = new ArrayList<>();
            int count = 1 + random.nextInt(30);
            for (int i = 0; i < count; i++) points.add(SegmentsTest.randomPoint(random, range));
            long best = 0;
            for (Point p : points) {
                for (Point q : points) best = Math.max(best, Vectors.norm2(q.subtract(p)));
            }
            RotatingCalipers.FarthestPair pair = RotatingCalipers.farthestPair(points);
            assertEquals(best, pair.distance2());
            assertEquals(best, Vectors.norm2(pair.b().subtract(pair.a())));
            List<Point> hull = ConvexHull.build(points);
            double expected = 0;
            if (hull.size() >= 3) {
                expected = Double.MAX_VALUE;
                for (int i = 0; i < hull.size(); i++) {
                    double farthest = 0;
                    for (Point p : points) farthest = Math.max(farthest, Vectors.distanceToLine(p, hull.get(i), hull.get((i + 1) % hull.size())));
                    expected = Math.min(expected, farthest);
                }
            }
            assertEquals(expected, RotatingCalipers.width(points), 1e-9 * Math.max(1, expected));
        }
    }
}
