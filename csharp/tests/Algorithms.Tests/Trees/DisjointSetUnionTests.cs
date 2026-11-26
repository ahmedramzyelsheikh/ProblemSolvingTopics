using ProblemSolving.Algorithms.Trees;

namespace ProblemSolving.Algorithms.Tests.Trees;

public class DisjointSetUnionTests
{
    [Fact]
    public void MatchesLabellingBruteForce()
    {
        var dsu = new DisjointSetUnion(5);
        Assert.Equal(5, dsu.Components);
        Assert.True(dsu.Unite(0, 1));
        Assert.True(dsu.Unite(3, 4));
        Assert.False(dsu.Unite(1, 0));
        Assert.True(dsu.Same(3, 4));
        Assert.False(dsu.Same(0, 3));
        Assert.Equal(2, dsu.Size(1));
        Assert.Equal(3, dsu.Components);
        var random = new Random(441);
        for (var iteration = 0; iteration < 100; iteration++)
        {
            var n = 1 + random.Next(60);
            var d = new DisjointSetUnion(n);
            var label = Enumerable.Range(0, n).ToArray();
            for (var step = 0; step < 200; step++)
            {
                var a = random.Next(n);
                var b = random.Next(n);
                var la = label[a];
                var lb = label[b];
                if (random.Next(2) == 0)
                {
                    Assert.Equal(la != lb, d.Unite(a, b));
                    for (var i = 0; i < n; i++)
                        if (label[i] == lb) label[i] = la;
                }
                else
                {
                    Assert.Equal(la == lb, d.Same(a, b));
                    Assert.Equal(label.Count(l => l == la), d.Size(a));
                }
            }
            Assert.Equal(label.Distinct().Count(), d.Components);
        }
        var chain = new DisjointSetUnion(1_000_000);
        for (var i = 1; i < 1_000_000; i++) chain.Unite(i - 1, i);
        Assert.Equal(1_000_000, chain.Size(0));
        Assert.Equal(1, chain.Components);
    }
}
