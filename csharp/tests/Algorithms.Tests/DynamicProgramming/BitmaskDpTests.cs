using ProblemSolving.Algorithms.DynamicProgramming;

namespace ProblemSolving.Algorithms.Tests.DynamicProgramming;

public class BitmaskDpTests
{
    private static IEnumerable<int[]> Permutations(int n)
    {
        var p = Enumerable.Range(0, n).ToArray();
        while (true)
        {
            yield return (int[])p.Clone();
            var i = n - 2;
            while (i >= 0 && p[i] >= p[i + 1]) i--;
            if (i < 0) yield break;
            var j = n - 1;
            while (p[j] <= p[i]) j--;
            (p[i], p[j]) = (p[j], p[i]);
            Array.Reverse(p, i + 1, n - i - 1);
        }
    }

    [Fact]
    public void MatchesPermutationSearch()
    {
        Assert.Equal(80, BitmaskDp.TspMinCycle([[0, 10, 15, 20], [10, 0, 35, 25], [15, 35, 0, 30], [20, 25, 30, 0]]));
        Assert.Equal(1, BitmaskDp.CountHamiltonianPaths([[1, 2], [3], [1, 3], []], 1_000_000_007));
        Assert.Equal(2, BitmaskDp.MinRides([2, 3, 3, 5, 6], 10));
        Assert.Equal(9, BitmaskDp.MinAssignment([[9, 2, 7], [6, 4, 3], [5, 8, 1]]));
        var random = new Random(1001);
        for (var iteration = 0; iteration < 150; iteration++)
        {
            var n = 1 + random.Next(7);
            var dist = Enumerable.Range(0, n).Select(i => Enumerable.Range(0, n).Select(j => i == j ? 0L : random.Next(5) == 0 ? -1L : random.Next(20)).ToArray()).ToArray();
            var outgoing = Enumerable.Range(0, n).Select(i => Enumerable.Range(0, n).Where(j => j != i && random.Next(2) == 0).ToList()).ToArray();
            var cost = Enumerable.Range(0, n).Select(_ => Enumerable.Range(0, n).Select(_ => (long)random.Next(30)).ToArray()).ToArray();
            var capacity = 5 + random.Next(10);
            var weights = Enumerable.Range(0, n).Select(_ => 1 + random.Next(capacity)).ToArray();
            var bestCycle = long.MaxValue;
            long paths = 0;
            var assignment = long.MaxValue;
            var rides = int.MaxValue;
            foreach (var perm in Permutations(n))
            {
                assignment = Math.Min(assignment, Enumerable.Range(0, n).Sum(i => cost[i][perm[i]]));
                int count = 1, load = 0;
                foreach (var p in perm)
                {
                    if (load + weights[p] > capacity)
                    {
                        count++;
                        load = 0;
                    }
                    load += weights[p];
                }
                rides = Math.Min(rides, count);
                if (perm[0] != 0) continue;
                var ok = true;
                long length = 0;
                for (var i = 0; i < n && ok; i++)
                {
                    var d = dist[perm[i]][perm[(i + 1) % n]];
                    if (d < 0) ok = false;
                    else length += d;
                }
                if (ok) bestCycle = Math.Min(bestCycle, n == 1 ? 0 : length);
                if (perm[n - 1] == n - 1 && Enumerable.Range(0, n - 1).All(i => outgoing[perm[i]].Contains(perm[i + 1]))) paths++;
            }
            Assert.Equal(bestCycle == long.MaxValue ? -1 : bestCycle, BitmaskDp.TspMinCycle(dist));
            Assert.Equal(paths, BitmaskDp.CountHamiltonianPaths(outgoing, 1_000_000_007));
            Assert.Equal(assignment, BitmaskDp.MinAssignment(cost));
            Assert.Equal(rides, BitmaskDp.MinRides(weights, capacity));
        }
    }
}
