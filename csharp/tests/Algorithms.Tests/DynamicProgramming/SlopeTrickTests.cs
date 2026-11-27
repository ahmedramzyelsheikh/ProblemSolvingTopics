using ProblemSolving.Algorithms.DynamicProgramming;

namespace ProblemSolving.Algorithms.Tests.DynamicProgramming;

public class SlopeTrickTests
{
    [Fact]
    public void FunctionsMatchAnExplicitTable()
    {
        const long low = -300, high = 300;
        int Index(long x) => (int)(x - low);
        var random = new Random(1107);
        for (var iteration = 0; iteration < 150; iteration++)
        {
            var f = new SlopeTrick();
            var table = new long[high - low + 1];
            long At(long x)
            {
                if (x < low) return table[0] + (table[0] - table[1]) * (low - x);
                if (x > high) return table[^1] + (table[^1] - table[^2]) * (x - high);
                return table[Index(x)];
            }
            for (var step = 0; step < 40; step++)
            {
                long a = random.Next(21) - 10;
                var next = (long[])table.Clone();
                switch (random.Next(7))
                {
                    case 0:
                        f.AddXMinusA(a);
                        for (var x = low; x <= high; x++) next[Index(x)] += Math.Max(0, x - a);
                        break;
                    case 1:
                        f.AddAMinusX(a);
                        for (var x = low; x <= high; x++) next[Index(x)] += Math.Max(0, a - x);
                        break;
                    case 2:
                        f.AddAbs(a);
                        for (var x = low; x <= high; x++) next[Index(x)] += Math.Abs(x - a);
                        break;
                    case 3:
                    {
                        f.ClearRight();
                        var running = long.MaxValue;
                        for (var x = low; x <= high; x++) next[Index(x)] = running = Math.Min(running, table[Index(x)]);
                        break;
                    }
                    case 4:
                    {
                        f.ClearLeft();
                        var running = long.MaxValue;
                        for (var x = high; x >= low; x--) next[Index(x)] = running = Math.Min(running, table[Index(x)]);
                        break;
                    }
                    case 5:
                    {
                        long d = random.Next(5) - 2;
                        f.Shift(d);
                        for (var x = low; x <= high; x++) next[Index(x)] = At(x - d);
                        break;
                    }
                    default:
                        f.AddConstant(a);
                        for (var i = 0; i < next.Length; i++) next[i] += a;
                        break;
                }
                table = next;
                for (long x = -40; x <= 40; x += 3) Assert.Equal(table[Index(x)], f.Evaluate(x));
                Assert.Equal(table.Min(), f.MinValue);
            }
        }
    }

    [Fact]
    public void MonotoneSequencesWithMinimumChange()
    {
        Assert.Equal(2, SlopeTrick.MinCostNonDecreasing([3, 1, 2]));
        Assert.Equal(9, SlopeTrick.MinCostStrictlyIncreasing([2, 1, 5, 11, 5, 9, 11]));
        Assert.Equal(12, SlopeTrick.MinCostStrictlyIncreasing([5, 4, 3, 2, 1]));
        var random = new Random(1108);
        for (var iteration = 0; iteration < 200; iteration++)
        {
            var n = 1 + random.Next(12);
            var a = Enumerable.Range(0, n).Select(_ => (long)random.Next(15)).ToArray();
            var values = a.Distinct().Order().ToArray();
            var best = new long[values.Length];
            foreach (var x in a)
            {
                var running = long.MaxValue;
                for (var j = 0; j < values.Length; j++)
                {
                    running = Math.Min(running, best[j]);
                    best[j] = running + Math.Abs(x - values[j]);
                }
            }
            Assert.Equal(best.Min(), SlopeTrick.MinCostNonDecreasing(a));
        }
    }
}
