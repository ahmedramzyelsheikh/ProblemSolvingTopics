using ProblemSolving.Algorithms.Trees;

namespace ProblemSolving.Algorithms.Tests.Trees;

public class DsuVariantsTests
{
    [Fact]
    public void RollbackRestoresEarlierStates()
    {
        var dsu = new RollbackDsu(4);
        var empty = dsu.Snapshot();
        Assert.True(dsu.Unite(0, 1));
        var afterFirst = dsu.Snapshot();
        Assert.True(dsu.Unite(2, 3));
        Assert.False(dsu.Unite(1, 0));
        Assert.True(dsu.Unite(1, 2));
        Assert.Equal(1, dsu.Components);
        dsu.Rollback(afterFirst);
        Assert.Equal(3, dsu.Components);
        Assert.True(dsu.Same(0, 1));
        Assert.False(dsu.Same(2, 3));
        dsu.Rollback(empty);
        Assert.Equal(4, dsu.Components);
        var random = new Random(451);
        for (var iteration = 0; iteration < 100; iteration++)
        {
            var n = 1 + random.Next(20);
            var d = new RollbackDsu(n);
            var labels = new List<int[]> { Enumerable.Range(0, n).ToArray() };
            var snapshots = new List<int> { d.Snapshot() };
            for (var step = 0; step < 100; step++)
            {
                var op = random.Next(5);
                if (op == 0 && snapshots.Count > 1)
                {
                    var target = snapshots[^1];
                    snapshots.RemoveAt(snapshots.Count - 1);
                    labels.RemoveAt(labels.Count - 1);
                    d.Rollback(target);
                }
                else if (op == 1)
                {
                    snapshots.Add(d.Snapshot());
                    labels.Add((int[])labels[^1].Clone());
                }
                else
                {
                    var a = random.Next(n);
                    var b = random.Next(n);
                    var label = labels[^1];
                    var la = label[a];
                    var lb = label[b];
                    Assert.Equal(la != lb, d.Unite(a, b));
                    for (var i = 0; i < n; i++)
                        if (label[i] == lb) label[i] = la;
                }
                var current = labels[^1];
                for (var a = 0; a < n; a++)
                    for (var b = 0; b < n; b++) Assert.Equal(current[a] == current[b], d.Same(a, b));
            }
        }
    }

    [Fact]
    public void WeightedDifferencesStayConsistent()
    {
        var dsu = new WeightedDsu(4);
        Assert.True(dsu.Unite(0, 1, 5));
        Assert.True(dsu.Unite(1, 2, -2));
        Assert.Equal(3, dsu.Difference(0, 2));
        Assert.Equal(-3, dsu.Difference(2, 0));
        Assert.Null(dsu.Difference(0, 3));
        Assert.True(dsu.Unite(0, 2, 3));
        Assert.False(dsu.Unite(0, 2, 4));
        var random = new Random(452);
        for (var iteration = 0; iteration < 200; iteration++)
        {
            var n = 1 + random.Next(30);
            var hidden = Enumerable.Range(0, n).Select(_ => (long)random.Next(100)).ToArray();
            var d = new WeightedDsu(n);
            for (var step = 0; step < 60; step++)
            {
                var a = random.Next(n);
                var b = random.Next(n);
                var truth = hidden[b] - hidden[a];
                var known = d.Difference(a, b);
                if (known.HasValue) Assert.Equal(truth, known.Value);
                var lie = random.Next(4) == 0;
                Assert.Equal(!lie || !known.HasValue, d.Unite(a, b, lie ? truth + 1 : truth));
                if (lie && !known.HasValue) d = new WeightedDsu(n);
            }
        }
    }

    [Fact]
    public void ParityDetectsOddCycles()
    {
        var dsu = new ParityDsu(3);
        Assert.True(dsu.Unite(0, 1, true));
        Assert.True(dsu.Unite(1, 2, true));
        Assert.False(dsu.Different(0, 2));
        Assert.False(dsu.Unite(0, 2, true));
        Assert.True(dsu.Unite(0, 2, false));
        var random = new Random(453);
        for (var iteration = 0; iteration < 200; iteration++)
        {
            var n = 2 + random.Next(20);
            var colour = Enumerable.Range(0, n).Select(_ => random.Next(2)).ToArray();
            var d = new ParityDsu(n);
            for (var step = 0; step < 60; step++)
            {
                var a = random.Next(n);
                var b = random.Next(n);
                var truth = colour[a] != colour[b];
                var known = d.Different(a, b);
                if (known.HasValue) Assert.Equal(truth, known.Value);
                Assert.True(d.Unite(a, b, truth));
                if (known.HasValue) Assert.False(d.Unite(a, b, !truth));
            }
        }
    }
}
