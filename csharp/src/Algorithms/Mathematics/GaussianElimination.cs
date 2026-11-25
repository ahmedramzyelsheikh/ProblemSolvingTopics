using ProblemSolving.Algorithms.NumberTheory;

namespace ProblemSolving.Algorithms.Mathematics;

public enum SolutionKind
{
    None,
    Unique,
    Infinite,
}

public sealed record LinearSystemResult(SolutionKind Kind, long[] Solution, int Rank);

public static class GaussianElimination
{
    public static LinearSystemResult SolveModSystem(long[][] a, long[] b, long p)
    {
        var rows = a.Length;
        var cols = rows == 0 ? 0 : a[0].Length;
        var m = new long[rows][];
        for (var r = 0; r < rows; r++)
        {
            m[r] = new long[cols + 1];
            for (var c = 0; c < cols; c++) m[r][c] = (a[r][c] % p + p) % p;
            m[r][cols] = (b[r] % p + p) % p;
        }
        var pivotColumnOfRow = new List<int>();
        var row = 0;
        for (var col = 0; col < cols && row < rows; col++)
        {
            var pivot = row;
            while (pivot < rows && m[pivot][col] == 0) pivot++;
            if (pivot == rows) continue;
            (m[pivot], m[row]) = (m[row], m[pivot]);
            var inverse = ModularArithmetic.ModInversePrime(m[row][col], p);
            for (var c = 0; c <= cols; c++) m[row][c] = m[row][c] * inverse % p;
            for (var r = 0; r < rows; r++)
            {
                if (r == row || m[r][col] == 0) continue;
                var factor = m[r][col];
                for (var c = col; c <= cols; c++) m[r][c] = ((m[r][c] - factor * m[row][c]) % p + p) % p;
            }
            pivotColumnOfRow.Add(col);
            row++;
        }
        for (var r = row; r < rows; r++)
            if (m[r][cols] != 0) return new LinearSystemResult(SolutionKind.None, [], row);
        var solution = new long[cols];
        for (var r = 0; r < row; r++) solution[pivotColumnOfRow[r]] = m[r][cols];
        return new LinearSystemResult(row == cols ? SolutionKind.Unique : SolutionKind.Infinite, solution, row);
    }

    public static double[] SolveRealSystem(double[][] a, double[] b)
    {
        var n = a.Length;
        var m = new double[n][];
        for (var r = 0; r < n; r++)
        {
            if (a[r].Length != n) throw new ArgumentException("Matrix must be square.");
            m[r] = [.. a[r], b[r]];
        }
        for (var col = 0; col < n; col++)
        {
            var pivot = col;
            for (var r = col + 1; r < n; r++)
                if (Math.Abs(m[r][col]) > Math.Abs(m[pivot][col])) pivot = r;
            if (Math.Abs(m[pivot][col]) < 1e-12) throw new InvalidOperationException("Matrix is singular.");
            (m[pivot], m[col]) = (m[col], m[pivot]);
            for (var r = 0; r < n; r++)
            {
                if (r == col) continue;
                var factor = m[r][col] / m[col][col];
                for (var c = col; c <= n; c++) m[r][c] -= factor * m[col][c];
            }
        }
        var x = new double[n];
        for (var i = 0; i < n; i++) x[i] = m[i][n] / m[i][i];
        return x;
    }
}

public sealed class XorBasis
{
    private readonly ulong[] _basis = new ulong[64];

    public int Size { get; private set; }

    public bool Insert(ulong x)
    {
        for (var bit = 63; bit >= 0; bit--)
        {
            if ((x >> bit & 1) == 0) continue;
            if (_basis[bit] == 0)
            {
                _basis[bit] = x;
                Size++;
                return true;
            }
            x ^= _basis[bit];
        }
        return false;
    }

    public bool Contains(ulong x)
    {
        for (var bit = 63; bit >= 0; bit--)
            if ((x >> bit & 1) == 1) x ^= _basis[bit];
        return x == 0;
    }

    public ulong MaxXor(ulong start = 0)
    {
        for (var bit = 63; bit >= 0; bit--) start = Math.Max(start, start ^ _basis[bit]);
        return start;
    }
}
