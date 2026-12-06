using ProblemSolving.Algorithms.Flows;

namespace ProblemSolving.Algorithms.Tests.Flows;

public class HungarianTests
{
    private static long[][] RandomMatrix(Random random, int n, int m, int low, int high) =>
        Enumerable.Range(0, n).Select(_ => Enumerable.Range(0, m).Select(_ => (long)random.Next(low, high + 1)).ToArray()).ToArray();

    [Fact]
    public void ClassicMatrix()
    {
        long[][] cost = [[9, 2, 7, 8], [6, 4, 3, 7], [5, 8, 1, 8], [7, 6, 9, 4]];
        var (total, assignment) = Hungarian.Solve(cost);
        Assert.Equal(13, total);
        Assert.Equal([1, 0, 2, 3], assignment);
        Assert.Equal(5, Hungarian.MaxWeight([[1, 2], [3, 4]]).Weight);
    }

    [Fact]
    public void MatchesBruteForceOnRectangularMatrices()
    {
        var random = new Random(11501);
        for (var iteration = 0; iteration < 400; iteration++)
        {
            var n = 1 + random.Next(6);
            var cost = RandomMatrix(random, n, n + random.Next(3), -20, 20);
            var (total, assignment) = Hungarian.Solve(cost);
            Assert.Equal(MinCostFlowTests.BruteAssignment(cost), total);
            Assert.Equal(n, assignment.Distinct().Count());
            Assert.Equal(total, Enumerable.Range(0, n).Sum(i => cost[i][assignment[i]]));
        }
    }

    [Fact]
    public void AgreesWithMinCostFlow()
    {
        var random = new Random(11502);
        for (var iteration = 0; iteration < 40; iteration++)
        {
            var n = 1 + random.Next(40);
            var cost = RandomMatrix(random, n, n, 0, 1_000_000);
            Assert.Equal(MinCostFlow.Assignment(cost), Hungarian.Solve(cost).Cost);
        }
    }
}
