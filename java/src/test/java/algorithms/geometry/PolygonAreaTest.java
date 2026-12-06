package algorithms.geometry;

import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class PolygonAreaTest {

    @Test
    void simpleExamples() {
        List<Point> square = List.of(new Point(0, 0), new Point(4, 0), new Point(4, 4), new Point(0, 4));
        assertEquals(32, PolygonArea.twiceSignedArea(square));
        assertEquals(16.0, PolygonArea.area(square), 1e-9);
        assertEquals(16, PolygonArea.boundaryLatticePoints(square));
        assertEquals(9, PolygonArea.interiorLatticePoints(square));
        assertArrayEquals(new double[] {2, 2}, PolygonArea.centroid(square), 1e-9);
        assertEquals(-32, PolygonArea.twiceSignedArea(List.of(new Point(0, 0), new Point(0, 4), new Point(4, 4), new Point(4, 0))));
    }

    @Test
    void picksTheoremMatchesCounting() {
        Random random = new Random(12201);
        for (int iteration = 0; iteration < 300; iteration++) {
            int range = 2 + random.nextInt(9);
            List<Point> polygon = GeometryTestHelpers.randomStarPolygon(random, range, 3 + random.nextInt(10));
            long inside = 0;
            long boundary = 0;
            for (int x = -range; x <= range; x++) {
                for (int y = -range; y <= range; y++) {
                    int where = GeometryTestHelpers.locate(polygon, new Point(x, y));
                    if (where == 1) inside++;
                    if (where == 0) boundary++;
                }
            }
            assertTrue(PolygonArea.twiceSignedArea(polygon) > 0);
            assertEquals(boundary, PolygonArea.boundaryLatticePoints(polygon));
            assertEquals(inside, PolygonArea.interiorLatticePoints(polygon));
            assertEquals(2 * inside + boundary - 2, PolygonArea.twiceSignedArea(polygon));
        }
    }
}
