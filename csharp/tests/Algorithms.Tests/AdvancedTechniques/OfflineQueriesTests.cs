using ProblemSolving.Algorithms.AdvancedTechniques;

namespace ProblemSolving.Algorithms.Tests.AdvancedTechniques;

public class OfflineQueriesTests
{
    [Fact]
    public void DistinctValuesInRanges()
    {
        Assert.Equal([3, 2, 1, 2], OfflineQueries.DistinctInRanges([1, 2, 1, 3, 2], [(0, 4), (1, 2), (2, 2), (0, 2)]));
        var random = new Random(14001);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var n = 1 + random.Next(40);
            var a = Enumerable.Range(0, n).Select(_ => random.Next(8)).ToArray();
            var queries = Enumerable.Range(0, random.Next(30)).Select(_ =>
            {
                var l = random.Next(n);
                return (l, l + random.Next(n - l));
            }).ToList();
            var answer = OfflineQueries.DistinctInRanges(a, queries);
            for (var q = 0; q < queries.Count; q++) Assert.Equal(a[queries[q].Item1..(queries[q].Item2 + 1)].Distinct().Count(), answer[q]);
        }
    }

    [Fact]
    public void ConnectivityUnderAWeightLimit()
    {
        var random = new Random(14002);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var n = 1 + random.Next(10);
            var edges = Enumerable.Range(0, random.Next(20)).Select(_ => (random.Next(n), random.Next(n), (long)random.Next(10))).ToList();
            var queries = Enumerable.Range(0, random.Next(20)).Select(_ => (random.Next(n), random.Next(n), (long)random.Next(12) - 1)).ToList();
            var answer = OfflineQueries.ThresholdConnectivity(n, edges, queries);
            for (var q = 0; q < queries.Count; q++)
            {
                var (s, t, limit) = queries[q];
                var seen = new bool[n];
                seen[s] = true;
                var bfs = new Queue<int>([s]);
                while (bfs.Count > 0)
                {
                    var x = bfs.Dequeue();
                    foreach (var (u, v, w) in edges)
                    {
                        if (w > limit) continue;
                        var y = u == x ? v : v == x ? u : -1;
                        if (y < 0 || seen[y]) continue;
                        seen[y] = true;
                        bfs.Enqueue(y);
                    }
                }
                Assert.Equal(seen[t], answer[q]);
            }
        }
    }
}
