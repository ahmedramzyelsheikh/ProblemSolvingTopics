package algorithms.geometry;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertNotNull;
import static org.junit.jupiter.api.Assertions.assertNull;
import static org.junit.jupiter.api.Assertions.assertTrue;

import algorithms.geometry.Circles.Circle;
import algorithms.geometry.HalfPlaneIntersection.PointD;
import java.util.ArrayList;
import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class CirclesTest {

    private static double distance(PointD a, PointD b) {
        return Math.hypot(a.x() - b.x(), a.y() - b.y());
    }

    private static double distanceToLine(PointD p, PointD a, PointD b) {
        return Math.abs(HalfPlaneIntersection.cross(b.subtract(a), p.subtract(a))) / distance(a, b);
    }

    private static PointD randomPoint(Random random, int range) {
        return new PointD(random.nextInt(2 * range + 1) - range, random.nextInt(2 * range + 1) - range);
    }

    @Test
    void exactExamples() {
        Circle circle = new Circle(new PointD(0, 0), 5);
        assertEquals(2, Circles.lineIntersection(circle, new PointD(-10, 3), new PointD(10, 3)).size());
        assertEquals(1, Circles.lineIntersection(circle, new PointD(-10, 5), new PointD(10, 5)).size());
        assertEquals(0, Circles.lineIntersection(circle, new PointD(-10, 6), new PointD(10, 6)).size());
        List<PointD> points = Circles.circleIntersection(circle, new Circle(new PointD(8, 0), 5));
        assertEquals(2, points.size());
        assertEquals(4.0, points.get(0).x(), 1e-9);
        assertEquals(3.0, Math.abs(points.get(0).y()), 1e-9);
        assertEquals(1, Circles.circleIntersection(circle, new Circle(new PointD(10, 0), 5)).size());
        assertEquals(0, Circles.circleIntersection(circle, new Circle(new PointD(11, 0), 5)).size());
        Circle c = Circles.circumcircle(new PointD(0, 0), new PointD(4, 0), new PointD(0, 3));
        assertNotNull(c);
        assertEquals(2.5, c.r(), 1e-9);
        assertNull(Circles.circumcircle(new PointD(0, 0), new PointD(1, 1), new PointD(2, 2)));
    }

    @Test
    void randomIntersectionsLieOnBothCurves() {
        Random random = new Random(12801);
        for (int iteration = 0; iteration < 2000; iteration++) {
            Circle a = new Circle(randomPoint(random, 10), 1 + random.nextInt(8));
            PointD p = randomPoint(random, 10);
            PointD q = randomPoint(random, 10);
            if (p.equals(q)) q = new PointD(q.x() + 1, q.y());
            double d = distanceToLine(a.c(), p, q);
            List<PointD> linePoints = Circles.lineIntersection(a, p, q);
            if (d < a.r() - 1e-6) assertEquals(2, linePoints.size());
            if (d > a.r() + 1e-6) assertEquals(0, linePoints.size());
            for (PointD x : linePoints) {
                assertEquals(a.r(), distance(x, a.c()), 1e-6);
                assertTrue(distanceToLine(x, p, q) < 1e-6);
            }
            Circle b = new Circle(randomPoint(random, 10), 1 + random.nextInt(8));
            double centres = distance(a.c(), b.c());
            List<PointD> circlePoints = Circles.circleIntersection(a, b);
            if (centres > 1e-9 && centres < a.r() + b.r() - 1e-6 && centres > Math.abs(a.r() - b.r()) + 1e-6) assertEquals(2, circlePoints.size());
            if (centres > a.r() + b.r() + 1e-6 || centres < Math.abs(a.r() - b.r()) - 1e-6) assertEquals(0, circlePoints.size());
            for (PointD x : circlePoints) {
                assertEquals(a.r(), distance(x, a.c()), 1e-6);
                assertEquals(b.r(), distance(x, b.c()), 1e-6);
            }
        }
    }

    @Test
    void minimumEnclosingCircleMatchesPairsAndTriples() {
        Random random = new Random(12802);
        for (int iteration = 0; iteration < 300; iteration++) {
            List<PointD> points = new ArrayList<>();
            int count = 1 + random.nextInt(12);
            for (int i = 0; i < count; i++) points.add(randomPoint(random, iteration % 2 == 1 ? 1000 : 5));
            double best = Double.MAX_VALUE;
            for (int i = 0; i < points.size(); i++) {
                for (int j = i + 1; j < points.size(); j++) {
                    PointD pi = points.get(i);
                    PointD pj = points.get(j);
                    best = tryCircle(points, new Circle(new PointD((pi.x() + pj.x()) / 2, (pi.y() + pj.y()) / 2), distance(pi, pj) / 2), best);
                    for (int k = j + 1; k < points.size(); k++) {
                        Circle c = Circles.circumcircle(pi, pj, points.get(k));
                        if (c != null) best = tryCircle(points, c, best);
                    }
                }
            }
            if (best == Double.MAX_VALUE) best = 0;
            Circle mec = Circles.minimumEnclosingCircle(points);
            assertEquals(best, mec.r(), 1e-9 * Math.max(1, best));
            for (PointD p : points) assertTrue(mec.contains(p, 1e-6));
        }
    }

    private static double tryCircle(List<PointD> points, Circle c, double best) {
        for (PointD p : points) {
            if (!c.contains(p, 1e-6)) return best;
        }
        return Math.min(best, c.r());
    }
}
