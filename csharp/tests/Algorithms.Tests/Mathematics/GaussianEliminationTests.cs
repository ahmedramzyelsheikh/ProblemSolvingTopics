using ProblemSolving.Algorithms.Mathematics;

namespace ProblemSolving.Algorithms.Tests.Mathematics;

public class GaussianEliminationTests
{
    [Fact]
    public void ModularSystemsMatchEnumeration()
    {
        var unique = GaussianElimination.SolveModSystem([[1, 1], [1, 6]], [3, 1], 7);
        Assert.Equal(SolutionKind.Unique, unique.Kind);
        Assert.Equal([2L, 1L], unique.Solution);
        Assert.Equal(SolutionKind.None, GaussianElimination.SolveModSystem([[1, 1], [2, 2]], [1, 3], 7).Kind);
        var infinite = GaussianElimination.SolveModSystem([[1, 1], [2, 2]], [1, 2], 7);
        Assert.Equal(SolutionKind.Infinite, infinite.Kind);
        Assert.Equal(1, infinite.Rank);
        var random = new Random(181);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var rows = 1 + random.Next(3);
            var cols = 1 + random.Next(3);
            var a = new long[rows][];
            for (var r = 0; r < rows; r++) a[r] = Enumerable.Range(0, cols).Select(_ => (long)random.Next(5)).ToArray();
            var b = Enumerable.Range(0, rows).Select(_ => (long)random.Next(5)).ToArray();
            long solutions = 0;
            var total = (int)Math.Pow(5, cols);
            for (var code = 0; code < total; code++)
            {
                var x = new long[cols];
                var rest = code;
                for (var c = 0; c < cols; c++)
                {
                    x[c] = rest % 5;
                    rest /= 5;
                }
                if (Satisfies(a, b, x)) solutions++;
            }
            var result = GaussianElimination.SolveModSystem(a, b, 5);
            var expected = solutions == 0 ? SolutionKind.None : solutions == 1 ? SolutionKind.Unique : SolutionKind.Infinite;
            Assert.Equal(expected, result.Kind);
            if (solutions == 0) continue;
            Assert.Equal(solutions, (long)Math.Pow(5, cols - result.Rank));
            Assert.True(Satisfies(a, b, result.Solution));
        }
    }

    [Fact]
    public void RealSystemWithPartialPivoting()
    {
        var x = GaussianElimination.SolveRealSystem([[2, 1, -1], [-3, -1, 2], [-2, 1, 2]], [8, -11, -3]);
        Assert.Equal(2, x[0], 9);
        Assert.Equal(3, x[1], 9);
        Assert.Equal(-1, x[2], 9);
        Assert.Throws<InvalidOperationException>(() => GaussianElimination.SolveRealSystem([[1, 2], [2, 4]], [1, 2]));
    }

    [Fact]
    public void XorBasisMatchesSubsetEnumeration()
    {
        var basis = new XorBasis();
        Assert.True(basis.Insert(5));
        Assert.True(basis.Insert(3));
        Assert.False(basis.Insert(6));
        Assert.Equal(2, basis.Size);
        Assert.Equal(6UL, basis.MaxXor());
        Assert.True(basis.Contains(0));
        Assert.True(basis.Contains(6));
        Assert.False(basis.Contains(1));
        var random = new Random(182);
        for (var iteration = 0; iteration < 200; iteration++)
        {
            var values = Enumerable.Range(0, random.Next(10)).Select(_ => (ulong)random.Next(64)).ToArray();
            var b = new XorBasis();
            foreach (var v in values) b.Insert(v);
            var reachable = new SortedSet<ulong>();
            for (var mask = 0; mask < 1 << values.Length; mask++)
            {
                ulong x = 0;
                for (var i = 0; i < values.Length; i++)
                    if ((mask >> i & 1) == 1) x ^= values[i];
                reachable.Add(x);
            }
            Assert.Equal(1 << b.Size, reachable.Count);
            Assert.Equal(reachable.Max, b.MaxXor());
            for (ulong x = 0; x < 64; x++) Assert.Equal(reachable.Contains(x), b.Contains(x));
        }
    }

    private static bool Satisfies(long[][] a, long[] b, long[] x)
    {
        for (var r = 0; r < a.Length; r++)
        {
            long sum = 0;
            for (var c = 0; c < x.Length; c++) sum += a[r][c] * x[c];
            if (sum % 5 != b[r]) return false;
        }
        return true;
    }
}
