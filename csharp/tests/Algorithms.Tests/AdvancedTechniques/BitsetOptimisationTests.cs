using ProblemSolving.Algorithms.AdvancedTechniques;

namespace ProblemSolving.Algorithms.Tests.AdvancedTechniques;

public class BitsetOptimisationTests
{
    [Fact]
    public void ShiftAcrossWordBoundaries()
    {
        var random = new Random(14301);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var bits = 1 + random.Next(300);
            var b = new DynamicBitset(bits);
            var naive = new bool[bits];
            for (var k = 0; k < 20; k++)
            {
                var i = random.Next(bits);
                b.Set(i);
                naive[i] = true;
            }
            var shift = random.Next(200);
            b.OrShiftLeft(shift);
            var expected = (bool[])naive.Clone();
            for (var i = 0; i + shift < bits; i++)
            {
                if (naive[i]) expected[i + shift] = true;
            }
            for (var i = 0; i < bits; i++) Assert.Equal(expected[i], b.Test(i));
            Assert.Equal(expected.Count(x => x), b.Count());
        }
    }

    [Fact]
    public void SubsetSums()
    {
        var sums = BitsetOptimisation.SubsetSums([3, 5, 9], 20);
        int[] expected = [0, 3, 5, 8, 9, 12, 14, 17];
        for (var s = 0; s <= 20; s++) Assert.Equal(expected.Contains(s), sums.Test(s));
        var random = new Random(14302);
        for (var iteration = 0; iteration < 200; iteration++)
        {
            var weights = Enumerable.Range(0, random.Next(10)).Select(_ => 1 + random.Next(40)).ToArray();
            var limit = random.Next(300);
            var dp = new bool[limit + 1];
            dp[0] = true;
            foreach (var w in weights)
            {
                for (var s = limit; s >= w; s--) dp[s] |= dp[s - w];
            }
            var fast = BitsetOptimisation.SubsetSums(weights, limit);
            for (var s = 0; s <= limit; s++) Assert.Equal(dp[s], fast.Test(s));
        }
    }

    [Fact]
    public void ReachabilityAndTriangles()
    {
        var random = new Random(14303);
        for (var iteration = 0; iteration < 200; iteration++)
        {
            var n = 1 + random.Next(80);
            var edges = new List<(int, int)>();
            for (var i = random.Next(200); i > 0; i--)
            {
                int u = random.Next(n), v = random.Next(n);
                if (u == v) continue;
                edges.Add((Math.Min(u, v), Math.Max(u, v)));
            }
            var counts = BitsetOptimisation.ReachableCounts(n, edges);
            for (var s = 0; s < n; s++)
            {
                var seen = new bool[n];
                seen[s] = true;
                for (var v = s; v < n; v++)
                {
                    if (!seen[v]) continue;
                    foreach (var (a, b) in edges)
                    {
                        if (a == v) seen[b] = true;
                    }
                }
                Assert.Equal(seen.Count(x => x), counts[s]);
            }
            var unique = edges.Distinct().ToList();
            var set = unique.ToHashSet();
            long triangles = 0;
            for (var a = 0; a < n; a++)
            {
                for (var b = a + 1; b < n; b++)
                {
                    if (!set.Contains((a, b))) continue;
                    for (var c = b + 1; c < n; c++)
                    {
                        if (set.Contains((a, c)) && set.Contains((b, c))) triangles++;
                    }
                }
            }
            Assert.Equal(triangles, BitsetOptimisation.CountTriangles(n, unique));
        }
    }
}
