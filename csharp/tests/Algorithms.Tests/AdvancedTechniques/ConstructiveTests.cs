using ProblemSolving.Algorithms.AdvancedTechniques;

namespace ProblemSolving.Algorithms.Tests.AdvancedTechniques;

public class ConstructiveTests
{
    private static long Inversions(IReadOnlyList<int> p)
    {
        long count = 0;
        for (var i = 0; i < p.Count; i++)
        {
            for (var j = i + 1; j < p.Count; j++)
            {
                if (p[i] > p[j]) count++;
            }
        }
        return count;
    }

    private static bool Graphic(IEnumerable<int> degrees)
    {
        var d = degrees.OrderByDescending(x => x).ToArray();
        if (d.Sum() % 2 != 0) return false;
        long prefix = 0;
        for (var k = 1; k <= d.Length; k++)
        {
            prefix += d[k - 1];
            long right = d.Skip(k).Sum(x => (long)Math.Min(x, k));
            if (prefix > (long)k * (k - 1) + right) return false;
        }
        return true;
    }

    [Fact]
    public void PermutationsWithKInversions()
    {
        Assert.Equal([4, 2, 1, 3], Constructive.PermutationWithInversions(4, 4));
        for (var n = 1; n <= 8; n++)
        {
            for (long k = 0; k <= (long)n * (n - 1) / 2; k++)
            {
                var p = Constructive.PermutationWithInversions(n, k);
                Assert.Equal(k, Inversions(p));
                Assert.Equal(Enumerable.Range(1, n), p.Order());
            }
        }
    }

    [Fact]
    public void HavelHakimiMatchesErdosGallai()
    {
        Assert.Null(Constructive.HavelHakimi([3, 3, 1, 1]));
        var random = new Random(14601);
        for (var iteration = 0; iteration < 2000; iteration++)
        {
            var n = 1 + random.Next(8);
            var d = Enumerable.Range(0, n).Select(_ => random.Next(n)).ToArray();
            var edges = Constructive.HavelHakimi(d);
            Assert.Equal(Graphic(d), edges is not null);
            if (edges is null) continue;
            var degree = new int[n];
            var seen = new HashSet<(int, int)>();
            foreach (var (u, v) in edges)
            {
                Assert.NotEqual(u, v);
                Assert.True(seen.Add((Math.Min(u, v), Math.Max(u, v))));
                degree[u]++;
                degree[v]++;
            }
            Assert.Equal(d, degree);
        }
    }

    [Fact]
    public void NoEqualNeighbours()
    {
        var random = new Random(14602);
        for (var iteration = 0; iteration < 1000; iteration++)
        {
            var distinct = 1 + random.Next(4);
            var a = Enumerable.Range(0, random.Next(15)).Select(_ => random.Next(distinct)).ToArray();
            var highest = a.Length == 0 ? 0 : a.GroupBy(x => x).Max(g => g.Count());
            var result = Constructive.RearrangeNoAdjacentEqual(a);
            if (highest > (a.Length + 1) / 2)
            {
                Assert.Empty(result);
                continue;
            }
            Assert.Equal(a.Order(), result.Order());
            for (var i = 0; i + 1 < result.Count; i++) Assert.NotEqual(result[i], result[i + 1]);
        }
    }
}
