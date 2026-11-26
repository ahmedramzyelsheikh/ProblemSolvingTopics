using ProblemSolving.Algorithms.RangeQueries;

namespace ProblemSolving.Algorithms.Tests.RangeQueries;

public class SparseTableTests
{
    [Fact]
    public void IdempotentQueriesMatchBruteForce()
    {
        var table = new SparseTable<long>([5, 2, 8, 1, 9, 3], Math.Min);
        Assert.Equal(1, table.Query(0, 6));
        Assert.Equal(3, table.Query(4, 6));
        Assert.Equal(8, table.Query(2, 3));
        Assert.Throws<ArgumentOutOfRangeException>(() => table.Query(3, 3));
        var random = new Random(701);
        for (var iteration = 0; iteration < 100; iteration++)
        {
            var n = 1 + random.Next(70);
            var a = Enumerable.Range(0, n).Select(_ => (long)random.Next(1000)).ToArray();
            var gcds = new SparseTable<long>(a, Gcd);
            var maxes = new SparseTable<long>(a, Math.Max);
            for (var l = 0; l < n; l++)
            {
                long g = 0, m = a[l];
                for (var r = l + 1; r <= n; r++)
                {
                    g = Gcd(g, a[r - 1]);
                    m = Math.Max(m, a[r - 1]);
                    Assert.Equal(g, gcds.Query(l, r));
                    Assert.Equal(m, maxes.Query(l, r));
                }
            }
        }
    }

    [Fact]
    public void DisjointTableHandlesAnyAssociativeOperation()
    {
        const long mod = 1_000_000_007;
        var random = new Random(702);
        for (var iteration = 0; iteration < 100; iteration++)
        {
            var n = 1 + random.Next(70);
            var a = Enumerable.Range(0, n).Select(_ => (long)random.Next(1000)).ToArray();
            var sums = new DisjointSparseTable<long>(a, (x, y) => x + y);
            var products = new DisjointSparseTable<long>(a, (x, y) => x * y % mod);
            for (var l = 0; l < n; l++)
            {
                long s = 0, p = 1;
                for (var r = l + 1; r <= n; r++)
                {
                    s += a[r - 1];
                    p = p * a[r - 1] % mod;
                    Assert.Equal(s, sums.Query(l, r));
                    Assert.Equal(p, products.Query(l, r));
                }
            }
        }
    }

    private static long Gcd(long a, long b) => b == 0 ? a : Gcd(b, a % b);
}
