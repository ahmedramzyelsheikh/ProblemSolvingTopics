namespace ProblemSolving.Algorithms.LinearDataStructures;

public static class Hashing
{
    public static ulong SplitMix64(ulong x)
    {
        x += 0x9E3779B97F4A7C15UL;
        x = (x ^ (x >> 30)) * 0xBF58476D1CE4E5B9UL;
        x = (x ^ (x >> 27)) * 0x94D049BB133111EBUL;
        return x ^ (x >> 31);
    }

    public static (int I, int J)? TwoSumIndices(IReadOnlyList<long> a, long target)
    {
        var seen = new Dictionary<long, int>(SafeLongComparer.Instance);
        for (var j = 0; j < a.Count; j++)
        {
            if (seen.TryGetValue(unchecked(target - a[j]), out var i)) return (i, j);
            seen.TryAdd(a[j], j);
        }
        return null;
    }

    public static int LongestConsecutiveRun(IEnumerable<long> a)
    {
        var values = new HashSet<long>(a, SafeLongComparer.Instance);
        var best = 0;
        foreach (var x in values)
        {
            if (values.Contains(x - 1)) continue;
            var length = 1;
            while (values.Contains(x + length)) length++;
            best = Math.Max(best, length);
        }
        return best;
    }
}

public sealed class SafeLongComparer : IEqualityComparer<long>
{
    public static readonly SafeLongComparer Instance = new();

    private static readonly ulong Seed = (ulong)Environment.TickCount64;

    public bool Equals(long x, long y) => x == y;

    public int GetHashCode(long value) => (int)Hashing.SplitMix64(unchecked((ulong)value + Seed));
}

public sealed class OpenAddressingMap(bool randomized = true, ulong seed = 0x2545F4914F6CDD1DUL)
{
    private enum State : byte
    {
        Empty,
        Full,
        Deleted,
    }

    private State[] _states = new State[8];
    private long[] _keys = new long[8];
    private long[] _values = new long[8];
    private int _used;

    public int Count { get; private set; }

    public int Capacity => _states.Length;

    public int MaxProbeLength { get; private set; }

    public void Put(long key, long value)
    {
        if (2 * (_used + 1) > _states.Length) Rehash(Count + 1 > _states.Length / 4 ? _states.Length * 2 : _states.Length);
        var index = Home(key);
        var firstTombstone = -1;
        for (var probe = 0; ; probe++, index = (index + 1) & Mask)
        {
            if (_states[index] == State.Empty)
            {
                var target = firstTombstone >= 0 ? firstTombstone : index;
                if (firstTombstone < 0) _used++;
                _states[target] = State.Full;
                _keys[target] = key;
                _values[target] = value;
                Count++;
                MaxProbeLength = Math.Max(MaxProbeLength, probe + 1);
                return;
            }
            if (_states[index] == State.Deleted)
            {
                if (firstTombstone < 0) firstTombstone = index;
            }
            else if (_keys[index] == key)
            {
                _values[index] = value;
                return;
            }
        }
    }

    public bool TryGet(long key, out long value)
    {
        var index = Find(key);
        value = index >= 0 ? _values[index] : 0;
        return index >= 0;
    }

    public bool ContainsKey(long key) => Find(key) >= 0;

    public bool Remove(long key)
    {
        var index = Find(key);
        if (index < 0) return false;
        _states[index] = State.Deleted;
        Count--;
        return true;
    }

    private int Mask => _states.Length - 1;

    private int Home(long key)
    {
        var raw = unchecked((ulong)key);
        return (int)((randomized ? Hashing.SplitMix64(raw + seed) : raw) & (ulong)Mask);
    }

    private int Find(long key)
    {
        var index = Home(key);
        for (var probe = 0; probe < _states.Length; probe++, index = (index + 1) & Mask)
        {
            if (_states[index] == State.Empty) return -1;
            if (_states[index] == State.Full && _keys[index] == key) return index;
        }
        return -1;
    }

    private void Rehash(int capacity)
    {
        var (states, keys, values) = (_states, _keys, _values);
        _states = new State[capacity];
        _keys = new long[capacity];
        _values = new long[capacity];
        Count = 0;
        _used = 0;
        MaxProbeLength = 0;
        for (var i = 0; i < states.Length; i++)
            if (states[i] == State.Full) Put(keys[i], values[i]);
    }
}
