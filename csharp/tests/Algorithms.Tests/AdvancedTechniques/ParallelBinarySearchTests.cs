using ProblemSolving.Algorithms.AdvancedTechniques;

namespace ProblemSolving.Algorithms.Tests.AdvancedTechniques;

public class ParallelBinarySearchTests
{
    [Fact]
    public void MatchesSimulation()
    {
        Assert.Equal([2, 3, -1], ParallelBinarySearch.EarliestCompletion(4, [0, 1, 0, 1], [(0, 1, 2), (2, 3, 1), (0, 3, 5)], [3, 9, 100]));
        var random = new Random(14201);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var m = 1 + random.Next(12);
            var q = 1 + random.Next(5);
            var owner = Enumerable.Range(0, m).Select(_ => random.Next(q)).ToArray();
            var updates = Enumerable.Range(0, random.Next(15)).Select(_ =>
            {
                var l = random.Next(m);
                return (l, l + random.Next(m - l), (long)random.Next(5));
            }).ToList();
            var need = Enumerable.Range(0, q).Select(_ => 1L + random.Next(25)).ToArray();
            var expected = Enumerable.Repeat(-1, q).ToArray();
            var value = new long[m];
            for (var t = 0; t < updates.Count; t++)
            {
                var (l, r, x) = updates[t];
                for (var p = l; p <= r; p++) value[p] += x;
                for (var i = 0; i < q; i++)
                {
                    if (expected[i] >= 0) continue;
                    if (Enumerable.Range(0, m).Where(p => owner[p] == i).Sum(p => value[p]) >= need[i]) expected[i] = t + 1;
                }
            }
            Assert.Equal(expected, ParallelBinarySearch.EarliestCompletion(m, owner, updates, need));
        }
    }
}
