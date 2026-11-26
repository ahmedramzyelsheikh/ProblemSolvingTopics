namespace ProblemSolving.Algorithms.Graphs;

public static class GridSearch
{
    public static readonly int[] RowStep = [-1, 1, 0, 0];
    public static readonly int[] ColumnStep = [0, 0, -1, 1];
    private static readonly char[] MoveName = ['U', 'D', 'L', 'R'];

    public static bool Inside(IReadOnlyList<string> grid, int r, int c) =>
        r >= 0 && c >= 0 && r < grid.Count && c < grid[r].Length;

    public static int[][] Distances(IReadOnlyList<string> grid, IEnumerable<(int Row, int Column)> sources, char wall = '#')
    {
        var distance = grid.Select(row => Enumerable.Repeat(-1, row.Length).ToArray()).ToArray();
        var pending = new Queue<(int Row, int Column)>();
        foreach (var (r, c) in sources)
        {
            if (!Inside(grid, r, c)) throw new ArgumentOutOfRangeException(nameof(sources), "Source outside the grid.");
            if (grid[r][c] == wall || distance[r][c] == 0) continue;
            distance[r][c] = 0;
            pending.Enqueue((r, c));
        }
        while (pending.Count > 0)
        {
            var (r, c) = pending.Dequeue();
            for (var d = 0; d < 4; d++)
            {
                var nr = r + RowStep[d];
                var nc = c + ColumnStep[d];
                if (!Inside(grid, nr, nc) || grid[nr][nc] == wall || distance[nr][nc] != -1) continue;
                distance[nr][nc] = distance[r][c] + 1;
                pending.Enqueue((nr, nc));
            }
        }
        return distance;
    }

    public static string ShortestMoves(IReadOnlyList<string> grid, (int Row, int Column) start, (int Row, int Column) target, char wall = '#')
    {
        var distance = Distances(grid, [target], wall);
        var (r, c) = start;
        if (!Inside(grid, r, c) || distance[r][c] == -1) return "-";
        var moves = new System.Text.StringBuilder();
        while (distance[r][c] > 0)
        {
            for (var d = 0; d < 4; d++)
            {
                var nr = r + RowStep[d];
                var nc = c + ColumnStep[d];
                if (!Inside(grid, nr, nc) || distance[nr][nc] != distance[r][c] - 1) continue;
                moves.Append(MoveName[d]);
                r = nr;
                c = nc;
                break;
            }
        }
        return moves.ToString();
    }

    public static int CountRegions(IReadOnlyList<string> grid, char wall = '#')
    {
        var seen = grid.Select(row => new bool[row.Length]).ToArray();
        var regions = 0;
        var stack = new Stack<(int Row, int Column)>();
        for (var r = 0; r < grid.Count; r++)
        {
            for (var c = 0; c < grid[r].Length; c++)
            {
                if (grid[r][c] == wall || seen[r][c]) continue;
                regions++;
                seen[r][c] = true;
                stack.Push((r, c));
                while (stack.Count > 0)
                {
                    var (cr, cc) = stack.Pop();
                    for (var d = 0; d < 4; d++)
                    {
                        var nr = cr + RowStep[d];
                        var nc = cc + ColumnStep[d];
                        if (!Inside(grid, nr, nc) || grid[nr][nc] == wall || seen[nr][nc]) continue;
                        seen[nr][nc] = true;
                        stack.Push((nr, nc));
                    }
                }
            }
        }
        return regions;
    }
}
