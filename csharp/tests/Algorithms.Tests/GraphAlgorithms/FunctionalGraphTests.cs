using ProblemSolving.Algorithms.GraphAlgorithms;

namespace ProblemSolving.Algorithms.Tests.GraphAlgorithms;

public class FunctionalGraphTests
{
    [Fact]
    public void CyclesTailsAndSteps()
    {
        var g = new FunctionalGraph([1, 2, 0, 2, 3, 5]);
        Assert.Equal(2, g.CycleCount);
        Assert.Equal(3, g.CycleLength(4));
        Assert.Equal(2, g.DistanceToCycle(4));
        Assert.Equal(2, g.CycleEntry(4));
        Assert.True(g.OnCycle(5));
        Assert.Equal(4, g.Steps(4, 1));
        Assert.Equal(1, g.Steps(4, 3));
        Assert.Null(g.Steps(3, 4));
        Assert.Null(g.Steps(0, 5));
        Assert.Throws<ArgumentOutOfRangeException>(() => new FunctionalGraph([3]));
        var random = new Random(616);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var n = 1 + random.Next(15);
            var next = Enumerable.Range(0, n).Select(_ => random.Next(n)).ToArray();
            var f = new FunctionalGraph(next);
            for (var u = 0; u < n; u++)
            {
                var first = Enumerable.Repeat(-1, n).ToArray();
                var v = u;
                for (var step = 0; step <= 2 * n; step++)
                {
                    if (first[v] == -1) first[v] = step;
                    v = next[v];
                }
                var onCycle = new bool[n];
                for (var x = 0; x < n; x++)
                {
                    var y = next[x];
                    for (var s = 0; s < n; s++, y = next[y])
                        if (y == x) onCycle[x] = true;
                }
                var tail = 0;
                for (var x = u; !onCycle[x]; x = next[x]) tail++;
                Assert.Equal(tail, f.DistanceToCycle(u));
                Assert.Equal(onCycle[u], f.OnCycle(u));
                for (var t = 0; t < n; t++)
                {
                    var got = f.Steps(u, t);
                    Assert.Equal(first[t] != -1, got is not null);
                    if (got is not null) Assert.Equal(first[t], got);
                }
            }
        }
    }
}
