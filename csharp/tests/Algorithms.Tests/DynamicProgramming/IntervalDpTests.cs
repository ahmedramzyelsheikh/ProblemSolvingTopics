using ProblemSolving.Algorithms.DynamicProgramming;

namespace ProblemSolving.Algorithms.Tests.DynamicProgramming;

public class IntervalDpTests
{
    private static long MergeBrute(List<long> piles)
    {
        if (piles.Count <= 1) return 0;
        var best = long.MaxValue;
        for (var i = 0; i + 1 < piles.Count; i++)
        {
            var next = new List<long>(piles);
            next[i] += next[i + 1];
            next.RemoveAt(i + 1);
            best = Math.Min(best, piles[i] + piles[i + 1] + MergeBrute(next));
        }
        return best;
    }

    [Fact]
    public void IntervalResultsMatchBruteForce()
    {
        Assert.Equal((4500L, "((A1A2)A3)"), IntervalDp.MatrixChain([10, 30, 5, 60]));
        Assert.Equal(18, IntervalDp.MergePiles([4, 1, 1, 4]));
        Assert.Equal(8, IntervalDp.RemovalGame([4, 5, 1, 3]));
        var random = new Random(906);
        for (var iteration = 0; iteration < 200; iteration++)
        {
            var n = 1 + random.Next(7);
            var a = Enumerable.Range(0, n).Select(_ => 1L + random.Next(9)).ToList();
            Assert.Equal(MergeBrute(a), IntervalDp.MergePiles(a));
            long Diff(int l, int r) => l > r ? 0 : Math.Max(a[l] - Diff(l + 1, r), a[r] - Diff(l, r - 1));
            Assert.Equal((a.Sum() + Diff(0, n - 1)) / 2, IntervalDp.RemovalGame(a));
            var dims = Enumerable.Range(0, n + 1).Select(_ => 1L + random.Next(9)).ToArray();
            long Chain(int i, int j)
            {
                if (i == j) return 0;
                var best = long.MaxValue;
                for (var k = i; k < j; k++) best = Math.Min(best, Chain(i, k) + Chain(k + 1, j) + dims[i] * dims[k + 1] * dims[j + 1]);
                return best;
            }
            var (cost, order) = IntervalDp.MatrixChain(dims);
            Assert.Equal(Chain(0, n - 1), cost);
            Assert.Equal(n, order.Count(ch => ch == 'A'));
        }
    }
}
