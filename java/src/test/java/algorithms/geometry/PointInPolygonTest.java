package algorithms.geometry;

import static org.junit.jupiter.api.Assertions.assertEquals;

import algorithms.geometry.PointInPolygon.Location;
import java.util.ArrayList;
import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class PointInPolygonTest {

    /** A random strictly convex polygon: edge vectors summing to zero, sorted by angle, parallel ones merged. */
    static List<Point> randomConvexPolygon(Random random, int range, int edges) {
        Point zero = new Point(0, 0);
        while (true) {
            List<Point> vectors = new ArrayList<>();
            Point sum = zero;
            for (int i = 0; i < edges; i++) {
                Point v = SegmentsTest.randomPoint(random, range);
                if (v.equals(zero)) continue;
                vectors.add(v);
                sum = sum.add(v);
            }
            if (!sum.equals(zero)) vectors.add(zero.subtract(sum));
            Vectors.sortByArgument(vectors);
            List<Point> merged = new ArrayList<>();
            for (Point v : vectors) {
                int last = merged.size() - 1;
                if (last >= 0 && Vectors.cross(merged.get(last), v) == 0 && Vectors.dot(merged.get(last), v) > 0) merged.set(last, merged.get(last).add(v));
                else merged.add(v);
            }
            int last = merged.size() - 1;
            if (last >= 1 && Vectors.cross(merged.get(last), merged.get(0)) == 0 && Vectors.dot(merged.get(last), merged.get(0)) > 0) {
                merged.set(0, merged.get(0).add(merged.get(last)));
                merged.remove(last);
            }
            if (merged.size() < 3) continue;
            List<Point> polygon = new ArrayList<>(List.of(zero));
            for (int i = 0; i + 1 < merged.size(); i++) polygon.add(polygon.get(polygon.size() - 1).add(merged.get(i)));
            return polygon;
        }
    }

    private static Location reference(List<Point> polygon, Point p) {
        double total = 0;
        int n = polygon.size();
        for (int i = 0; i < n; i++) {
            if (Segments.onSegment(p, polygon.get(i), polygon.get((i + 1) % n))) return Location.BOUNDARY;
            Point a = polygon.get(i).subtract(p);
            Point b = polygon.get((i + 1) % n).subtract(p);
            total += Math.atan2(Vectors.cross(a, b), Vectors.dot(a, b));
        }
        return Math.abs(total) > 3.0 ? Location.INSIDE : Location.OUTSIDE;
    }

    @Test
    void concaveExample() {
        List<Point> polygon = List.of(new Point(0, 0), new Point(6, 0), new Point(6, 6), new Point(3, 2), new Point(0, 6));
        assertEquals(Location.INSIDE, PointInPolygon.locate(polygon, new Point(1, 1)));
        assertEquals(Location.OUTSIDE, PointInPolygon.locate(polygon, new Point(3, 4)));
        assertEquals(Location.BOUNDARY, PointInPolygon.locate(polygon, new Point(3, 0)));
        assertEquals(Location.BOUNDARY, PointInPolygon.locate(polygon, new Point(3, 2)));
        assertEquals(1, PointInPolygon.windingNumber(polygon, new Point(1, 1)));
    }

    @Test
    void rayCastingAndWindingAgreeWithTheSweptAngle() {
        Random random = new Random(12301);
        for (int iteration = 0; iteration < 300; iteration++) {
            int range = 3 + random.nextInt(10);
            List<Point> polygon = GeometryTestHelpers.randomStarPolygon(random, range, 3 + random.nextInt(12));
            for (int x = -range - 1; x <= range + 1; x++) {
                for (int y = -range - 1; y <= range + 1; y++) {
                    Point p = new Point(x, y);
                    Location expected = reference(polygon, p);
                    assertEquals(expected, PointInPolygon.locate(polygon, p));
                    if (expected != Location.BOUNDARY) assertEquals(expected == Location.INSIDE ? 1 : 0, PointInPolygon.windingNumber(polygon, p));
                }
            }
        }
    }

    @Test
    void convexLocatorAgreesWithRayCasting() {
        Random random = new Random(12302);
        for (int iteration = 0; iteration < 300; iteration++) {
            List<Point> polygon = randomConvexPolygon(random, 6, 3 + random.nextInt(10));
            long minX = Long.MAX_VALUE;
            long maxX = Long.MIN_VALUE;
            long minY = Long.MAX_VALUE;
            long maxY = Long.MIN_VALUE;
            for (Point p : polygon) {
                minX = Math.min(minX, p.x());
                maxX = Math.max(maxX, p.x());
                minY = Math.min(minY, p.y());
                maxY = Math.max(maxY, p.y());
            }
            for (long x = minX - 1; x <= maxX + 1; x++) {
                for (long y = minY - 1; y <= maxY + 1; y++) {
                    Point q = new Point(x, y);
                    assertEquals(PointInPolygon.locate(polygon, q), PointInPolygon.locateConvex(polygon, q));
                }
            }
        }
    }
}
