namespace ProblemSolving.Algorithms.Mathematics;

public sealed class ModMatrix
{
    private readonly long[] _data;

    public ModMatrix(int rows, int cols, long modulus)
    {
        ArgumentOutOfRangeException.ThrowIfLessThan(modulus, 1);
        Rows = rows;
        Cols = cols;
        Modulus = modulus;
        _data = new long[rows * cols];
    }

    public int Rows { get; }
    public int Cols { get; }
    public long Modulus { get; }

    public long this[int r, int c]
    {
        get => _data[r * Cols + c];
        set => _data[r * Cols + c] = value;
    }

    public static ModMatrix Identity(int n, long modulus)
    {
        var m = new ModMatrix(n, n, modulus);
        for (var i = 0; i < n; i++) m[i, i] = 1 % modulus;
        return m;
    }

    public static ModMatrix operator *(ModMatrix left, ModMatrix right)
    {
        if (left.Cols != right.Rows || left.Modulus != right.Modulus) throw new ArgumentException("Incompatible matrices.");
        var result = new ModMatrix(left.Rows, right.Cols, left.Modulus);
        for (var i = 0; i < left.Rows; i++)
            for (var k = 0; k < left.Cols; k++)
            {
                var a = left[i, k];
                if (a == 0) continue;
                for (var j = 0; j < right.Cols; j++)
                    result[i, j] = (long)((result[i, j] + (Int128)a * right[k, j]) % left.Modulus);
            }
        return result;
    }

    public ModMatrix Power(long exponent)
    {
        if (Rows != Cols) throw new InvalidOperationException("Matrix must be square.");
        ArgumentOutOfRangeException.ThrowIfNegative(exponent);
        var result = Identity(Rows, Modulus);
        var baseMatrix = this;
        while (exponent > 0)
        {
            if ((exponent & 1) == 1) result *= baseMatrix;
            baseMatrix *= baseMatrix;
            exponent >>= 1;
        }
        return result;
    }

    public static long LinearRecurrence(IReadOnlyList<long> coefficients, IReadOnlyList<long> initial, long n, long modulus)
    {
        var k = coefficients.Count;
        if (k == 0 || initial.Count != k) throw new ArgumentException("Need k coefficients and k initial values.");
        if (n < k) return (initial[(int)n] % modulus + modulus) % modulus;
        var step = new ModMatrix(k, k, modulus);
        for (var j = 0; j < k; j++) step[0, j] = (coefficients[j] % modulus + modulus) % modulus;
        for (var i = 1; i < k; i++) step[i, i - 1] = 1 % modulus;
        var power = step.Power(n - k + 1);
        long value = 0;
        for (var j = 0; j < k; j++)
        {
            var term = (initial[k - 1 - j] % modulus + modulus) % modulus;
            value = (long)((value + (Int128)power[0, j] * term) % modulus);
        }
        return value;
    }

    public static long Fibonacci(long n, long modulus) => LinearRecurrence([1, 1], [0, 1], n, modulus);

    public static long CountWalks(int[][] adjacency, int from, int to, long length, long modulus)
    {
        var n = adjacency.Length;
        var a = new ModMatrix(n, n, modulus);
        for (var i = 0; i < n; i++)
            for (var j = 0; j < n; j++) a[i, j] = adjacency[i][j] % modulus;
        return a.Power(length)[from, to];
    }
}
