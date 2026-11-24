package algorithms.coretechniques;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import algorithms.coretechniques.SweepLine.Building;
import algorithms.coretechniques.SweepLine.Interval;
import algorithms.coretechniques.SweepLine.SkylinePoint;
import java.util.ArrayList;
import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class SweepLineTest {

    private static List<Interval> randomIntervals(Random random) {
        List<Interval> intervals = new ArrayList<>();
        for (int k = random.nextInt(8); k > 0; k--) {
            long start = random.nextInt(20);
            intervals.add(new Interval(start, start + random.nextInt(6)));
        }
        return intervals;
    }

    @Test
    void maximumOverlapTreatsIntervalsAsHalfOpen() {
        assertEquals(2, SweepLine.maxOverlap(List.of(new Interval(5, 8), new Interval(2, 4), new Interval(3, 9))));
        assertEquals(1, SweepLine.maxOverlap(List.of(new Interval(1, 3), new Interval(3, 5))));
        assertEquals(0, SweepLine.maxOverlap(List.of()));
        Random random = new Random(17);
        for (int iteration = 0; iteration < 500; iteration++) {
            List<Interval> intervals = randomIntervals(random);
            int expected = 0;
            for (long t = 0; t < 30; t++) {
                int active = 0;
                for (Interval i : intervals) if (i.start() <= t && t < i.end()) active++;
                expected = Math.max(expected, active);
            }
            assertEquals(expected, SweepLine.maxOverlap(intervals));
        }
    }

    @Test
    void coveredLengthOfAUnion() {
        assertEquals(7, SweepLine.coveredLength(List.of(new Interval(1, 4), new Interval(2, 6), new Interval(8, 10))));
        Random random = new Random(18);
        for (int iteration = 0; iteration < 500; iteration++) {
            List<Interval> intervals = randomIntervals(random);
            long expected = 0;
            for (long t = 0; t < 30; t++) {
                final long time = t;
                if (intervals.stream().anyMatch(i -> i.start() <= time && time < i.end())) expected++;
            }
            assertEquals(expected, SweepLine.coveredLength(intervals));
        }
    }

    @Test
    void mergeOverlappingAndTouchingIntervals() {
        assertEquals(List.of(new Interval(1, 6), new Interval(8, 10), new Interval(15, 18)),
                SweepLine.mergeIntervals(List.of(new Interval(1, 3), new Interval(2, 6), new Interval(8, 10), new Interval(15, 18))));
        assertEquals(List.of(new Interval(1, 5)), SweepLine.mergeIntervals(List.of(new Interval(1, 4), new Interval(4, 5))));
        assertEquals(List.of(new Interval(1, 2), new Interval(5, 7)), SweepLine.mergeIntervals(List.of(new Interval(5, 7), new Interval(1, 2))));
        assertEquals(List.of(new Interval(1, 10)), SweepLine.mergeIntervals(List.of(new Interval(1, 10), new Interval(2, 3))));
    }

    @Test
    void skyline() {
        List<Building> buildings = List.of(new Building(2, 9, 10), new Building(3, 7, 15), new Building(5, 12, 12),
                new Building(15, 20, 10), new Building(19, 24, 8));
        assertEquals(List.of(new SkylinePoint(2, 10), new SkylinePoint(3, 15), new SkylinePoint(7, 12), new SkylinePoint(12, 0),
                new SkylinePoint(15, 10), new SkylinePoint(20, 8), new SkylinePoint(24, 0)), SweepLine.skyline(buildings));
        assertEquals(List.of(new SkylinePoint(0, 3), new SkylinePoint(5, 0)),
                SweepLine.skyline(List.of(new Building(0, 2, 3), new Building(2, 5, 3))));
        assertTrue(SweepLine.skyline(List.of()).isEmpty());
        assertThrows(IllegalArgumentException.class, () -> SweepLine.skyline(List.of(new Building(3, 3, 1))));
        Random random = new Random(19);
        for (int iteration = 0; iteration < 300; iteration++) {
            List<Building> b = new ArrayList<>();
            for (int k = random.nextInt(6); k > 0; k--) {
                long left = random.nextInt(15);
                b.add(new Building(left, left + 1 + random.nextInt(6), 1 + random.nextInt(5)));
            }
            List<SkylinePoint> brute = new ArrayList<>();
            long previous = 0;
            for (long t = 0; t <= 25; t++) {
                long h = 0;
                for (Building x : b) if (x.left() <= t && t < x.right()) h = Math.max(h, x.height());
                if (h != previous) brute.add(new SkylinePoint(t, h));
                previous = h;
            }
            assertEquals(brute, SweepLine.skyline(b));
        }
    }
}
