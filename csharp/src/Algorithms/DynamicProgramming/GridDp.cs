namespace ProblemSolving.Algorithms.DynamicProgramming;

public static class GridDp
{
    public static long CountGridPaths(IReadOnlyList<string> grid, long mod)
    {
        if (grid.Count == 0 || grid[0].Length == 0) throw new ArgumentException("Empty grid.", nameof(grid));
        var m = grid[0].Length;
        var ways = new long[m];
        for (var r = 0; r < grid.Count; r++)
        {
            if (grid[r].Length != m) throw new ArgumentException("Ragged grid.", nameof(grid));
            for (var c = 0; c < m; c++)
            {
                if (grid[r][c] == '*') ways[c] = 0;
                else if (r == 0 && c == 0) ways[c] = 1 % mod;
                else if (c > 0) ways[c] = (ways[c] + ways[c - 1]) % mod;
            }
        }
        return ways[m - 1];
    }

    public static long MinPathSum(IReadOnlyList<long[]> cost)
    {
        if (cost.Count == 0 || cost[0].Length == 0) throw new ArgumentException("Empty grid.", nameof(cost));
        var m = cost[0].Length;
        var best = Enumerable.Repeat(long.MaxValue, m).ToArray();
        for (var r = 0; r < cost.Count; r++)
            for (var c = 0; c < m; c++)
            {
                var from = r == 0 && c == 0 ? 0 : best[c];
                if (c > 0) from = Math.Min(from, best[c - 1]);
                best[c] = from + cost[r][c];
            }
        return best[m - 1];
    }

    public static int LargestSquare(IReadOnlyList<string> grid)
    {
        if (grid.Count == 0) return 0;
        var m = grid[0].Length;
        var above = new int[m + 1];
        var row = new int[m + 1];
        var best = 0;
        foreach (var line in grid)
        {
            for (var c = 1; c <= m; c++)
            {
                row[c] = line[c - 1] == '1' ? 1 + Math.Min(above[c], Math.Min(above[c - 1], row[c - 1])) : 0;
                best = Math.Max(best, row[c]);
            }
            (above, row) = (row, above);
        }
        return best;
    }
}
