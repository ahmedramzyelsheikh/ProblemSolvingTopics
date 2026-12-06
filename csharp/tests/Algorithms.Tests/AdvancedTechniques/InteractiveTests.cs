using ProblemSolving.Algorithms.AdvancedTechniques;

namespace ProblemSolving.Algorithms.Tests.AdvancedTechniques;

public class InteractiveTests
{
    [Fact]
    public void GuessNumberWithinBudget()
    {
        var random = new Random(14501);
        for (var iteration = 0; iteration < 1000; iteration++)
        {
            var n = 1 + random.NextInt64(1_000_000_000_000L);
            var hidden = 1 + random.NextInt64(n);
            var questions = 0;
            var found = Interactive.GuessNumber(n, x =>
            {
                questions++;
                return hidden < x ? -1 : hidden == x ? 0 : 1;
            });
            Assert.Equal(hidden, found);
            var budget = 1;
            for (long p = 1; p * 2 <= n; p *= 2) budget++;
            Assert.True(questions <= budget);
        }
    }

    [Fact]
    public void LocalMinimumWithFewQuestions()
    {
        var random = new Random(14502);
        for (var iteration = 0; iteration < 500; iteration++)
        {
            var n = 1 + random.Next(2000);
            var values = Enumerable.Range(1, n).OrderBy(_ => random.Next()).ToArray();
            var a = new int[n + 2];
            a[0] = a[n + 1] = n + 1;
            Array.Copy(values, 0, a, 1, n);
            var questions = 0;
            var i = Interactive.FindLocalMinimum(n, index =>
            {
                questions++;
                return a[index];
            });
            Assert.InRange(i, 1, n);
            Assert.True(a[i] < a[i - 1] && a[i] < a[i + 1]);
            Assert.True(questions <= 24);
        }
    }

    [Fact]
    public void MinAndMaxWithFewComparisons()
    {
        var random = new Random(14503);
        for (var iteration = 0; iteration < 500; iteration++)
        {
            var n = 1 + random.Next(100);
            var a = Enumerable.Range(0, n).Select(_ => random.Next(1000)).ToArray();
            var comparisons = 0;
            var (lowest, highest) = Interactive.MinAndMax(n, (i, j) =>
            {
                comparisons++;
                return a[i] < a[j];
            });
            Assert.Equal(a.Min(), a[lowest]);
            Assert.Equal(a.Max(), a[highest]);
            Assert.True(comparisons <= (3 * n + 1) / 2 - 2 + (n == 1 ? 2 : 0));
        }
    }
}
