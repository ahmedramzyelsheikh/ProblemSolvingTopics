using ProblemSolving.Algorithms.Mathematics;

namespace ProblemSolving.Algorithms.Tests.Mathematics;

public class BurnsideTests
{
    private const long Mod = 1_000_000_007;

    [Fact]
    public void NecklacesAndBraceletsMatchOrbitEnumeration()
    {
        Assert.Equal(24, Burnside.CountNecklaces(4, 3, Mod));
        Assert.Equal(21, Burnside.CountBracelets(4, 3, Mod));
        Assert.Equal(14, Burnside.CountNecklaces(6, 2, Mod));
        Assert.Equal(13, Burnside.CountBracelets(6, 2, Mod));
        for (var n = 1; n <= 7; n++)
            for (var colors = 1; colors <= 4; colors++)
            {
                if (colors == 4 && n > 6) continue;
                Assert.Equal(Orbits(n, colors, false), Burnside.CountNecklaces(n, colors, Mod));
                Assert.Equal(Orbits(n, colors, true), Burnside.CountBracelets(n, colors, Mod));
            }
    }

    private static long Orbits(int n, int colors, bool reflections)
    {
        var seen = new HashSet<string>();
        var total = (int)Math.Pow(colors, n);
        for (var code = 0; code < total; code++)
        {
            var c = new int[n];
            var rest = code;
            for (var i = 0; i < n; i++)
            {
                c[i] = rest % colors;
                rest /= colors;
            }
            string? best = null;
            for (var shift = 0; shift < n; shift++)
            {
                var r = new int[n];
                for (var i = 0; i < n; i++) r[i] = c[(i + shift) % n];
                var candidates = reflections ? new[] { string.Join(",", r), string.Join(",", r.Reverse()) } : [string.Join(",", r)];
                foreach (var key in candidates)
                    if (best is null || string.CompareOrdinal(key, best) < 0) best = key;
            }
            seen.Add(best!);
        }
        return seen.Count;
    }
}
