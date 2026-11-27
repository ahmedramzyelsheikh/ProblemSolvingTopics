using ProblemSolving.Algorithms.DynamicProgramming;

namespace ProblemSolving.Algorithms.Tests.DynamicProgramming;

public class BrokenProfileTests
{
    private static long BruteTilings(char[][] grid)
    {
        var rows = grid.Length;
        var cols = rows == 0 ? 0 : grid[0].Length;
        for (var r = 0; r < rows; r++)
            for (var c = 0; c < cols; c++)
            {
                if (grid[r][c] != '.') continue;
                long total = 0;
                if (c + 1 < cols && grid[r][c + 1] == '.')
                {
                    grid[r][c] = grid[r][c + 1] = 'x';
                    total += BruteTilings(grid);
                    grid[r][c] = grid[r][c + 1] = '.';
                }
                if (r + 1 < rows && grid[r + 1][c] == '.')
                {
                    grid[r][c] = grid[r + 1][c] = 'x';
                    total += BruteTilings(grid);
                    grid[r][c] = grid[r + 1][c] = '.';
                }
                return total;
            }
        return 1;
    }

    [Fact]
    public void TilingsMatchBacktracking()
    {
        Assert.Equal(3, BrokenProfile.CountDominoTilings(2, 3, 1_000_000_007));
        Assert.Equal(781, BrokenProfile.CountDominoTilings(4, 7, 1_000_000_007));
        Assert.Equal(12988816, BrokenProfile.CountDominoTilings(8, 8, 1_000_000_007));
        Assert.Equal(0, BrokenProfile.CountDominoTilings(3, 3, 1_000_000_007));
        var random = new Random(1005);
        for (var iteration = 0; iteration < 200; iteration++)
        {
            int rows = 1 + random.Next(5), cols = 1 + random.Next(6);
            var grid = Enumerable.Range(0, rows).Select(_ => Enumerable.Range(0, cols).Select(_ => random.Next(5) == 0 ? '#' : '.').ToArray()).ToArray();
            var asStrings = grid.Select(row => new string(row)).ToArray();
            Assert.Equal(BruteTilings(grid), BrokenProfile.CountDominoTilings(asStrings, 1_000_000_007));
        }
    }
}
