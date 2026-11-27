namespace ProblemSolving.Algorithms.DynamicProgramming;

public static class BrokenProfile
{
    public static long CountDominoTilings(int rows, int cols, long mod)
    {
        if (rows < 0 || cols < 0) throw new ArgumentOutOfRangeException(nameof(rows), "Negative size.");
        if (rows == 0 || cols == 0) return 1 % mod;
        return CountDominoTilings(Enumerable.Repeat(new string('.', cols), rows).ToArray(), mod);
    }

    public static long CountDominoTilings(IReadOnlyList<string> input, long mod)
    {
        if (input.Count == 0) return 1 % mod;
        var grid = input.Select(row => row.ToCharArray()).ToArray();
        int rows = grid.Length, cols = grid[0].Length;
        if (grid.Any(row => row.Length != cols)) throw new ArgumentException("Ragged grid.", nameof(input));
        if (cols > rows)
        {
            var turned = new char[cols][];
            for (var c = 0; c < cols; c++)
            {
                turned[c] = new char[rows];
                for (var r = 0; r < rows; r++) turned[c][r] = grid[r][c];
            }
            grid = turned;
            (rows, cols) = (cols, rows);
        }
        if (cols > 20) throw new ArgumentException("Profile too wide.", nameof(input));
        var states = 1 << cols;
        var ways = new long[states];
        ways[0] = 1 % mod;
        for (var r = 0; r < rows; r++)
            for (var c = 0; c < cols; c++)
            {
                var next = new long[states];
                var bit = 1 << c;
                var blocked = grid[r][c] != '.';
                for (var mask = 0; mask < states; mask++)
                {
                    var w = ways[mask];
                    if (w == 0) continue;
                    if ((mask & bit) != 0)
                    {
                        if (!blocked) next[mask ^ bit] = (next[mask ^ bit] + w) % mod;
                        continue;
                    }
                    if (blocked)
                    {
                        next[mask] = (next[mask] + w) % mod;
                        continue;
                    }
                    if (r + 1 < rows && grid[r + 1][c] == '.') next[mask | bit] = (next[mask | bit] + w) % mod;
                    if (c + 1 < cols && grid[r][c + 1] == '.' && (mask & bit << 1) == 0) next[mask | bit << 1] = (next[mask | bit << 1] + w) % mod;
                }
                ways = next;
            }
        return ways[0];
    }
}
