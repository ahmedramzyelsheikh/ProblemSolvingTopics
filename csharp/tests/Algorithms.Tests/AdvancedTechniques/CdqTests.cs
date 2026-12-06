using ProblemSolving.Algorithms.AdvancedTechniques;

namespace ProblemSolving.Algorithms.Tests.AdvancedTechniques;

public class CdqTests
{
    [Fact]
    public void DominanceMatchesAllPairs()
    {
        Assert.Equal([0, 2, 1, 2], Cdq.CountDominated([(1, 1, 1), (2, 2, 2), (1, 3, 1), (2, 2, 2)]));
        Assert.Empty(Cdq.CountDominated([]));
        var random = new Random(14101);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var range = 1 + random.Next(6);
            var points = Enumerable.Range(0, 1 + random.Next(60)).Select(_ => ((long)random.Next(range), (long)random.Next(range), (long)random.Next(range))).ToList();
            var result = Cdq.CountDominated(points);
            for (var i = 0; i < points.Count; i++)
            {
                var p = points[i];
                var expected = points.Where((q, j) => j != i && q.Item1 <= p.Item1 && q.Item2 <= p.Item2 && q.Item3 <= p.Item3).LongCount();
                Assert.Equal(expected, result[i]);
            }
        }
    }
}
