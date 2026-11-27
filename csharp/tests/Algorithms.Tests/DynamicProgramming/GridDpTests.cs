using ProblemSolving.Algorithms.DynamicProgramming;

namespace ProblemSolving.Algorithms.Tests.DynamicProgramming;

public class GridDpTests
{
    [Fact]
    public void GridResultsMatchBruteForce()
    {
        Assert.Equal(3, GridDp.CountGridPaths(["....", ".*..", "...*", "*..."], 1_000_000_007));
        Assert.Equal(7, GridDp.MinPathSum([[1, 3, 1], [1, 5, 1], [4, 2, 1]]));
        Assert.Equal(2, GridDp.LargestSquare(["10100", "10111", "11111", "10010"]));
        var random = new Random(905);
        for (var iteration = 0; iteration < 200; iteration++)
        {
            int rows = 1 + random.Next(5), cols = 1 + random.Next(5);
            var grid = Enumerable.Range(0, rows).Select(_ => new string(Enumerable.Range(0, cols).Select(_ => random.Next(4) == 0 ? '*' : '.').ToArray())).ToArray();
            var cost = Enumerable.Range(0, rows).Select(_ => Enumerable.Range(0, cols).Select(_ => (long)random.Next(10)).ToArray()).ToArray();
            var ones = Enumerable.Range(0, rows).Select(_ => new string(Enumerable.Range(0, cols).Select(_ => random.Next(3) != 0 ? '1' : '0').ToArray())).ToArray();
            long paths = 0, cheapest = long.MaxValue;
            void Walk(int r, int c, long sum)
            {
                if (r >= rows || c >= cols) return;
                sum += cost[r][c];
                if (r == rows - 1 && c == cols - 1)
                {
                    cheapest = Math.Min(cheapest, sum);
                    return;
                }
                Walk(r + 1, c, sum);
                Walk(r, c + 1, sum);
            }
            void Count(int r, int c)
            {
                if (r >= rows || c >= cols || grid[r][c] == '*') return;
                if (r == rows - 1 && c == cols - 1)
                {
                    paths++;
                    return;
                }
                Count(r + 1, c);
                Count(r, c + 1);
            }
            Walk(0, 0, 0);
            Count(0, 0);
            Assert.Equal(paths, GridDp.CountGridPaths(grid, 1_000_000_007));
            Assert.Equal(cheapest, GridDp.MinPathSum(cost));
            var side = 0;
            for (var r = 0; r < rows; r++)
                for (var c = 0; c < cols; c++)
                    for (var s = 1; r + s <= rows && c + s <= cols; s++)
                    {
                        var full = true;
                        for (var i = r; i < r + s; i++)
                            for (var j = c; j < c + s; j++) full &= ones[i][j] == '1';
                        if (full) side = Math.Max(side, s);
                    }
            Assert.Equal(side, GridDp.LargestSquare(ones));
        }
    }
}
