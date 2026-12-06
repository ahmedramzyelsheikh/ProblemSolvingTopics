package algorithms.gametheory;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertTrue;

import algorithms.gametheory.Minimax.GameTree;
import java.util.ArrayList;
import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class MinimaxTest {

    private static final int[][] LINES = {{0, 1, 2}, {3, 4, 5}, {6, 7, 8}, {0, 3, 6}, {1, 4, 7}, {2, 5, 8}, {0, 4, 8}, {2, 4, 6}};

    private static int build(Random random, List<List<Integer>> children, List<Integer> value, int level, int depth, int branching) {
        int id = children.size();
        children.add(new ArrayList<>());
        value.add(random.nextInt(41) - 20);
        if (level == depth) return id;
        int count = 1 + random.nextInt(branching);
        for (int k = 0; k < count; k++) {
            int child = build(random, children, value, level + 1, depth, branching);
            children.get(id).add(child);
        }
        return id;
    }

    private static int ticTacToeMinimax(char[] board, char toMove) {
        for (int[] l : LINES) {
            if (board[l[0]] != '.' && board[l[0]] == board[l[1]] && board[l[1]] == board[l[2]]) return board[l[0]] == 'X' ? 1 : -1;
        }
        boolean full = true;
        for (char c : board) full &= c != '.';
        if (full) return 0;
        int best = toMove == 'X' ? -2 : 2;
        for (int cell = 0; cell < 9; cell++) {
            if (board[cell] != '.') continue;
            board[cell] = toMove;
            int v = ticTacToeMinimax(board, toMove == 'X' ? 'O' : 'X');
            board[cell] = '.';
            best = toMove == 'X' ? Math.max(best, v) : Math.min(best, v);
        }
        return best;
    }

    private static long bruteEndGame(long[] a, int i, int j) {
        if (i > j) return 0;
        return Math.max(a[i] - bruteEndGame(a, i + 1, j), a[j] - bruteEndGame(a, i, j - 1));
    }

    @Test
    void alphaBetaMatchesMinimax() {
        Random random = new Random(13401);
        long totalPlain = 0;
        long totalPruned = 0;
        for (int iteration = 0; iteration < 300; iteration++) {
            List<List<Integer>> children = new ArrayList<>();
            List<Integer> values = new ArrayList<>();
            build(random, children, values, 0, 1 + random.nextInt(6), 1 + random.nextInt(4));
            GameTree tree = new GameTree(children, values.stream().mapToInt(Integer::intValue).toArray());
            long[] plain = {0};
            long[] pruned = {0};
            int expected = Minimax.evaluate(tree, 0, iteration % 2 == 0, plain);
            assertEquals(expected, Minimax.alphaBeta(tree, 0, Integer.MIN_VALUE, Integer.MAX_VALUE, iteration % 2 == 0, pruned));
            assertTrue(pruned[0] <= plain[0]);
            totalPlain += plain[0];
            totalPruned += pruned[0];
        }
        assertTrue(totalPruned < totalPlain);
    }

    @Test
    void ticTacToe() {
        assertEquals(0, Minimax.ticTacToeValue(".........", 'X'));
        assertEquals(1, Minimax.ticTacToeValue("XX.OO....", 'X'));
        assertEquals(-1, Minimax.ticTacToeValue("XX.OO....", 'O'));
        Random random = new Random(13402);
        for (int iteration = 0; iteration < 200; iteration++) {
            char[] board = ".........".toCharArray();
            char toMove = 'X';
            int moves = random.nextInt(6);
            for (int k = 0; k < moves; k++) {
                int cell;
                do cell = random.nextInt(9);
                while (board[cell] != '.');
                board[cell] = toMove;
                toMove = toMove == 'X' ? 'O' : 'X';
            }
            assertEquals(ticTacToeMinimax(board.clone(), toMove), Minimax.ticTacToeValue(new String(board), toMove));
        }
    }

    @Test
    void takeFromEitherEnd() {
        assertEquals(-2, Minimax.endGameDifference(new long[] {1, 5, 2}));
        assertEquals(222, Minimax.endGameDifference(new long[] {1, 5, 233, 7}));
        Random random = new Random(13403);
        for (int iteration = 0; iteration < 300; iteration++) {
            long[] a = new long[random.nextInt(13)];
            for (int i = 0; i < a.length; i++) a[i] = random.nextInt(21) - 5;
            assertEquals(bruteEndGame(a, 0, a.length - 1), Minimax.endGameDifference(a));
        }
    }
}
