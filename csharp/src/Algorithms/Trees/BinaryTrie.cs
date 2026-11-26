namespace ProblemSolving.Algorithms.Trees;

public sealed class BinaryTrie
{
    private readonly int _bits;
    private readonly List<int[]> _child = [[-1, -1]];
    private readonly List<int> _count = [0];

    public BinaryTrie(int bits = 30)
    {
        if (bits < 1 || bits > 63) throw new ArgumentOutOfRangeException(nameof(bits), "Bits must be in [1, 63].");
        _bits = bits;
    }

    public int Count => _count[0];

    public void Insert(ulong x)
    {
        Check(x);
        var u = 0;
        _count[u]++;
        for (var bit = _bits - 1; bit >= 0; bit--)
        {
            var b = (int)(x >> bit & 1);
            if (_child[u][b] < 0)
            {
                _child[u][b] = _child.Count;
                _child.Add([-1, -1]);
                _count.Add(0);
            }
            u = _child[u][b];
            _count[u]++;
        }
    }

    public bool Contains(ulong x)
    {
        Check(x);
        var u = 0;
        for (var bit = _bits - 1; bit >= 0; bit--)
        {
            var next = _child[u][(int)(x >> bit & 1)];
            if (next < 0 || _count[next] == 0) return false;
            u = next;
        }
        return true;
    }

    public bool Remove(ulong x)
    {
        if (!Contains(x)) return false;
        var u = 0;
        _count[u]--;
        for (var bit = _bits - 1; bit >= 0; bit--)
        {
            u = _child[u][(int)(x >> bit & 1)];
            _count[u]--;
        }
        return true;
    }

    public ulong MaxXor(ulong x) => ExtremeXor(x, true);

    public ulong MinXor(ulong x) => ExtremeXor(x, false);

    public int CountXorLess(ulong x, ulong limit)
    {
        Check(x);
        if (limit >> _bits != 0) return Count;
        var total = 0;
        var u = 0;
        for (var bit = _bits - 1; bit >= 0 && u >= 0; bit--)
        {
            var xb = (int)(x >> bit & 1);
            if ((limit >> bit & 1) == 1)
            {
                if (_child[u][xb] >= 0) total += _count[_child[u][xb]];
                u = _child[u][xb ^ 1];
            }
            else
            {
                u = _child[u][xb];
            }
        }
        return total;
    }

    private void Check(ulong x)
    {
        if (x >> _bits != 0) throw new ArgumentOutOfRangeException(nameof(x), "Value has more bits than the trie.");
    }

    private ulong ExtremeXor(ulong x, bool maximise)
    {
        Check(x);
        if (Count == 0) throw new InvalidOperationException("The trie is empty.");
        ulong result = 0;
        var u = 0;
        for (var bit = _bits - 1; bit >= 0; bit--)
        {
            var wanted = (int)(x >> bit & 1) ^ (maximise ? 1 : 0);
            var preferred = _child[u][wanted];
            if (preferred >= 0 && _count[preferred] > 0)
            {
                if (maximise) result |= 1UL << bit;
                u = preferred;
            }
            else
            {
                if (!maximise) result |= 1UL << bit;
                u = _child[u][wanted ^ 1];
            }
        }
        return result;
    }
}
