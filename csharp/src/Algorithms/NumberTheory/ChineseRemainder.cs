namespace ProblemSolving.Algorithms.NumberTheory;

public readonly record struct Congruence(long Remainder, long Modulus);

public static class ChineseRemainder
{
    public static Congruence? Solve(IEnumerable<Congruence> system)
    {
        long r = 0, m = 1;
        foreach (var (ri, mi) in system)
        {
            ArgumentOutOfRangeException.ThrowIfLessThan(mi, 1, nameof(system));
            var b = (ri % mi + mi) % mi;
            var (g, p, _) = Gcd.Extended(m, mi);
            var diff = b - r;
            if (diff % g != 0) return null;
            var step = mi / g;
            var k = (Int128)(diff / g) % step * p % step;
            var nextM = (Int128)m * step;
            if (nextM > 4_000_000_000_000_000_000L) throw new OverflowException("Combined modulus too large.");
            var nextR = (r + m * k) % nextM;
            if (nextR < 0) nextR += nextM;
            r = (long)nextR;
            m = (long)nextM;
        }
        return new Congruence(r, m);
    }
}
