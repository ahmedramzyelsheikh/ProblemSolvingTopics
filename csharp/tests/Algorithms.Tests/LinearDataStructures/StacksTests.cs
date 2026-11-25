using ProblemSolving.Algorithms.LinearDataStructures;

namespace ProblemSolving.Algorithms.Tests.LinearDataStructures;

public class StacksTests
{
    [Fact]
    public void BalancedBrackets()
    {
        Assert.True(Stacks.BalancedBrackets(""));
        Assert.True(Stacks.BalancedBrackets("([]{()})"));
        Assert.True(Stacks.BalancedBrackets("a(b)c"));
        Assert.False(Stacks.BalancedBrackets("(]"));
        Assert.False(Stacks.BalancedBrackets("(()"));
        Assert.False(Stacks.BalancedBrackets("())("));
    }

    [Fact]
    public void NextGreaterElement()
    {
        Assert.Equal([3L, 2, 3, -1, -1], Stacks.NextGreaterIndex([2, 1, 2, 4, 3]));
        var random = new Random(72);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var a = Enumerable.Range(0, random.Next(20)).Select(_ => (long)random.Next(10)).ToArray();
            var expected = a.Select((x, i) => (long)Enumerable.Range(i + 1, a.Length - i - 1).Where(j => a[j] > x).DefaultIfEmpty(-1).First()).ToArray();
            Assert.Equal(expected, Stacks.NextGreaterIndex(a));
        }
    }

    [Fact]
    public void LargestRectangleInAHistogram()
    {
        Assert.Equal(10, Stacks.LargestRectangle([2, 1, 5, 6, 2, 3]));
        Assert.Equal(0, Stacks.LargestRectangle([]));
        Assert.Equal(9, Stacks.LargestRectangle([3, 3, 3]));
        var random = new Random(73);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var h = Enumerable.Range(0, random.Next(15)).Select(_ => (long)random.Next(8)).ToArray();
            long expected = 0;
            for (var l = 0; l < h.Length; l++)
            {
                var low = h[l];
                for (var r = l; r < h.Length; r++)
                {
                    low = Math.Min(low, h[r]);
                    expected = Math.Max(expected, low * (r - l + 1));
                }
            }
            Assert.Equal(expected, Stacks.LargestRectangle(h));
        }
    }

    [Fact]
    public void SumOfSubarrayMinimums()
    {
        Assert.Equal(17, Stacks.SumOfSubarrayMinimums([3, 1, 2, 4]));
        var random = new Random(74);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var a = Enumerable.Range(0, random.Next(15)).Select(_ => (long)random.Next(5)).ToArray();
            long expected = 0;
            for (var l = 0; l < a.Length; l++)
            {
                var low = a[l];
                for (var r = l; r < a.Length; r++)
                {
                    low = Math.Min(low, a[r]);
                    expected += low;
                }
            }
            Assert.Equal(expected, Stacks.SumOfSubarrayMinimums(a));
        }
    }

    [Fact]
    public void ExpressionEvaluation()
    {
        Assert.Equal(9, Stacks.EvaluateRpn(["2", "1", "+", "3", "*"]));
        Assert.Equal(6, Stacks.EvaluateRpn(["4", "13", "5", "/", "+"]));
        Assert.Equal(-3, Stacks.EvaluateRpn(["-7", "2", "/"]));
        Assert.Throws<ArgumentException>(() => Stacks.EvaluateRpn(["1", "+"]));
        Assert.Throws<DivideByZeroException>(() => Stacks.EvaluateRpn(["1", "0", "/"]));
        Assert.Equal(["3", "4", "2", "*", "+"], Stacks.ToPostfix("3 + 4 * 2"));
        Assert.Equal(["1", "2", "+", "3", "4", "-", "*"], Stacks.ToPostfix("(1 + 2) * (3 - 4)"));
        Assert.Equal(3, Stacks.EvaluateInfix("10 - 4 - 3"));
        Assert.Equal(8, Stacks.EvaluateInfix("2 * (3 + 4) - 18 / 3"));
        Assert.Equal(42, Stacks.EvaluateInfix("((42))"));
        Assert.Throws<FormatException>(() => Stacks.ToPostfix("(1 + 2"));
        Assert.Throws<FormatException>(() => Stacks.ToPostfix("1 + * 2"));
        Assert.Throws<FormatException>(() => Stacks.ToPostfix("1 2"));
    }

    [Fact]
    public void MinStackTracksTheMinimum()
    {
        var s = new MinStack();
        Assert.Throws<InvalidOperationException>(() => s.Min);
        var random = new Random(75);
        var reference = new List<long>();
        for (var step = 0; step < 5000; step++)
        {
            if (reference.Count == 0 || random.Next(3) > 0)
            {
                long v = random.Next(100);
                s.Push(v);
                reference.Add(v);
            }
            else
            {
                Assert.Equal(reference[^1], s.Pop());
                reference.RemoveAt(reference.Count - 1);
            }
            if (reference.Count > 0) Assert.Equal(reference.Min(), s.Min);
        }
    }
}
