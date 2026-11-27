namespace ProblemSolving.Algorithms.RangeQueries;

public sealed class WaveletMatrix
{
    private readonly int _n;
    private readonly int _bits;
    private readonly int[][] _zerosBefore;
    private readonly int[] _zeroCount;

    public WaveletMatrix(IReadOnlyList<long> input)
    {
        _n = input.Count;
        var values = input.ToArray();
        if (values.Any(v => v < 0)) throw new ArgumentException("Values must be non-negative.");
        var largest = values.Length == 0 ? 0 : values.Max();
        _bits = 1;
        while (_bits < 62 && largest >> _bits != 0) _bits++;
        _zerosBefore = new int[_bits][];
        _zeroCount = new int[_bits];
        var next = new long[values.Length];
        for (var level = _bits - 1; level >= 0; level--)
        {
            var prefix = new int[values.Length + 1];
            for (var i = 0; i < values.Length; i++) prefix[i + 1] = prefix[i] + ((values[i] >> level & 1) == 0 ? 1 : 0);
            _zerosBefore[level] = prefix;
            _zeroCount[level] = prefix[^1];
            int zeros = 0, ones = prefix[^1];
            foreach (var v in values)
            {
                if ((v >> level & 1) == 0) next[zeros++] = v;
                else next[ones++] = v;
            }
            (values, next) = (next, values);
        }
    }

    public long Access(int index)
    {
        if (index < 0 || index >= _n) throw new ArgumentOutOfRangeException(nameof(index));
        long value = 0;
        var i = index;
        for (var level = _bits - 1; level >= 0; level--)
        {
            var prefix = _zerosBefore[level];
            if (prefix[i + 1] - prefix[i] == 1)
            {
                i = prefix[i];
            }
            else
            {
                value |= 1L << level;
                i = _zeroCount[level] + (i - prefix[i]);
            }
        }
        return value;
    }

    public long KthSmallest(int left, int right, int k)
    {
        Check(left, right);
        if (k < 0 || k >= right - left) throw new ArgumentOutOfRangeException(nameof(k), "Rank out of range.");
        long value = 0;
        int l = left, r = right;
        for (var level = _bits - 1; level >= 0; level--)
        {
            var prefix = _zerosBefore[level];
            int zl = prefix[l], zr = prefix[r], zeros = zr - zl;
            if (k < zeros)
            {
                l = zl;
                r = zr;
            }
            else
            {
                k -= zeros;
                value |= 1L << level;
                l = _zeroCount[level] + (l - zl);
                r = _zeroCount[level] + (r - zr);
            }
        }
        return value;
    }

    public int CountLess(int left, int right, long x)
    {
        Check(left, right);
        if (x <= 0) return 0;
        if (x >> _bits != 0) return right - left;
        int result = 0, l = left, r = right;
        for (var level = _bits - 1; level >= 0; level--)
        {
            var prefix = _zerosBefore[level];
            int zl = prefix[l], zr = prefix[r];
            if ((x >> level & 1) == 1)
            {
                result += zr - zl;
                l = _zeroCount[level] + (l - zl);
                r = _zeroCount[level] + (r - zr);
            }
            else
            {
                l = zl;
                r = zr;
            }
        }
        return result;
    }

    public int CountIn(int left, int right, long low, long high) =>
        low >= high ? 0 : CountLess(left, right, high) - CountLess(left, right, low);

    public int Rank(long value, int right) => CountIn(0, right, value, value + 1);

    private void Check(int left, int right)
    {
        if (left < 0 || right > _n || left > right) throw new ArgumentOutOfRangeException(nameof(right), "Invalid range.");
    }
}
