using ProblemSolving.Algorithms.Mathematics;

namespace ProblemSolving.Algorithms.Tests.Mathematics;

public class ModMatrixTests
{
    private const long Mod = 1_000_000_007;

    [Fact]
    public void FibonacciAndLinearRecurrences()
    {
        long a = 0;
        long b = 1;
        for (var n = 0; n <= 90; n++)
        {
            Assert.Equal(a % Mod, ModMatrix.Fibonacci(n, Mod));
            (a, b) = (b, (a + b) % Mod);
        }
        Assert.Equal(209_783_453, ModMatrix.Fibonacci(1_000_000_000_000_000_000L, Mod));
        var t = new List<long> { 0, 1, 1 };
        for (var n = 3; n <= 40; n++) t.Add(t[n - 1] + t[n - 2] + t[n - 3]);
        for (var n = 0; n <= 40; n++) Assert.Equal(t[n] % Mod, ModMatrix.LinearRecurrence([1, 1, 1], [0, 1, 1], n, Mod));
        var dice = new List<long> { 1 };
        for (var n = 1; n <= 30; n++)
        {
            long ways = 0;
            for (var face = 1; face <= 6 && face <= n; face++) ways += dice[n - face];
            dice.Add(ways % Mod);
        }
        for (var n = 6; n <= 30; n++)
            Assert.Equal(dice[n], ModMatrix.LinearRecurrence([1, 1, 1, 1, 1, 1], dice.Take(6).ToArray(), n, Mod));
        Assert.Throws<ArgumentException>(() => ModMatrix.LinearRecurrence([1], [1, 2], 5, Mod));
    }

    [Fact]
    public void CountWalksMatchesStepByStep()
    {
        int[][] cycle = [[0, 1, 0, 1], [1, 0, 1, 0], [0, 1, 0, 1], [1, 0, 1, 0]];
        Assert.Equal(2, ModMatrix.CountWalks(cycle, 0, 0, 2, Mod));
        Assert.Equal(0, ModMatrix.CountWalks(cycle, 0, 1, 2, Mod));
        var random = new Random(171);
        for (var iteration = 0; iteration < 50; iteration++)
        {
            var n = 1 + random.Next(5);
            var adjacency = new int[n][];
            for (var i = 0; i < n; i++)
            {
                adjacency[i] = new int[n];
                for (var j = 0; j < n; j++) adjacency[i][j] = random.Next(2);
            }
            var length = random.Next(8);
            var ways = new long[n];
            ways[0] = 1;
            for (var step = 0; step < length; step++)
            {
                var next = new long[n];
                for (var u = 0; u < n; u++)
                    for (var v = 0; v < n; v++) next[v] += ways[u] * adjacency[u][v];
                ways = next;
            }
            for (var v = 0; v < n; v++) Assert.Equal(ways[v], ModMatrix.CountWalks(adjacency, 0, v, length, Mod));
        }
    }
}
