using System.Numerics;

namespace ProblemSolving.Algorithms.AdvancedTechniques;

/// <summary>A fixed-size bitset whose size is chosen at run time: 64 booleans per machine word.</summary>
public sealed class DynamicBitset(int bits)
{
    private readonly ulong[] _words = new ulong[(bits + 63) / 64];

    public int Size => bits;

    public bool Test(int i) => ((_words[i >> 6] >> (i & 63)) & 1UL) != 0;

    public void Set(int i) => _words[i >> 6] |= 1UL << (i & 63);

    public int Count() => _words.Sum(w => BitOperations.PopCount(w));

    public void OrWith(DynamicBitset other)
    {
        for (var i = 0; i < _words.Length; i++) _words[i] |= other._words[i];
    }

    /// <summary>popcount(this AND other).</summary>
    public int AndCount(DynamicBitset other)
    {
        var total = 0;
        for (var i = 0; i < _words.Length; i++) total += BitOperations.PopCount(_words[i] & other._words[i]);
        return total;
    }

    /// <summary>this |= this &lt;&lt; shift (bits beyond Size dropped): the subset-sum step.</summary>
    public void OrShiftLeft(int shift)
    {
        if (shift <= 0) return;
        int wordShift = shift >> 6, bitShift = shift & 63;
        for (var i = _words.Length - 1; i >= wordShift; i--)
        {
            var moved = _words[i - wordShift] << bitShift;
            if (bitShift != 0 && i - wordShift - 1 >= 0) moved |= _words[i - wordShift - 1] >> (64 - bitShift);
            _words[i] |= moved;
        }
        if (bits % 64 != 0 && _words.Length > 0) _words[^1] &= (1UL << (bits % 64)) - 1;
    }
}

public static class BitsetOptimisation
{
    /// <summary>Which sums 0 .. limit can be formed from a subset of the weights? O(n · limit / 64).</summary>
    public static DynamicBitset SubsetSums(IEnumerable<int> weights, int limit)
    {
        var reachable = new DynamicBitset(limit + 1);
        reachable.Set(0);
        foreach (var w in weights) reachable.OrShiftLeft(w);
        return reachable;
    }

    /// <summary>For every vertex of a DAG, how many vertices it reaches (itself included), O(n · m / 64).</summary>
    public static int[] ReachableCounts(int n, IReadOnlyList<(int U, int V)> edges)
    {
        var outEdges = Enumerable.Range(0, n).Select(_ => new List<int>()).ToArray();
        var indegree = new int[n];
        foreach (var (u, v) in edges)
        {
            outEdges[u].Add(v);
            indegree[v]++;
        }
        var order = new List<int>();
        var queue = new Queue<int>(Enumerable.Range(0, n).Where(v => indegree[v] == 0));
        while (queue.Count > 0)
        {
            var v = queue.Dequeue();
            order.Add(v);
            foreach (var u in outEdges[v])
            {
                if (--indegree[u] == 0) queue.Enqueue(u);
            }
        }
        var reach = Enumerable.Range(0, n).Select(_ => new DynamicBitset(n)).ToArray();
        var counts = new int[n];
        for (var i = order.Count - 1; i >= 0; i--)
        {
            var v = order[i];
            reach[v].Set(v);
            foreach (var u in outEdges[v]) reach[v].OrWith(reach[u]);
            counts[v] = reach[v].Count();
        }
        return counts;
    }

    /// <summary>Triangles in a simple undirected graph: Σ over edges of |N(u) ∩ N(v)|, divided by 3.</summary>
    public static long CountTriangles(int n, IReadOnlyList<(int U, int V)> edges)
    {
        var adjacent = Enumerable.Range(0, n).Select(_ => new DynamicBitset(n)).ToArray();
        foreach (var (u, v) in edges)
        {
            adjacent[u].Set(v);
            adjacent[v].Set(u);
        }
        return edges.Sum(e => (long)adjacent[e.U].AndCount(adjacent[e.V])) / 3;
    }
}
