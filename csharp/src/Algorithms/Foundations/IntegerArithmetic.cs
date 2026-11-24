namespace ProblemSolving.Algorithms.Foundations;

public static class IntegerArithmetic
{
    public static long FloorDiv(long a, long b)
    {
        var q = a / b;
        if (a % b != 0 && (a < 0) != (b < 0)) q--;
        return q;
    }

    public static long CeilDiv(long a, long b)
    {
        var q = a / b;
        if (a % b != 0 && (a < 0) == (b < 0)) q++;
        return q;
    }

    public static long Midpoint(long a, long b) => (a & b) + ((a ^ b) >> 1);

    public static long NormalizeMod(long a, long m)
    {
        a %= m;
        return a < 0 ? a + m : a;
    }

    public static long AddMod(long a, long b, long m)
    {
        a += b;
        return a >= m ? a - m : a;
    }

    public static long SubMod(long a, long b, long m)
    {
        a -= b;
        return a < 0 ? a + m : a;
    }

    public static long MulMod(long a, long b, long m) => (long)((Int128)a * b % m);

    public static bool AddOverflows(long a, long b)
    {
        var result = unchecked(a + b);
        return ((a ^ result) & (b ^ result)) < 0;
    }

    public static bool MulOverflows(long a, long b)
    {
        var product = (Int128)a * b;
        return product > long.MaxValue || product < long.MinValue;
    }
}
