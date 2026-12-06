namespace ProblemSolving.Algorithms.Flows;

public static class Hungarian
{
    private const long Infinity = long.MaxValue / 4;

    /// <summary>
    /// Kuhn–Munkres with potentials for an n × m cost matrix with n ≤ m: every row gets a distinct column, minimum
    /// total cost, O(n²m). Returns the cost and the column of every row.
    /// </summary>
    public static (long Cost, int[] Assignment) Solve(long[][] cost)
    {
        var n = cost.Length;
        if (n == 0) return (0, []);
        var m = cost[0].Length;
        var u = new long[n + 1];
        var v = new long[m + 1];
        var owner = new int[m + 1];
        var way = new int[m + 1];
        for (var row = 1; row <= n; row++)
        {
            owner[0] = row;
            var column = 0;
            var best = Enumerable.Repeat(Infinity, m + 1).ToArray();
            var used = new bool[m + 1];
            do
            {
                used[column] = true;
                var i = owner[column];
                var delta = Infinity;
                var next = 0;
                for (var j = 1; j <= m; j++)
                {
                    if (used[j]) continue;
                    var reduced = cost[i - 1][j - 1] - u[i] - v[j];
                    if (reduced < best[j])
                    {
                        best[j] = reduced;
                        way[j] = column;
                    }
                    if (best[j] < delta)
                    {
                        delta = best[j];
                        next = j;
                    }
                }
                for (var j = 0; j <= m; j++)
                {
                    if (used[j])
                    {
                        u[owner[j]] += delta;
                        v[j] -= delta;
                    }
                    else
                    {
                        best[j] -= delta;
                    }
                }
                column = next;
            }
            while (owner[column] != 0);
            do
            {
                var previous = way[column];
                owner[column] = owner[previous];
                column = previous;
            }
            while (column != 0);
        }
        var assignment = new int[n];
        for (var j = 1; j <= m; j++)
        {
            if (owner[j] != 0) assignment[owner[j] - 1] = j - 1;
        }
        return (Enumerable.Range(0, n).Sum(i => cost[i][assignment[i]]), assignment);
    }

    /// <summary>Maximum-weight assignment: the Hungarian algorithm on negated weights.</summary>
    public static (long Weight, int[] Assignment) MaxWeight(long[][] weight)
    {
        var (cost, assignment) = Solve(weight.Select(row => row.Select(w => -w).ToArray()).ToArray());
        return (-cost, assignment);
    }
}
