namespace ProblemSolving.Algorithms.RangeQueries;

public sealed class OrderedMultiset(int universe)
{
    private readonly FenwickTree _counts = new(universe);

    public long Count { get; private set; }

    public void Insert(int value, int copies = 1)
    {
        Check(value);
        _counts.Add(value, copies);
        Count += copies;
    }

    public bool Remove(int value)
    {
        Check(value);
        if (CountOf(value) == 0) return false;
        _counts.Add(value, -1);
        Count--;
        return true;
    }

    public long CountOf(int value)
    {
        Check(value);
        return _counts.RangeSum(value, value + 1);
    }

    public long CountLess(int value) => value <= 0 ? 0 : value >= universe ? Count : _counts.PrefixSum(value);

    public long CountIn(int low, int high) => low >= high ? 0 : CountLess(high) - CountLess(low);

    public int Kth(long k)
    {
        if (k < 0 || k >= Count) throw new ArgumentOutOfRangeException(nameof(k), "Rank out of range.");
        return _counts.LowerBound(k + 1);
    }

    private void Check(int value)
    {
        if (value < 0 || value >= universe) throw new ArgumentOutOfRangeException(nameof(value), "Value outside the universe.");
    }
}
