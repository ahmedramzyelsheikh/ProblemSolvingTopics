package algorithms.dp;

import static org.junit.jupiter.api.Assertions.assertEquals;

import java.util.Random;
import org.junit.jupiter.api.Test;

class BrokenProfileTest {

    private static long bruteTilings(char[][] grid) {
        int rows = grid.length;
        int cols = rows == 0 ? 0 : grid[0].length;
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                if (grid[r][c] != '.') continue;
                long total = 0;
                if (c + 1 < cols && grid[r][c + 1] == '.') {
                    grid[r][c] = grid[r][c + 1] = 'x';
                    total += bruteTilings(grid);
                    grid[r][c] = grid[r][c + 1] = '.';
                }
                if (r + 1 < rows && grid[r + 1][c] == '.') {
                    grid[r][c] = grid[r + 1][c] = 'x';
                    total += bruteTilings(grid);
                    grid[r][c] = grid[r + 1][c] = '.';
                }
                return total;
            }
        }
        return 1;
    }

    @Test
    void tilingsMatchBacktracking() {
        assertEquals(3, BrokenProfile.countDominoTilings(2, 3, 1_000_000_007));
        assertEquals(781, BrokenProfile.countDominoTilings(4, 7, 1_000_000_007));
        assertEquals(12988816, BrokenProfile.countDominoTilings(8, 8, 1_000_000_007));
        assertEquals(0, BrokenProfile.countDominoTilings(3, 3, 1_000_000_007));
        Random random = new Random(1005);
        for (int iteration = 0; iteration < 200; iteration++) {
            int rows = 1 + random.nextInt(5);
            int cols = 1 + random.nextInt(6);
            char[][] grid = new char[rows][cols];
            String[] asStrings = new String[rows];
            for (int r = 0; r < rows; r++) {
                for (int c = 0; c < cols; c++) grid[r][c] = random.nextInt(5) == 0 ? '#' : '.';
                asStrings[r] = new String(grid[r]);
            }
            assertEquals(bruteTilings(grid), BrokenProfile.countDominoTilings(asStrings, 1_000_000_007));
        }
    }
}
