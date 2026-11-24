package algorithms.coretechniques;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public final class Backtracking {

    public record Move(int from, int to) {
    }

    private Backtracking() {
    }

    public static List<List<Long>> subsets(long[] a) {
        List<List<Long>> result = new ArrayList<>();
        subsets(a, 0, new ArrayList<>(), result);
        return result;
    }

    private static void subsets(long[] a, int index, List<Long> path, List<List<Long>> result) {
        if (index == a.length) {
            result.add(new ArrayList<>(path));
            return;
        }
        subsets(a, index + 1, path, result);
        path.add(a[index]);
        subsets(a, index + 1, path, result);
        path.removeLast();
    }

    public static List<String> uniquePermutations(String s) {
        char[] chars = s.toCharArray();
        Arrays.sort(chars);
        List<String> result = new ArrayList<>();
        permutations(chars, new boolean[chars.length], new StringBuilder(), result);
        return result;
    }

    private static void permutations(char[] chars, boolean[] used, StringBuilder path, List<String> result) {
        if (path.length() == chars.length) {
            result.add(path.toString());
            return;
        }
        for (int i = 0; i < chars.length; i++) {
            if (used[i] || (i > 0 && chars[i] == chars[i - 1] && !used[i - 1])) continue;
            used[i] = true;
            path.append(chars[i]);
            permutations(chars, used, path, result);
            path.setLength(path.length() - 1);
            used[i] = false;
        }
    }

    public static List<List<Integer>> combinations(int n, int k) {
        if (k < 0 || k > n) throw new IllegalArgumentException("need 0 <= k <= n");
        List<List<Integer>> result = new ArrayList<>();
        combinations(n, k, 1, new ArrayList<>(), result);
        return result;
    }

    private static void combinations(int n, int k, int next, List<Integer> path, List<List<Integer>> result) {
        if (path.size() == k) {
            result.add(new ArrayList<>(path));
            return;
        }
        int stillNeeded = k - path.size();
        for (int value = next; value <= n - stillNeeded + 1; value++) {
            path.add(value);
            combinations(n, k, value + 1, path, result);
            path.removeLast();
        }
    }

    public static List<List<Long>> combinationSum(long[] candidates, long target) {
        for (long c : candidates) {
            if (c <= 0) throw new IllegalArgumentException("candidates must be positive");
        }
        long[] sorted = Arrays.stream(candidates).distinct().sorted().toArray();
        List<List<Long>> result = new ArrayList<>();
        combinationSum(sorted, 0, target, new ArrayList<>(), result);
        return result;
    }

    private static void combinationSum(long[] candidates, int start, long remaining, List<Long> path, List<List<Long>> result) {
        if (remaining == 0) {
            result.add(new ArrayList<>(path));
            return;
        }
        for (int i = start; i < candidates.length && candidates[i] <= remaining; i++) {
            path.add(candidates[i]);
            combinationSum(candidates, i, remaining - candidates[i], path, result);
            path.removeLast();
        }
    }

    public static long countQueens(String[] board) {
        int n = board.length;
        if (n > 20) throw new IllegalArgumentException("board too large");
        int[] freeColumns = new int[n];
        for (int r = 0; r < n; r++) {
            if (board[r].length() != n) throw new IllegalArgumentException("board must be square");
            for (int c = 0; c < n; c++) {
                if (board[r].charAt(c) == '.') freeColumns[r] |= 1 << c;
            }
        }
        return countQueens(freeColumns, 0, 0, 0, 0);
    }

    private static long countQueens(int[] freeColumns, int row, int columns, long diagonals, long antiDiagonals) {
        int n = freeColumns.length;
        if (row == n) return 1;
        long count = 0;
        int options = freeColumns[row] & ~columns;
        while (options != 0) {
            int bit = options & -options;
            options ^= bit;
            int column = Integer.numberOfTrailingZeros(bit);
            long d = 1L << (row + column);
            long ad = 1L << (row + n - 1 - column);
            if ((diagonals & d) != 0 || (antiDiagonals & ad) != 0) continue;
            count += countQueens(freeColumns, row + 1, columns | bit, diagonals | d, antiDiagonals | ad);
        }
        return count;
    }

    public static boolean solveSudoku(int[][] grid) {
        int[][] copy = new int[9][];
        for (int r = 0; r < 9; r++) copy[r] = grid[r].clone();
        SudokuSolver solver = new SudokuSolver(copy);
        if (!solver.solve()) return false;
        for (int r = 0; r < 9; r++) grid[r] = copy[r];
        return true;
    }

    private static final class SudokuSolver {
        private final int[][] grid;
        private final int[] rows = new int[9];
        private final int[] columns = new int[9];
        private final int[] boxes = new int[9];

        SudokuSolver(int[][] grid) {
            this.grid = grid;
        }

        boolean solve() {
            for (int r = 0; r < 9; r++) {
                for (int c = 0; c < 9; c++) {
                    int value = grid[r][c];
                    if (value < 0 || value > 9) return false;
                    if (value == 0) continue;
                    int bit = 1 << value;
                    if (((rows[r] | columns[c] | boxes[box(r, c)]) & bit) != 0) return false;
                    place(r, c, value);
                }
            }
            return search();
        }

        private static int box(int r, int c) {
            return r / 3 * 3 + c / 3;
        }

        private void place(int r, int c, int value) {
            int bit = 1 << value;
            grid[r][c] = value;
            rows[r] |= bit;
            columns[c] |= bit;
            boxes[box(r, c)] |= bit;
        }

        private void remove(int r, int c, int value) {
            int bit = 1 << value;
            grid[r][c] = 0;
            rows[r] &= ~bit;
            columns[c] &= ~bit;
            boxes[box(r, c)] &= ~bit;
        }

        private boolean search() {
            int bestR = -1;
            int bestC = -1;
            int bestOptions = 0;
            int bestCount = 10;
            for (int r = 0; r < 9; r++) {
                for (int c = 0; c < 9; c++) {
                    if (grid[r][c] != 0) continue;
                    int options = ~(rows[r] | columns[c] | boxes[box(r, c)]) & 0x3FE;
                    int count = Integer.bitCount(options);
                    if (count < bestCount) {
                        bestR = r;
                        bestC = c;
                        bestOptions = options;
                        bestCount = count;
                    }
                }
            }
            if (bestR < 0) return true;
            for (int value = 1; value <= 9; value++) {
                if ((bestOptions & (1 << value)) == 0) continue;
                place(bestR, bestC, value);
                if (search()) return true;
                remove(bestR, bestC, value);
            }
            return false;
        }
    }

    public static List<Move> towerOfHanoi(int n) {
        if (n < 0 || n > 25) throw new IllegalArgumentException("need 0 <= n <= 25");
        List<Move> moves = new ArrayList<>();
        hanoi(n, 1, 3, 2, moves);
        return moves;
    }

    private static void hanoi(int disks, int from, int to, int via, List<Move> moves) {
        if (disks == 0) return;
        hanoi(disks - 1, from, via, to, moves);
        moves.add(new Move(from, to));
        hanoi(disks - 1, via, to, from, moves);
    }
}
