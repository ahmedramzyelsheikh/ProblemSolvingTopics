using ProblemSolving.Algorithms.Flows;

namespace ProblemSolving.Algorithms.Tests.Flows;

public class BipartiteMatchingTests
{
    private static int BruteMatching(int left, int right, IReadOnlyList<IReadOnlyList<int>> adjacency)
    {
        var best = new int[1 << right];
        for (var u = 0; u < left; u++)
        {
            var next = (int[])best.Clone();
            for (var mask = 0; mask < 1 << right; mask++)
            {
                foreach (var v in adjacency[u])
                {
                    if ((mask >> v & 1) == 0) next[mask | 1 << v] = Math.Max(next[mask | 1 << v], best[mask] + 1);
                }
            }
            best = next;
        }
        return best.Max();
    }

    private static void CheckMatching(IReadOnlyList<IReadOnlyList<int>> adjacency, BipartiteMatching m)
    {
        var count = 0;
        for (var u = 0; u < m.MatchLeft.Length; u++)
        {
            var v = m.MatchLeft[u];
            if (v < 0) continue;
            count++;
            Assert.Contains(v, adjacency[u]);
            Assert.Equal(u, m.MatchRight[v]);
        }
        Assert.Equal(m.Size, count);
    }

    [Fact]
    public void MaximumMatchingsAndKoenigCover()
    {
        var random = new Random(11401);
        for (var iteration = 0; iteration < 400; iteration++)
        {
            int left = random.Next(8), right = random.Next(8);
            IReadOnlyList<IReadOnlyList<int>> adjacency = Enumerable.Range(0, left)
                .Select(_ => (IReadOnlyList<int>)Enumerable.Range(0, right).Where(_ => random.Next(3) == 0).ToList()).ToList();
            var expected = BruteMatching(left, right, adjacency);
            var a = BipartiteMatching.Kuhn(left, right, adjacency);
            var b = BipartiteMatching.HopcroftKarp(left, right, adjacency);
            Assert.Equal(expected, a.Size);
            Assert.Equal(expected, b.Size);
            CheckMatching(adjacency, a);
            CheckMatching(adjacency, b);
            var (coverLeft, coverRight) = b.MinimumVertexCover(adjacency);
            Assert.Equal(expected, coverLeft.Count + coverRight.Count);
            for (var u = 0; u < left; u++)
            {
                foreach (var v in adjacency[u]) Assert.True(coverLeft.Contains(u) || coverRight.Contains(v));
            }
        }
    }

    [Fact]
    public void HopcroftKarpAgreesWithKuhnOnLargerGraphs()
    {
        var random = new Random(11402);
        for (var iteration = 0; iteration < 30; iteration++)
        {
            int left = 1 + random.Next(300), right = 1 + random.Next(300);
            var lists = Enumerable.Range(0, left).Select(_ => new List<int>()).ToArray();
            for (var i = random.Next(2000); i > 0; i--) lists[random.Next(left)].Add(random.Next(right));
            IReadOnlyList<IReadOnlyList<int>> adjacency = lists;
            Assert.Equal(BipartiteMatching.Kuhn(left, right, adjacency).Size, BipartiteMatching.HopcroftKarp(left, right, adjacency).Size);
        }
    }
}
