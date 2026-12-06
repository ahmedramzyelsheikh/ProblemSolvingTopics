namespace ProblemSolving.Algorithms.GameTheory;

public static class SpragueGrundy
{
    /// <summary>Minimum excluded value: the smallest non-negative integer not in values.</summary>
    public static int Mex(IEnumerable<int> values)
    {
        var seen = values.Where(v => v >= 0).ToHashSet();
        var m = 0;
        while (seen.Contains(m)) m++;
        return m;
    }

    /// <summary>Grundy numbers of a subtraction game for heap sizes 0 .. n.</summary>
    public static int[] Subtraction(int n, IReadOnlyList<int> moves)
    {
        var g = new int[n + 1];
        for (var i = 1; i <= n; i++) g[i] = Mex(moves.Where(m => m <= i).Select(m => g[i - m]));
        return g;
    }

    /// <summary>Grundy numbers of every position of an acyclic game graph.</summary>
    public static int[] OfDag(IReadOnlyList<IReadOnlyList<int>> moves)
    {
        var n = moves.Count;
        var g = Enumerable.Repeat(-1, n).ToArray();
        var stack = new Stack<int>();
        for (var start = 0; start < n; start++)
        {
            if (g[start] >= 0) continue;
            stack.Push(start);
            while (stack.Count > 0)
            {
                var v = stack.Peek();
                var ready = true;
                foreach (var u in moves[v])
                {
                    if (g[u] >= 0) continue;
                    stack.Push(u);
                    ready = false;
                }
                if (!ready) continue;
                stack.Pop();
                if (g[v] < 0) g[v] = Mex(moves[v].Select(u => g[u]));
            }
        }
        return g;
    }

    /// <summary>Grundy's game (split a heap into two different non-empty heaps): values for 0 .. n, O(n²).</summary>
    public static int[] SplitGame(int n)
    {
        var g = new int[n + 1];
        for (var i = 3; i <= n; i++)
        {
            var options = new List<int>();
            for (var a = 1; 2 * a < i; a++) options.Add(g[a] ^ g[i - a]);
            g[i] = Mex(options);
        }
        return g;
    }

    /// <summary>A sum of independent games is a first-player win exactly when the XOR of the Grundy values is non-zero.</summary>
    public static bool SumFirstPlayerWins(IEnumerable<int> grundyValues) => grundyValues.Aggregate(0, (x, g) => x ^ g) != 0;
}
