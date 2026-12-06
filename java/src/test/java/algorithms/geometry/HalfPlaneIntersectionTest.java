package algorithms.geometry;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertTrue;

import algorithms.geometry.HalfPlaneIntersection.HalfPlane;
import algorithms.geometry.HalfPlaneIntersection.PointD;
import java.util.ArrayList;
import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class HalfPlaneIntersectionTest {

    private static List<PointD> clip(List<PointD> polygon, HalfPlane h) {
        List<PointD> result = new ArrayList<>();
        for (int i = 0; i < polygon.size(); i++) {
            PointD a = polygon.get(i);
            PointD b = polygon.get((i + 1) % polygon.size());
            boolean insideA = HalfPlaneIntersection.cross(h.d(), a.subtract(h.p())) >= 0;
            boolean insideB = HalfPlaneIntersection.cross(h.d(), b.subtract(h.p())) >= 0;
            if (insideA) result.add(a);
            if (insideA == insideB) continue;
            double t = HalfPlaneIntersection.cross(h.d(), h.p().subtract(a)) / HalfPlaneIntersection.cross(h.d(), b.subtract(a));
            result.add(a.add(b.subtract(a).multiply(t)));
        }
        return result;
    }

    private static HalfPlane plane(double px, double py, double dx, double dy) {
        return new HalfPlane(new PointD(px, py), new PointD(dx, dy));
    }

    @Test
    void fewConstraints() {
        List<HalfPlane> triangle = List.of(plane(0, 0, 0, -1), plane(0, 0, 1, 0), plane(4, 0, -1, 1));
        assertEquals(8.0, HalfPlaneIntersection.area(HalfPlaneIntersection.solve(triangle, 1e9)), 1e-6);
        assertEquals(20.0, HalfPlaneIntersection.area(HalfPlaneIntersection.solve(List.of(plane(0, 0, 1, 0), plane(0, 1, -1, 0)), 10)), 1e-6);
        assertTrue(HalfPlaneIntersection.solve(List.of(plane(1, 0, 0, -1), plane(0, 0, 0, 1)), 10).isEmpty());
    }

    @Test
    void matchesClippingTheBoundingBox() {
        Random random = new Random(12701);
        double bound = 100;
        for (int iteration = 0; iteration < 1000; iteration++) {
            List<HalfPlane> planes = new ArrayList<>();
            int count = 1 + random.nextInt(12);
            for (int i = 0; i < count; i++) {
                double dx = random.nextInt(41) - 20;
                double dy = random.nextInt(41) - 20;
                if (dx == 0 && dy == 0) dx = 1;
                planes.add(plane(random.nextInt(41) - 20, random.nextInt(41) - 20, dx, dy));
            }
            List<PointD> reference = new ArrayList<>(List.of(new PointD(-bound, -bound), new PointD(bound, -bound), new PointD(bound, bound), new PointD(-bound, bound)));
            for (HalfPlane h : planes) reference = clip(reference, h);
            double expected = reference.size() >= 3 ? HalfPlaneIntersection.area(reference) : 0;
            List<PointD> result = HalfPlaneIntersection.solve(planes, bound);
            double actual = result.size() >= 3 ? HalfPlaneIntersection.area(result) : 0;
            assertEquals(expected, actual, 1e-6 * Math.max(1, expected));
        }
    }
}
