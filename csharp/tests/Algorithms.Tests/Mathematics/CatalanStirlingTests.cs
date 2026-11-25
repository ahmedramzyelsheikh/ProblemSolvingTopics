using ProblemSolving.Algorithms.Mathematics;

namespace ProblemSolving.Algorithms.Tests.Mathematics;

public class CatalanStirlingTests
{
    private const long Mod = 1_000_000_007;

    [Fact]
    public void CatalanCountsBalancedBrackets()
    {
        var catalan = CatalanStirling.Catalan(30, Mod);
        long[] known = [1, 1, 2, 5, 14, 42, 132, 429, 1430, 4862, 16796];
        for (var i = 0; i < known.Length; i++) Assert.Equal(known[i], catalan[i]);
        for (var n = 0; n <= 10; n++)
        {
            long count = 0;
            for (var mask = 0; mask < 1 << (2 * n); mask++)
            {
                var depth = 0;
                var ok = true;
                for (var i = 0; i < 2 * n && ok; i++)
                {
                    depth += (mask >> i & 1) == 1 ? 1 : -1;
                    ok = depth >= 0;
                }
                if (ok && depth == 0) count++;
            }
            Assert.Equal(count, catalan[n]);
        }
        for (var n = 1; n < catalan.Length; n++)
        {
            long sum = 0;
            for (var i = 0; i < n; i++) sum = (sum + catalan[i] * catalan[n - 1 - i]) % Mod;
            Assert.Equal(sum, catalan[n]);
        }
    }

    [Fact]
    public void StirlingAndBellMatchEnumeration()
    {
        var s2 = CatalanStirling.StirlingSecondKind(12, Mod);
        var s1 = CatalanStirling.StirlingFirstKind(12, Mod);
        var bell = CatalanStirling.Bell(12, Mod);
        Assert.Equal(7, s2[4][2]);
        Assert.Equal(11, s1[4][2]);
        Assert.Equal(52, bell[5]);
        for (var n = 1; n <= 8; n++)
        {
            var partitions = new long[n + 1];
            void Assign(int i, int used)
            {
                if (i == n)
                {
                    partitions[used]++;
                    return;
                }
                for (var b = 0; b <= used && b < n; b++) Assign(i + 1, b == used ? used + 1 : used);
            }
            Assign(0, 0);
            for (var k = 0; k <= n; k++) Assert.Equal(partitions[k], s2[n][k]);
            Assert.Equal(partitions.Sum(), bell[n]);
            var byCycles = new long[n + 1];
            foreach (var p in Permutations(n))
            {
                var seen = new bool[n];
                var cycles = 0;
                for (var i = 0; i < n; i++)
                {
                    if (seen[i]) continue;
                    cycles++;
                    for (var j = i; !seen[j]; j = p[j]) seen[j] = true;
                }
                byCycles[cycles]++;
            }
            for (var k = 0; k <= n; k++) Assert.Equal(byCycles[k], s1[n][k]);
        }
    }

    private static IEnumerable<int[]> Permutations(int n)
    {
        var p = Enumerable.Range(0, n).ToArray();
        while (true)
        {
            yield return p;
            var i = n - 2;
            while (i >= 0 && p[i] >= p[i + 1]) i--;
            if (i < 0) yield break;
            var j = n - 1;
            while (p[j] <= p[i]) j--;
            (p[i], p[j]) = (p[j], p[i]);
            Array.Reverse(p, i + 1, n - i - 1);
        }
    }
}
