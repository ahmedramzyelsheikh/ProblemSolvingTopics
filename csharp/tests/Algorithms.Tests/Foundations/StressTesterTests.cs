using ProblemSolving.Algorithms.Foundations;

namespace ProblemSolving.Algorithms.Tests.Foundations;

public class StressTesterTests
{
    private static long[] RandomArray(Random random, int iteration)
    {
        var maxLength = 1 + Math.Min(iteration / 20, 9);
        var a = new long[random.Next(1, maxLength + 1)];
        for (var i = 0; i < a.Length; i++) a[i] = random.Next(-10, 11);
        return a;
    }

    private static long KadaneWithZeroStart(long[] a)
    {
        long current = 0, best = 0;
        foreach (var x in a)
        {
            current = Math.Max(0, current + x);
            best = Math.Max(best, current);
        }
        return best;
    }

    [Fact]
    public void CorrectSolutionSurvivesRandomTests()
    {
        var found = StressTester.TryFindCounterexample<long[], long>(
            RandomArray, a => MaxSubarray.Kadane(a), a => MaxSubarray.Cubic(a), 2000, 7, out _);
        Assert.False(found);
    }

    [Fact]
    public void ClassicKadaneBugIsCaughtOnAllNegativeArray()
    {
        var found = StressTester.TryFindCounterexample<long[], long>(
            RandomArray, KadaneWithZeroStart, a => MaxSubarray.Cubic(a), 2000, 7, out var counterexample);
        Assert.True(found);
        Assert.NotNull(counterexample);
        Assert.All(counterexample, x => Assert.True(x < 0));
        Assert.NotEqual(MaxSubarray.Cubic(counterexample), KadaneWithZeroStart(counterexample));
    }
}
