package algorithms.coretechniques;

import java.util.ArrayList;
import java.util.Comparator;
import java.util.List;
import java.util.TreeMap;

public final class SweepLine {

    public record Interval(long start, long end) {
    }

    public record Building(long left, long right, long height) {
    }

    public record SkylinePoint(long x, long height) {
    }

    private SweepLine() {
    }

    public static int maxOverlap(List<Interval> intervals) {
        long active = 0;
        long best = 0;
        for (long[] event : events(intervals)) {
            active += event[1];
            best = Math.max(best, active);
        }
        return (int) best;
    }

    public static long coveredLength(List<Interval> intervals) {
        long active = 0;
        long covered = 0;
        long previous = 0;
        for (long[] event : events(intervals)) {
            if (active > 0) covered += event[0] - previous;
            active += event[1];
            previous = event[0];
        }
        return covered;
    }

    public static List<Interval> mergeIntervals(List<Interval> intervals) {
        List<Interval> sorted = new ArrayList<>(intervals);
        sorted.sort(Comparator.comparingLong(Interval::start));
        List<Interval> merged = new ArrayList<>();
        for (Interval interval : sorted) {
            if (!merged.isEmpty() && interval.start() <= merged.getLast().end()) {
                Interval last = merged.removeLast();
                merged.add(new Interval(last.start(), Math.max(last.end(), interval.end())));
            } else {
                merged.add(interval);
            }
        }
        return merged;
    }

    public static List<SkylinePoint> skyline(List<Building> buildings) {
        List<long[]> events = new ArrayList<>();
        for (Building b : buildings) {
            if (b.left() >= b.right() || b.height() <= 0) throw new IllegalArgumentException("invalid building");
            events.add(new long[] {b.left(), b.height()});
            events.add(new long[] {b.right(), -b.height()});
        }
        events.sort(Comparator.comparingLong(e -> e[0]));
        TreeMap<Long, Integer> heights = new TreeMap<>();
        heights.put(0L, 1);
        List<SkylinePoint> result = new ArrayList<>();
        long previous = 0;
        int i = 0;
        while (i < events.size()) {
            long x = events.get(i)[0];
            for (; i < events.size() && events.get(i)[0] == x; i++) {
                long h = events.get(i)[1];
                if (h > 0) {
                    heights.merge(h, 1, Integer::sum);
                } else if (heights.merge(-h, -1, Integer::sum) == 0) {
                    heights.remove(-h);
                }
            }
            long current = heights.lastKey();
            if (current != previous) {
                result.add(new SkylinePoint(x, current));
                previous = current;
            }
        }
        return result;
    }

    private static List<long[]> events(List<Interval> intervals) {
        List<long[]> events = new ArrayList<>();
        for (Interval interval : intervals) {
            if (interval.start() > interval.end()) throw new IllegalArgumentException("start after end");
            events.add(new long[] {interval.start(), +1});
            events.add(new long[] {interval.end(), -1});
        }
        events.sort(Comparator.<long[]>comparingLong(e -> e[0]).thenComparingLong(e -> e[1]));
        return events;
    }
}
