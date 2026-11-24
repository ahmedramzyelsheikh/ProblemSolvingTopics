namespace ProblemSolving.Algorithms.CoreTechniques;

public readonly record struct Interval(long Start, long End);

public readonly record struct Building(long Left, long Right, long Height);

public readonly record struct SkylinePoint(long X, long Height);

public static class SweepLine
{
    public static int MaxOverlap(IEnumerable<Interval> intervals)
    {
        long active = 0, best = 0;
        foreach (var (_, delta) in Events(intervals))
        {
            active += delta;
            best = Math.Max(best, active);
        }
        return (int)best;
    }

    public static long CoveredLength(IEnumerable<Interval> intervals)
    {
        long active = 0, covered = 0, previous = 0;
        foreach (var (time, delta) in Events(intervals))
        {
            if (active > 0) covered += time - previous;
            active += delta;
            previous = time;
        }
        return covered;
    }

    public static List<Interval> MergeIntervals(IEnumerable<Interval> intervals)
    {
        var merged = new List<Interval>();
        foreach (var interval in intervals.OrderBy(i => i.Start))
        {
            if (merged.Count > 0 && interval.Start <= merged[^1].End)
                merged[^1] = merged[^1] with { End = Math.Max(merged[^1].End, interval.End) };
            else
                merged.Add(interval);
        }
        return merged;
    }

    public static List<SkylinePoint> Skyline(IReadOnlyList<Building> buildings)
    {
        var events = new List<(long X, bool Start, int Id)>();
        for (var id = 0; id < buildings.Count; id++)
        {
            var b = buildings[id];
            if (b.Left >= b.Right || b.Height <= 0) throw new ArgumentException("Invalid building.", nameof(buildings));
            events.Add((b.Left, true, id));
            events.Add((b.Right, false, id));
        }
        events.Sort((p, q) => p.X.CompareTo(q.X));
        var heights = new SortedSet<(long Height, int Id)> { (0, -1) };
        var result = new List<SkylinePoint>();
        long previous = 0;
        var i = 0;
        while (i < events.Count)
        {
            var x = events[i].X;
            for (; i < events.Count && events[i].X == x; i++)
            {
                var (_, start, id) = events[i];
                if (start) heights.Add((buildings[id].Height, id));
                else heights.Remove((buildings[id].Height, id));
            }
            var current = heights.Max.Height;
            if (current != previous)
            {
                result.Add(new SkylinePoint(x, current));
                previous = current;
            }
        }
        return result;
    }

    private static List<(long Time, int Delta)> Events(IEnumerable<Interval> intervals)
    {
        var events = new List<(long Time, int Delta)>();
        foreach (var interval in intervals)
        {
            if (interval.Start > interval.End) throw new ArgumentException("Start after end.", nameof(intervals));
            events.Add((interval.Start, +1));
            events.Add((interval.End, -1));
        }
        events.Sort();
        return events;
    }
}
