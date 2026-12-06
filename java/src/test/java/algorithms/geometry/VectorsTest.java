package algorithms.geometry;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.ArrayList;
import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class VectorsTest {

    @Test
    void crossDotAndOrientation() {
        Point a = new Point(1, 2);
        Point b = new Point(3, -1);
        assertEquals(1, Vectors.dot(a, b));
        assertEquals(-7, Vectors.cross(a, b));
        assertEquals(1, Vectors.orientation(new Point(0, 0), new Point(4, 0), new Point(1, 3)));
        assertEquals(-1, Vectors.orientation(new Point(0, 0), new Point(4, 0), new Point(1, -3)));
        assertEquals(0, Vectors.orientation(new Point(0, 0), new Point(4, 4), new Point(-2, -2)));
        assertEquals(5.0, Vectors.distanceToLine(new Point(0, 5), new Point(-3, 0), new Point(7, 0)), 1e-9);
    }

    @Test
    void orientationAgreesWithFloatingPointArea() {
        Random random = new Random(12001);
        for (int iteration = 0; iteration < 20000; iteration++) {
            Point a = new Point(random.nextInt(2001) - 1000, random.nextInt(2001) - 1000);
            Point b = new Point(random.nextInt(2001) - 1000, random.nextInt(2001) - 1000);
            Point c = new Point(random.nextInt(2001) - 1000, random.nextInt(2001) - 1000);
            double area = ((double) b.x() - a.x()) * ((double) c.y() - a.y()) - ((double) b.y() - a.y()) * ((double) c.x() - a.x());
            assertEquals((int) Math.signum(area), Vectors.orientation(a, b, c));
            assertEquals(-Vectors.orientation(a, c, b), Vectors.orientation(a, b, c));
        }
    }

    @Test
    void sortingByArgumentMatchesAtan2() {
        Random random = new Random(12002);
        for (int iteration = 0; iteration < 300; iteration++) {
            List<Point> points = new ArrayList<>();
            int count = 1 + random.nextInt(40);
            for (int i = 0; i < count; i++) points.add(new Point(random.nextInt(9) - 4, random.nextInt(9) - 4));
            Vectors.sortByArgument(points);
            for (int i = 0; i + 1 < points.size(); i++) assertTrue(argument(points.get(i)) <= argument(points.get(i + 1)) + 1e-12);
        }
    }

    private static double argument(Point p) {
        return p.x() == 0 && p.y() == 0 ? 0 : Math.atan2(p.y(), p.x());
    }
}
