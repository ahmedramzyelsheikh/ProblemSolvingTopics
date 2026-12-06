using ProblemSolving.Algorithms.Flows;

namespace ProblemSolving.Algorithms.Tests.Flows;

public class GeneralMatchingTests
{
    private static int Brute(int n, bool[,] edge)
    {
        var best = new int[1 << n];
        for (var mask = 1; mask < 1 << n; mask++)
        {
            var v = 0;
            while ((mask >> v & 1) == 0) v++;
            var rest = mask & ~(1 << v);
            best[mask] = best[rest];
            for (var u = v + 1; u < n; u++)
            {
                if ((rest >> u & 1) == 1 && edge[v, u]) best[mask] = Math.Max(best[mask], 1 + best[rest & ~(1 << u)]);
            }
        }
        return best[(1 << n) - 1];
    }

    [Fact]
    public void OddCycleWithATail()
    {
        IReadOnlyList<IReadOnlyList<int>> adjacency = [[1, 4], [0, 2], [1, 3, 5], [2, 4], [3, 0], [2]];
        Assert.Equal(3, GeneralMatching.Size(GeneralMatching.Solve(6, adjacency)));
    }

    [Fact]
    public void MatchesBitmaskDp()
    {
        var random = new Random(11701);
        for (var iteration = 0; iteration < 500; iteration++)
        {
            var n = 1 + random.Next(12);
            var edge = new bool[n, n];
            var lists = Enumerable.Range(0, n).Select(_ => new List<int>()).ToArray();
            var density = 1 + random.Next(4);
            for (var u = 0; u < n; u++)
            {
                for (var v = u + 1; v < n; v++)
                {
                    if (random.Next(5) >= density) continue;
                    edge[u, v] = edge[v, u] = true;
                    lists[u].Add(v);
                    lists[v].Add(u);
                }
            }
            var match = GeneralMatching.Solve(n, lists);
            for (var v = 0; v < n; v++)
            {
                if (match[v] < 0) continue;
                Assert.Equal(v, match[match[v]]);
                Assert.True(edge[v, match[v]]);
            }
            Assert.Equal(Brute(n, edge), GeneralMatching.Size(match));
        }
    }

    [Fact]
    public void AgreesWithHopcroftKarpOnBipartiteGraphs()
    {
        var random = new Random(11702);
        for (var iteration = 0; iteration < 50; iteration++)
        {
            int left = 1 + random.Next(60), right = 1 + random.Next(60);
            var bipartite = Enumerable.Range(0, left).Select(_ => new List<int>()).ToArray();
            var lists = Enumerable.Range(0, left + right).Select(_ => new List<int>()).ToArray();
            for (var i = random.Next(300); i > 0; i--)
            {
                int u = random.Next(left), v = random.Next(right);
                bipartite[u].Add(v);
                lists[u].Add(left + v);
                lists[left + v].Add(u);
            }
            Assert.Equal(BipartiteMatching.HopcroftKarp(left, right, bipartite).Size, GeneralMatching.Size(GeneralMatching.Solve(left + right, lists)));
        }
    }
}
