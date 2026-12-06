package algorithms.geometry;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.ArrayList;
import java.util.HashSet;
import java.util.LinkedHashSet;
import java.util.List;
import java.util.Random;
import java.util.Set;
import org.junit.jupiter.api.Test;

class ConvexHullTest {

    private static boolean coveredByOthers(List<Point> points, int index) {
        Point p = points.get(index);
        int n = points.size();
        for (int i = 0; i < n; i++) {
            if (i == index) continue;
            for (int j = i + 1; j < n; j++) {
                if (j == index) continue;
                if (Segments.onSegment(p, points.get(i), points.get(j))) return true;
                for (int k = j + 1; k < n; k++) {
                    if (k == index || Vectors.cross(points.get(i), points.get(j), points.get(k)) == 0) continue;
                    long a = Vectors.cross(points.get(i), points.get(j), p);
                    long b = Vectors.cross(points.get(j), points.get(k), p);
                    long c = Vectors.cross(points.get(k), points.get(i), p);
                    if ((a >= 0 && b >= 0 && c >= 0) || (a <= 0 && b <= 0 && c <= 0)) return true;
                }
            }
        }
        return false;
    }

    private static boolean onHullBoundary(List<Point> points, int index) {
        if (points.size() == 1) return true;
        for (int q = 0; q < points.size(); q++) {
            if (q == index) continue;
            boolean left = true;
            boolean right = true;
            for (Point r : points) {
                long side = Vectors.cross(points.get(index), points.get(q), r);
                left &= side >= 0;
                right &= side <= 0;
            }
            if (left || right) return true;
        }
        return false;
    }

    @Test
    void smallSetWithAndWithoutCollinearPoints() {
        List<Point> points = List.of(new Point(0, 0), new Point(2, 0), new Point(4, 0), new Point(4, 4), new Point(0, 4), new Point(2, 2),
                new Point(1, 3), new Point(0, 2));
        assertEquals(List.of(new Point(0, 0), new Point(4, 0), new Point(4, 4), new Point(0, 4)), ConvexHull.build(points));
        assertEquals(List.of(new Point(0, 0), new Point(2, 0), new Point(4, 0), new Point(4, 4), new Point(0, 4), new Point(0, 2)),
                ConvexHull.build(points, true));
        assertEquals(List.of(new Point(1, 1), new Point(3, 3)), ConvexHull.build(List.of(new Point(1, 1), new Point(2, 2), new Point(3, 3))));
    }

    @Test
    void cornersAndBoundaryMatchBruteForce() {
        Random random = new Random(12401);
        for (int iteration = 0; iteration < 500; iteration++) {
            int range = 1 + random.nextInt(5);
            Set<Point> unique = new LinkedHashSet<>();
            int count = 1 + random.nextInt(10);
            for (int i = 0; i < count; i++) unique.add(SegmentsTest.randomPoint(random, range));
            List<Point> points = new ArrayList<>(unique);
            Set<Point> corners = new HashSet<>();
            Set<Point> boundary = new HashSet<>();
            for (int i = 0; i < points.size(); i++) {
                if (!coveredByOthers(points, i)) corners.add(points.get(i));
                if (onHullBoundary(points, i)) boundary.add(points.get(i));
            }
            List<Point> strict = ConvexHull.build(points);
            List<Point> full = ConvexHull.build(points, true);
            assertEquals(corners, new HashSet<>(strict));
            assertEquals(boundary, new HashSet<>(full));
            assertEquals(corners.size(), strict.size());
            assertEquals(boundary.size(), full.size());
            if (strict.size() < 3) continue;
            for (int i = 0; i < strict.size(); i++) {
                assertTrue(Vectors.cross(strict.get(i), strict.get((i + 1) % strict.size()), strict.get((i + 2) % strict.size())) > 0);
            }
            for (int i = 0; i < full.size(); i++) {
                assertTrue(Vectors.cross(full.get(i), full.get((i + 1) % full.size()), full.get((i + 2) % full.size())) >= 0);
            }
        }
    }
}
