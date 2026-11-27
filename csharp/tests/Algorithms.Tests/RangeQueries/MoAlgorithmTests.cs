using ProblemSolving.Algorithms.RangeQueries;

namespace ProblemSolving.Algorithms.Tests.RangeQueries;

public class MoAlgorithmTests
{
    [Fact]
    public void DistinctValuesInRanges()
    {
        int[] a = [1, 2, 1, 3, 2, 2, 5];
        Assert.Equal([2, 3, 1, 0], MoAlgorithm.DistinctInRanges(a, [(0, 3), (1, 6), (6, 7), (2, 2)]));
        Assert.Throws<ArgumentOutOfRangeException>(() => MoAlgorithm.DistinctInRanges(a, [(3, 8)]));
        var random = new Random(721);
        for (var iteration = 0; iteration < 100; iteration++)
        {
            var n = 1 + random.Next(60);
            var v = Enumerable.Range(0, n).Select(_ => random.Next(10) * 1000 - 3000).ToArray();
            var queries = new List<(int Left, int Right)>();
            for (var q = 0; q < 80; q++)
            {
                var l = random.Next(n + 1);
                queries.Add((l, l + random.Next(n - l + 1)));
            }
            var got = MoAlgorithm.DistinctInRanges(v, queries);
            for (var q = 0; q < queries.Count; q++) Assert.Equal(v[queries[q].Left..queries[q].Right].Distinct().Count(), got[q]);
        }
    }

    [Fact]
    public void DistinctValuesWithUpdates()
    {
        var random = new Random(722);
        for (var iteration = 0; iteration < 100; iteration++)
        {
            var n = 1 + random.Next(40);
            var v = Enumerable.Range(0, n).Select(_ => random.Next(8)).ToArray();
            var current = (int[])v.Clone();
            var operations = new List<MoOperation>();
            var expected = new List<int>();
            for (var step = 0; step < 100; step++)
            {
                if (random.Next(3) == 0)
                {
                    var p = random.Next(n);
                    var value = random.Next(12);
                    operations.Add(new MoOperation(true, p, value));
                    current[p] = value;
                }
                else
                {
                    var l = random.Next(n + 1);
                    var r = l + random.Next(n - l + 1);
                    operations.Add(new MoOperation(false, l, r));
                    expected.Add(current[l..r].Distinct().Count());
                }
            }
            Assert.Equal(expected, MoAlgorithm.DistinctWithUpdates(v, operations));
        }
    }
}
