using ProblemSolving.Algorithms.CoreTechniques;

namespace ProblemSolving.Algorithms.Tests.CoreTechniques;

public class SweepLineTests
{
    private static List<Interval> RandomIntervals(Random random)
    {
        var intervals = new List<Interval>();
        for (var k = random.Next(8); k > 0; k--)
        {
            long start = random.Next(20);
            intervals.Add(new Interval(start, start + random.Next(6)));
        }
        return intervals;
    }

    [Fact]
    public void MaximumOverlapTreatsIntervalsAsHalfOpen()
    {
        Assert.Equal(2, SweepLine.MaxOverlap([new(5, 8), new(2, 4), new(3, 9)]));
        Assert.Equal(1, SweepLine.MaxOverlap([new(1, 3), new(3, 5)]));
        Assert.Equal(0, SweepLine.MaxOverlap([]));
        var random = new Random(17);
        for (var iteration = 0; iteration < 500; iteration++)
        {
            var intervals = RandomIntervals(random);
            var expected = Enumerable.Range(0, 30).Select(t => intervals.Count(i => i.Start <= t && t < i.End)).Max();
            Assert.Equal(expected, SweepLine.MaxOverlap(intervals));
        }
    }

    [Fact]
    public void CoveredLengthOfAUnion()
    {
        Assert.Equal(7, SweepLine.CoveredLength([new(1, 4), new(2, 6), new(8, 10)]));
        var random = new Random(18);
        for (var iteration = 0; iteration < 500; iteration++)
        {
            var intervals = RandomIntervals(random);
            var expected = Enumerable.Range(0, 30).Count(t => intervals.Any(i => i.Start <= t && t < i.End));
            Assert.Equal(expected, SweepLine.CoveredLength(intervals));
        }
    }

    [Fact]
    public void MergeOverlappingAndTouchingIntervals()
    {
        Assert.Equal([new(1, 6), new(8, 10), new(15, 18)], SweepLine.MergeIntervals([new(1, 3), new(2, 6), new(8, 10), new(15, 18)]));
        Assert.Equal([new(1, 5)], SweepLine.MergeIntervals([new(1, 4), new(4, 5)]));
        Assert.Equal([new(1, 2), new(5, 7)], SweepLine.MergeIntervals([new(5, 7), new(1, 2)]));
        Assert.Equal([new(1, 10)], SweepLine.MergeIntervals([new(1, 10), new(2, 3)]));
    }

    [Fact]
    public void Skyline()
    {
        Building[] buildings = [new(2, 9, 10), new(3, 7, 15), new(5, 12, 12), new(15, 20, 10), new(19, 24, 8)];
        Assert.Equal([new(2, 10), new(3, 15), new(7, 12), new(12, 0), new(15, 10), new(20, 8), new(24, 0)], SweepLine.Skyline(buildings));
        Assert.Equal([new(0, 3), new(5, 0)], SweepLine.Skyline([new(0, 2, 3), new(2, 5, 3)]));
        Assert.Empty(SweepLine.Skyline([]));
        Assert.Throws<ArgumentException>(() => SweepLine.Skyline([new(3, 3, 1)]));
        var random = new Random(19);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var b = new List<Building>();
            for (var k = random.Next(6); k > 0; k--)
            {
                long left = random.Next(15);
                b.Add(new Building(left, left + random.Next(1, 7), random.Next(1, 6)));
            }
            var brute = new List<SkylinePoint>();
            long previous = 0;
            for (long t = 0; t <= 25; t++)
            {
                var h = b.Where(x => x.Left <= t && t < x.Right).Select(x => x.Height).DefaultIfEmpty(0).Max();
                if (h != previous) brute.Add(new SkylinePoint(t, h));
                previous = h;
            }
            Assert.Equal(brute, SweepLine.Skyline(b));
        }
    }
}
