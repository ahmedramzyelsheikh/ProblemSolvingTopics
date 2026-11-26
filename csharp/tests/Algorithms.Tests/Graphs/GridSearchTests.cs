using ProblemSolving.Algorithms.Graphs;

namespace ProblemSolving.Algorithms.Tests.Graphs;

public class GridSearchTests
{
    [Fact]
    public void DistancesMovesAndRegions()
    {
        string[] maze = ["A.#.", "..#.", "#...", "..#B"];
        var distance = GridSearch.Distances(maze, [(0, 0)]);
        Assert.Equal(6, distance[3][3]);
        Assert.Equal(-1, distance[0][2]);
        Assert.Equal(6, GridSearch.ShortestMoves(maze, (0, 0), (3, 3)).Length);
        Assert.Equal("-", GridSearch.ShortestMoves([".#."], (0, 0), (0, 2)));
        Assert.Equal(3, GridSearch.CountRegions([".#.", "##.", "..#"]));
        var random = new Random(504);
        for (var iteration = 0; iteration < 200; iteration++)
        {
            var rows = 1 + random.Next(8);
            var cols = 1 + random.Next(8);
            var grid = Enumerable.Range(0, rows)
                .Select(_ => new string(Enumerable.Range(0, cols).Select(_ => random.Next(3) == 0 ? '#' : '.').ToArray()))
                .ToArray();
            var g = new List<int>[rows * cols];
            for (var i = 0; i < g.Length; i++) g[i] = [];
            for (var r = 0; r < rows; r++)
                for (var c = 0; c < cols; c++)
                {
                    if (grid[r][c] == '#') continue;
                    for (var d = 0; d < 4; d++)
                    {
                        var nr = r + GridSearch.RowStep[d];
                        var nc = c + GridSearch.ColumnStep[d];
                        if (GridSearch.Inside(grid, nr, nc) && grid[nr][nc] == '.') g[r * cols + c].Add(nr * cols + nc);
                    }
                }
            var sr = random.Next(rows);
            var sc = random.Next(cols);
            var got = GridSearch.Distances(grid, [(sr, sc)]);
            var open = grid[sr][sc] == '.';
            var expected = BreadthFirstSearch.MultiSource(g, open ? [sr * cols + sc] : []);
            for (var r = 0; r < rows; r++)
                for (var c = 0; c < cols; c++)
                {
                    var want = expected.Distance[r * cols + c];
                    Assert.Equal(want, got[r][c]);
                    if (!open || want == -1) continue;
                    var moves = GridSearch.ShortestMoves(grid, (r, c), (sr, sc));
                    Assert.Equal(want, moves.Length);
                    int cr = r, cc = c;
                    foreach (var m in moves)
                    {
                        cr += m == 'U' ? -1 : m == 'D' ? 1 : 0;
                        cc += m == 'L' ? -1 : m == 'R' ? 1 : 0;
                        Assert.Equal('.', grid[cr][cc]);
                    }
                    Assert.Equal((sr, sc), (cr, cc));
                }
            var walls = grid.Sum(row => row.Count(ch => ch == '#'));
            Assert.Equal(DepthFirstSearch.ConnectedComponents(g).Count - walls, GridSearch.CountRegions(grid));
        }
    }
}
