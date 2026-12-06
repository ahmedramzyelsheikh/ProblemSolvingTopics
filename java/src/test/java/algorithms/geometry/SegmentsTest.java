package algorithms.geometry;

import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.Random;
import org.junit.jupiter.api.Test;

class SegmentsTest {

    static Point randomPoint(Random random, int range) {
        return new Point(random.nextInt(2 * range + 1) - range, random.nextInt(2 * range + 1) - range);
    }

    private static boolean parametricIntersect(Point a, Point b, Point c, Point d) {
        Point r = b.subtract(a);
        Point s = d.subtract(c);
        long denominator = Vectors.cross(r, s);
        long tNumerator = Vectors.cross(c.subtract(a), s);
        long uNumerator = Vectors.cross(c.subtract(a), r);
        if (denominator != 0) return inside(tNumerator, denominator) && inside(uNumerator, denominator);
        if (uNumerator != 0 || Vectors.cross(c.subtract(a), s) != 0) return false;
        Point zero = new Point(0, 0);
        if (r.equals(zero) && s.equals(zero)) return a.equals(c);
        Point axis = r.equals(zero) ? s : r;
        long lo1 = Vectors.dot(a, axis);
        long hi1 = Vectors.dot(b, axis);
        long lo2 = Vectors.dot(c, axis);
        long hi2 = Vectors.dot(d, axis);
        return Math.max(Math.min(lo1, hi1), Math.min(lo2, hi2)) <= Math.min(Math.max(lo1, hi1), Math.max(lo2, hi2));
    }

    private static boolean inside(long numerator, long denominator) {
        return denominator > 0 ? numerator >= 0 && numerator <= denominator : numerator <= 0 && numerator >= denominator;
    }

    @Test
    void examples() {
        assertTrue(Segments.intersect(new Point(0, 0), new Point(4, 4), new Point(0, 4), new Point(4, 0)));
        assertTrue(Segments.intersect(new Point(0, 0), new Point(2, 2), new Point(2, 2), new Point(3, 0)));
        assertFalse(Segments.intersect(new Point(0, 0), new Point(1, 1), new Point(2, 2), new Point(3, 3)));
        assertArrayEquals(new double[] {2, 2}, Segments.intersectionPoint(new Point(0, 0), new Point(4, 4), new Point(0, 4), new Point(4, 0)), 1e-9);
        assertArrayEquals(new Point[] {new Point(2, 2), new Point(4, 4)},
                Segments.collinearOverlap(new Point(0, 0), new Point(4, 4), new Point(6, 6), new Point(2, 2)));
        assertEquals(Math.sqrt(10), Segments.distanceToSegment(new Point(5, 3), new Point(0, 0), new Point(4, 0)), 1e-9);
    }

    @Test
    void agreesWithAParametricSolution() {
        Random random = new Random(12101);
        for (int iteration = 0; iteration < 50000; iteration++) {
            int range = iteration % 2 == 0 ? 3 : 1000;
            Point a = randomPoint(random, range);
            Point b = randomPoint(random, range);
            Point c = randomPoint(random, range);
            Point d = randomPoint(random, range);
            boolean expected = parametricIntersect(a, b, c, d);
            assertEquals(expected, Segments.intersect(a, b, c, d));
            assertEquals(expected && Vectors.cross(b.subtract(a), d.subtract(c)) != 0, Segments.intersectionPoint(a, b, c, d) != null);
            Point[] overlap = Segments.collinearOverlap(a, b, c, d);
            if (overlap != null) {
                assertTrue(expected);
                assertTrue(Segments.onSegment(overlap[0], a, b));
                assertTrue(Segments.onSegment(overlap[1], c, d));
            }
        }
    }

    @Test
    void distanceMatchesSampling() {
        Random random = new Random(12102);
        for (int iteration = 0; iteration < 300; iteration++) {
            Point a = randomPoint(random, 20);
            Point b = randomPoint(random, 20);
            Point c = randomPoint(random, 20);
            Point d = randomPoint(random, 20);
            double sampled = Double.MAX_VALUE;
            for (int i = 0; i <= 200; i++) {
                double t = i / 200.0;
                double x = a.x() + t * (b.x() - a.x());
                double y = a.y() + t * (b.y() - a.y());
                for (int j = 0; j <= 200; j++) {
                    double u = j / 200.0;
                    sampled = Math.min(sampled, Math.hypot(x - (c.x() + u * (d.x() - c.x())), y - (c.y() + u * (d.y() - c.y()))));
                }
            }
            double exact = Segments.distance(a, b, c, d);
            assertTrue(exact <= sampled + 1e-9);
            assertTrue(sampled - exact < 0.3);
        }
    }
}
