package algorithms.coretechniques;

import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertThrows;

import java.util.ArrayList;
import java.util.List;
import java.util.NoSuchElementException;
import java.util.Random;
import org.junit.jupiter.api.Test;

class CoordinateCompressionTest {

    @Test
    void compressionKeepsTheRelativeOrder() {
        long[] a = {1_000_000_000L, -5, 42, -5, 7, 1_000_000_000L};
        assertArrayEquals(new int[] {3, 0, 2, 0, 1, 3}, CoordinateCompression.compress(a));
        CoordinateCompression.Compressor c = new CoordinateCompression.Compressor(a);
        assertEquals(4, c.size());
        assertEquals(2, c.indexOf(42));
        assertEquals(42, c.valueAt(2));
        assertEquals(2, c.countLess(8));
        assertEquals(0, c.countLess(-100));
        assertThrows(NoSuchElementException.class, () -> c.indexOf(8));
        Random random = new Random(15);
        for (int iteration = 0; iteration < 300; iteration++) {
            long[] b = new long[random.nextInt(20)];
            for (int i = 0; i < b.length; i++) b[i] = random.nextInt(2_000_001) - 1_000_000;
            int[] ranks = CoordinateCompression.compress(b);
            for (int i = 0; i < b.length; i++)
                for (int j = 0; j < b.length; j++) {
                    assertEquals(b[i] < b[j], ranks[i] < ranks[j]);
                    assertEquals(b[i] == b[j], ranks[i] == ranks[j]);
                }
        }
    }

    @Test
    void areaOfAUnionOfRectangles() {
        assertEquals(0, CoordinateCompression.unionArea(List.of()));
        assertEquals(7, CoordinateCompression.unionArea(List.of(
                new CoordinateCompression.Rectangle(0, 0, 2, 2), new CoordinateCompression.Rectangle(1, 1, 3, 3))));
        assertEquals(1_000_000_000_000_000_000L, CoordinateCompression.unionArea(List.of(
                new CoordinateCompression.Rectangle(0, 0, 1_000_000_000L, 1_000_000_000L),
                new CoordinateCompression.Rectangle(0, 0, 1, 1))));
        assertThrows(IllegalArgumentException.class,
                () -> CoordinateCompression.unionArea(List.of(new CoordinateCompression.Rectangle(0, 0, 0, 5))));
        Random random = new Random(16);
        for (int iteration = 0; iteration < 300; iteration++) {
            List<CoordinateCompression.Rectangle> rectangles = new ArrayList<>();
            boolean[][] covered = new boolean[12][12];
            for (int k = random.nextInt(6); k > 0; k--) {
                int x1 = random.nextInt(11);
                int x2 = x1 + 1 + random.nextInt(12 - x1);
                int y1 = random.nextInt(11);
                int y2 = y1 + 1 + random.nextInt(12 - y1);
                rectangles.add(new CoordinateCompression.Rectangle(x1, y1, x2, y2));
                for (int x = x1; x < x2; x++)
                    for (int y = y1; y < y2; y++) covered[x][y] = true;
            }
            long expected = 0;
            for (boolean[] row : covered)
                for (boolean cell : row) expected += cell ? 1 : 0;
            assertEquals(expected, CoordinateCompression.unionArea(rectangles));
        }
    }
}
