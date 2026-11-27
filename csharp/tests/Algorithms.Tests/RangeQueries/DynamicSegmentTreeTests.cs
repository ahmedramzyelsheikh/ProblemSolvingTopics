using ProblemSolving.Algorithms.RangeQueries;

namespace ProblemSolving.Algorithms.Tests.RangeQueries;

public class DynamicSegmentTreeTests
{
    [Fact]
    public void HugeCoordinateRange()
    {
        var tree = new DynamicSegmentTree(-1_000_000_000_000L, 1_000_000_000_000L);
        tree.Add(-5, 3);
        tree.Add(999_999_999_999L, 4);
        tree.Add(0, 2);
        Assert.Equal(5, tree.Query(-10, 1));
        Assert.Equal(6, tree.Query(0, 1_000_000_000_000L));
        Assert.Equal(0, tree.LowerBound(4));
        Assert.Equal(999_999_999_999L, tree.LowerBound(6));
        Assert.Equal(1_000_000_000_000L, tree.LowerBound(10));
        Assert.True(tree.NodeCount < 3 * 45);
        Assert.Throws<ArgumentOutOfRangeException>(() => tree.Add(1_000_000_000_000L, 1));
        var random = new Random(725);
        for (var iteration = 0; iteration < 50; iteration++)
        {
            long low = -random.Next(1000);
            var high = low + 1 + random.Next(2000);
            var t = new DynamicSegmentTree(low, high);
            var reference = new SortedDictionary<long, long>();
            for (var step = 0; step < 300; step++)
            {
                var p = low + random.NextInt64(high - low);
                long d = random.Next(5);
                t.Add(p, d);
                reference[p] = reference.GetValueOrDefault(p) + d;
                var a = low + random.NextInt64(high - low + 1);
                var b = a + random.NextInt64(high - a + 1);
                Assert.Equal(reference.Where(e => a <= e.Key && e.Key < b).Sum(e => e.Value), t.Query(a, b));
                long target = random.Next(60);
                var expected = high;
                if (target <= 0) expected = low;
                else
                {
                    long running = 0;
                    foreach (var (key, value) in reference)
                    {
                        running += value;
                        if (running < target) continue;
                        expected = key;
                        break;
                    }
                }
                Assert.Equal(expected, t.LowerBound(target));
            }
        }
    }
}
