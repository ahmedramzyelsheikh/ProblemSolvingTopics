package algorithms.advancedtechniques;

import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;

import java.util.Random;
import org.junit.jupiter.api.Test;

class CdqTest {

    @Test
    void dominanceMatchesAllPairs() {
        assertArrayEquals(new long[] {0, 2, 1, 2}, Cdq.countDominated(new long[][] {{1, 1, 1}, {2, 2, 2}, {1, 3, 1}, {2, 2, 2}}));
        assertEquals(0, Cdq.countDominated(new long[0][]).length);
        Random random = new Random(14101);
        for (int iteration = 0; iteration < 300; iteration++) {
            int range = 1 + random.nextInt(6);
            long[][] points = new long[1 + random.nextInt(60)][];
            for (int i = 0; i < points.length; i++) points[i] = new long[] {random.nextInt(range), random.nextInt(range), random.nextInt(range)};
            long[] result = Cdq.countDominated(points);
            for (int i = 0; i < points.length; i++) {
                long expected = 0;
                for (int j = 0; j < points.length; j++) {
                    if (j != i && points[j][0] <= points[i][0] && points[j][1] <= points[i][1] && points[j][2] <= points[i][2]) expected++;
                }
                assertEquals(expected, result[i]);
            }
        }
    }
}
