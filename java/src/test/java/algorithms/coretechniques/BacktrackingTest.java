package algorithms.coretechniques;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.HashSet;
import java.util.List;
import java.util.Random;
import java.util.Set;
import java.util.TreeSet;
import org.junit.jupiter.api.Test;

class BacktrackingTest {

    @Test
    void subsetsListsAllSubsets() {
        List<List<Long>> all = Backtracking.subsets(new long[] {1, 2, 3});
        assertEquals(8, all.size());
        assertTrue(all.getFirst().isEmpty());
        assertEquals(List.of(1L, 2L, 3L), all.getLast());
        assertEquals(8, new HashSet<>(all).size());
        assertEquals(1, Backtracking.subsets(new long[0]).size());
    }

    private static void allPermutations(String prefix, String rest, Set<String> out) {
        if (rest.isEmpty()) out.add(prefix);
        for (int i = 0; i < rest.length(); i++) {
            allPermutations(prefix + rest.charAt(i), rest.substring(0, i) + rest.substring(i + 1), out);
        }
    }

    @Test
    void uniquePermutationsAreSortedAndDistinct() {
        assertEquals(20, Backtracking.uniquePermutations("aabac").size());
        assertEquals(List.of("aab", "aba", "baa"), Backtracking.uniquePermutations("aba"));
        assertEquals(List.of(""), Backtracking.uniquePermutations(""));
        Random random = new Random(51);
        for (int iteration = 0; iteration < 100; iteration++) {
            StringBuilder builder = new StringBuilder();
            for (int k = random.nextInt(7); k > 0; k--) builder.append((char) ('a' + random.nextInt(3)));
            Set<String> expected = new TreeSet<>();
            allPermutations("", builder.toString(), expected);
            assertEquals(new ArrayList<>(expected), Backtracking.uniquePermutations(builder.toString()));
        }
    }

    @Test
    void combinationsInLexicographicOrder() {
        assertEquals(List.of(List.of(1, 2), List.of(1, 3), List.of(1, 4), List.of(2, 3), List.of(2, 4), List.of(3, 4)),
                Backtracking.combinations(4, 2));
        assertEquals(List.of(List.of()), Backtracking.combinations(5, 0));
        assertEquals(184756, Backtracking.combinations(20, 10).size());
        assertThrows(IllegalArgumentException.class, () -> Backtracking.combinations(2, 3));
    }

    @Test
    void combinationSumWithUnlimitedReuse() {
        assertEquals(List.of(List.of(2L, 2L, 3L), List.of(7L)), Backtracking.combinationSum(new long[] {2, 3, 6, 7}, 7));
        assertEquals(List.of(List.of(2L, 2L, 2L, 2L), List.of(2L, 3L, 3L), List.of(3L, 5L)), Backtracking.combinationSum(new long[] {2, 3, 5}, 8));
        assertTrue(Backtracking.combinationSum(new long[] {2}, 1).isEmpty());
        assertEquals(List.of(List.of(3L, 3L)), Backtracking.combinationSum(new long[] {3, 3, 3}, 6));
    }

    @Test
    void nQueensWithBlockedSquares() {
        long[] known = {1, 1, 0, 0, 2, 10, 4, 40, 92, 352, 724};
        for (int n = 1; n <= 10; n++) {
            String[] board = new String[n];
            Arrays.fill(board, ".".repeat(n));
            assertEquals(known[n], Backtracking.countQueens(board));
        }
        String[] csesSample = {"........", "........", "..*.....", "........", "........", ".....**.", "...*....", "........"};
        assertEquals(65, Backtracking.countQueens(csesSample));
    }

    @Test
    void sudokuSolver() {
        int[][] grid = {
            {5, 3, 0, 0, 7, 0, 0, 0, 0},
            {6, 0, 0, 1, 9, 5, 0, 0, 0},
            {0, 9, 8, 0, 0, 0, 0, 6, 0},
            {8, 0, 0, 0, 6, 0, 0, 0, 3},
            {4, 0, 0, 8, 0, 3, 0, 0, 1},
            {7, 0, 0, 0, 2, 0, 0, 0, 6},
            {0, 6, 0, 0, 0, 0, 2, 8, 0},
            {0, 0, 0, 4, 1, 9, 0, 0, 5},
            {0, 0, 0, 0, 8, 0, 0, 7, 9},
        };
        int[][] original = new int[9][];
        for (int r = 0; r < 9; r++) original[r] = grid[r].clone();
        assertTrue(Backtracking.solveSudoku(grid));
        for (int i = 0; i < 9; i++) {
            Set<Integer> row = new HashSet<>();
            Set<Integer> column = new HashSet<>();
            Set<Integer> box = new HashSet<>();
            for (int k = 0; k < 9; k++) {
                row.add(grid[i][k]);
                column.add(grid[k][i]);
                box.add(grid[i / 3 * 3 + k / 3][i % 3 * 3 + k % 3]);
                if (original[i][k] != 0) assertEquals(original[i][k], grid[i][k]);
            }
            assertEquals(9, row.size());
            assertEquals(9, column.size());
            assertEquals(9, box.size());
        }
        int[][] invalid = new int[9][9];
        invalid[0][0] = 5;
        invalid[0][1] = 5;
        assertFalse(Backtracking.solveSudoku(invalid));
        assertEquals(0, invalid[0][2]);
    }

    @Test
    void towerOfHanoiNeedsTwoToTheNMinusOneLegalMoves() {
        for (int n = 0; n <= 10; n++) {
            List<Backtracking.Move> moves = Backtracking.towerOfHanoi(n);
            assertEquals((1 << n) - 1, moves.size());
            List<ArrayDeque<Integer>> pegs = new ArrayList<>();
            for (int p = 0; p < 4; p++) pegs.add(new ArrayDeque<>());
            for (int disk = n; disk >= 1; disk--) pegs.get(1).push(disk);
            for (Backtracking.Move move : moves) {
                int disk = pegs.get(move.from()).pop();
                assertTrue(pegs.get(move.to()).isEmpty() || pegs.get(move.to()).peek() > disk);
                pegs.get(move.to()).push(disk);
            }
            assertEquals(n, pegs.get(3).size());
        }
    }
}
