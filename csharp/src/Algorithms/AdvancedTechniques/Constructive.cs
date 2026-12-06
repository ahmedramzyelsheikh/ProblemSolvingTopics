namespace ProblemSolving.Algorithms.AdvancedTechniques;

public static class Constructive
{
    /// <summary>A permutation of 1..n with exactly k inversions, O(n), from a greedy Lehmer code.</summary>
    public static List<int> PermutationWithInversions(int n, long k)
    {
        var result = new List<int>(n);
        var largest = n;
        var i = 0;
        while (i < n && n - 1 - i > 0 && k >= n - 1 - i)
        {
            result.Add(largest--);
            k -= n - 1 - i;
            i++;
        }
        if (i < n)
        {
            var pick = (int)k + 1;
            result.Add(pick);
            for (var v = 1; v <= largest; v++)
            {
                if (v != pick) result.Add(v);
            }
        }
        return result;
    }

    /// <summary>Havel–Hakimi: a simple graph with the given degrees, or null if none exists.</summary>
    public static List<(int U, int V)>? HavelHakimi(IReadOnlyList<int> degrees)
    {
        if (degrees.Any(d => d < 0)) return null;
        var heap = new PriorityQueue<int, (int Degree, int Vertex)>(Comparer<(int Degree, int Vertex)>.Create((x, y) => y.CompareTo(x)));
        var remaining = degrees.ToArray();
        for (var v = 0; v < remaining.Length; v++)
        {
            if (remaining[v] > 0) heap.Enqueue(v, (remaining[v], v));
        }
        var edges = new List<(int, int)>();
        while (heap.Count > 0)
        {
            var v = heap.Dequeue();
            var d = remaining[v];
            if (heap.Count < d) return null;
            var taken = new List<int>();
            for (var j = 0; j < d; j++) taken.Add(heap.Dequeue());
            foreach (var u in taken)
            {
                edges.Add((v, u));
                remaining[u]--;
                if (remaining[u] > 0) heap.Enqueue(u, (remaining[u], u));
            }
            remaining[v] = 0;
        }
        return edges;
    }

    /// <summary>No two equal values adjacent, or an empty list if some value occurs more than ⌈n / 2⌉ times.</summary>
    public static List<int> RearrangeNoAdjacentEqual(IReadOnlyList<int> a)
    {
        var groups = a.GroupBy(x => x).Select(g => (Count: g.Count(), Value: g.Key)).OrderByDescending(g => g).ToList();
        var n = a.Count;
        if (groups.Count > 0 && groups[0].Count > (n + 1) / 2) return [];
        var result = new int[n];
        var position = 0;
        foreach (var (count, value) in groups)
        {
            for (var c = 0; c < count; c++)
            {
                if (position >= n) position = 1;
                result[position] = value;
                position += 2;
            }
        }
        return [.. result];
    }
}
