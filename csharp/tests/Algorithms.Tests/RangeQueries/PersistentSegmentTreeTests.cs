using ProblemSolving.Algorithms.RangeQueries;

namespace ProblemSolving.Algorithms.Tests.RangeQueries;

public class PersistentSegmentTreeTests
{
    [Fact]
    public void EveryVersionStaysQueryable()
    {
        var tree = new PersistentSegmentTree(4);
        var v0 = tree.Build([1L, 2, 3, 4]);
        var v1 = tree.Set(v0, 1, 10);
        var v2 = tree.Add(v1, 3, 5);
        Assert.Equal(10, tree.Query(v0, 0, 4));
        Assert.Equal(18, tree.Query(v1, 0, 4));
        Assert.Equal(12, tree.Query(v2, 2, 4));
        Assert.Equal(2, tree.Query(v0, 1, 2));
        var random = new Random(723);
        for (var iteration = 0; iteration < 50; iteration++)
        {
            var n = 1 + random.Next(30);
            var t = new PersistentSegmentTree(n);
            var initial = Enumerable.Range(0, n).Select(_ => (long)random.Next(10)).ToArray();
            var arrays = new List<long[]> { initial };
            var roots = new List<int> { t.Build(initial) };
            for (var step = 0; step < 100; step++)
            {
                var b = random.Next(roots.Count);
                var copy = (long[])arrays[b].Clone();
                var i = random.Next(n);
                long value = random.Next(10);
                copy[i] = value;
                roots.Add(t.Set(roots[b], i, value));
                arrays.Add(copy);
                var check = random.Next(roots.Count);
                var l = random.Next(n + 1);
                var r = l + random.Next(n - l + 1);
                Assert.Equal(arrays[check][l..r].Sum(), t.Query(roots[check], l, r));
            }
        }
    }

    [Fact]
    public void KthSmallestInRange()
    {
        var small = new RangeKthSmallest([5L, 1, 4, 1, 9, 2]);
        Assert.Equal(1, small.Kth(0, 6, 0));
        Assert.Equal(4, small.Kth(1, 5, 2));
        Assert.Equal(3, small.CountLess(0, 6, 4));
        Assert.Throws<ArgumentOutOfRangeException>(() => small.Kth(2, 3, 1));
        var random = new Random(724);
        for (var iteration = 0; iteration < 100; iteration++)
        {
            var n = 1 + random.Next(50);
            var a = Enumerable.Range(0, n).Select(_ => (long)random.Next(30) - 10).ToArray();
            var r = new RangeKthSmallest(a);
            for (var q = 0; q < 100; q++)
            {
                var l = random.Next(n);
                var rr = l + 1 + random.Next(n - l);
                var part = a[l..rr].Order().ToArray();
                var k = random.Next(part.Length);
                Assert.Equal(part[k], r.Kth(l, rr, k));
                long x = random.Next(40) - 15;
                Assert.Equal(part.Count(y => y < x), r.CountLess(l, rr, x));
            }
        }
    }
}
