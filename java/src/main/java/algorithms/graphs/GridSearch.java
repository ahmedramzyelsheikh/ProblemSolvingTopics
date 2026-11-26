package algorithms.graphs;

import java.util.ArrayDeque;
import java.util.Arrays;

public final class GridSearch {

    public static final int[] ROW_STEP = {-1, 1, 0, 0};
    public static final int[] COLUMN_STEP = {0, 0, -1, 1};
    private static final char[] MOVE_NAME = {'U', 'D', 'L', 'R'};

    private GridSearch() {
    }

    public static boolean inside(String[] grid, int r, int c) {
        return r >= 0 && c >= 0 && r < grid.length && c < grid[r].length();
    }

    public static int[][] distances(String[] grid, int[][] sources, char wall) {
        int[][] distance = new int[grid.length][];
        for (int r = 0; r < grid.length; r++) {
            distance[r] = new int[grid[r].length()];
            Arrays.fill(distance[r], -1);
        }
        ArrayDeque<int[]> pending = new ArrayDeque<>();
        for (int[] s : sources) {
            if (!inside(grid, s[0], s[1])) throw new IndexOutOfBoundsException("source outside the grid");
            if (grid[s[0]].charAt(s[1]) == wall || distance[s[0]][s[1]] == 0) continue;
            distance[s[0]][s[1]] = 0;
            pending.add(new int[] {s[0], s[1]});
        }
        while (!pending.isEmpty()) {
            int[] cell = pending.poll();
            for (int d = 0; d < 4; d++) {
                int nr = cell[0] + ROW_STEP[d];
                int nc = cell[1] + COLUMN_STEP[d];
                if (!inside(grid, nr, nc) || grid[nr].charAt(nc) == wall || distance[nr][nc] != -1) continue;
                distance[nr][nc] = distance[cell[0]][cell[1]] + 1;
                pending.add(new int[] {nr, nc});
            }
        }
        return distance;
    }

    public static int[][] distances(String[] grid, int[][] sources) {
        return distances(grid, sources, '#');
    }

    public static String shortestMoves(String[] grid, int[] start, int[] target) {
        int[][] distance = distances(grid, new int[][] {target});
        int r = start[0];
        int c = start[1];
        if (!inside(grid, r, c) || distance[r][c] == -1) return "-";
        StringBuilder moves = new StringBuilder();
        while (distance[r][c] > 0) {
            for (int d = 0; d < 4; d++) {
                int nr = r + ROW_STEP[d];
                int nc = c + COLUMN_STEP[d];
                if (!inside(grid, nr, nc) || distance[nr][nc] != distance[r][c] - 1) continue;
                moves.append(MOVE_NAME[d]);
                r = nr;
                c = nc;
                break;
            }
        }
        return moves.toString();
    }

    public static int countRegions(String[] grid) {
        boolean[][] seen = new boolean[grid.length][];
        for (int r = 0; r < grid.length; r++) seen[r] = new boolean[grid[r].length()];
        int regions = 0;
        ArrayDeque<int[]> stack = new ArrayDeque<>();
        for (int r = 0; r < grid.length; r++) {
            for (int c = 0; c < grid[r].length(); c++) {
                if (grid[r].charAt(c) == '#' || seen[r][c]) continue;
                regions++;
                seen[r][c] = true;
                stack.push(new int[] {r, c});
                while (!stack.isEmpty()) {
                    int[] cell = stack.pop();
                    for (int d = 0; d < 4; d++) {
                        int nr = cell[0] + ROW_STEP[d];
                        int nc = cell[1] + COLUMN_STEP[d];
                        if (!inside(grid, nr, nc) || grid[nr].charAt(nc) == '#' || seen[nr][nc]) continue;
                        seen[nr][nc] = true;
                        stack.push(new int[] {nr, nc});
                    }
                }
            }
        }
        return regions;
    }
}
