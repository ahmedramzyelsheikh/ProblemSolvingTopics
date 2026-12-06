package algorithms.gametheory;

import java.util.List;

public final class Minimax {

    /** An explicit game tree: children.get(v) are the positions after each move; leaves carry value[v]. */
    public record GameTree(List<List<Integer>> children, int[] value) {
    }

    private static final int[][] LINES = {{0, 1, 2}, {3, 4, 5}, {6, 7, 8}, {0, 3, 6}, {1, 4, 7}, {2, 5, 8}, {0, 4, 8}, {2, 4, 6}};

    private Minimax() {
    }

    /** Plain minimax; visited[0] counts evaluated nodes. */
    public static int evaluate(GameTree tree, int node, boolean maximizing, long[] visited) {
        visited[0]++;
        if (tree.children().get(node).isEmpty()) return tree.value()[node];
        int best = maximizing ? Integer.MIN_VALUE : Integer.MAX_VALUE;
        for (int child : tree.children().get(node)) {
            int v = evaluate(tree, child, !maximizing, visited);
            best = maximizing ? Math.max(best, v) : Math.min(best, v);
        }
        return best;
    }

    /** Alpha-beta pruning: the minimax value, cutting subtrees once alpha ≥ beta. */
    public static int alphaBeta(GameTree tree, int node, int alpha, int beta, boolean maximizing, long[] visited) {
        visited[0]++;
        if (tree.children().get(node).isEmpty()) return tree.value()[node];
        int best = maximizing ? Integer.MIN_VALUE : Integer.MAX_VALUE;
        for (int child : tree.children().get(node)) {
            int v = alphaBeta(tree, child, alpha, beta, !maximizing, visited);
            if (maximizing) {
                best = Math.max(best, v);
                alpha = Math.max(alpha, best);
            } else {
                best = Math.min(best, v);
                beta = Math.min(beta, best);
            }
            if (alpha >= beta) break;
        }
        return best;
    }

    public static int ticTacToeValue(String board, char toMove) {
        return ticTacToeValue(board.toCharArray(), toMove, -1, 1);
    }

    /** Tic-tac-toe with alpha-beta: +1 X wins, 0 draw, −1 O wins. Board: 9 chars of 'X', 'O', '.'. */
    private static int ticTacToeValue(char[] board, char toMove, int alpha, int beta) {
        for (int[] l : LINES) {
            if (board[l[0]] != '.' && board[l[0]] == board[l[1]] && board[l[1]] == board[l[2]]) return board[l[0]] == 'X' ? 1 : -1;
        }
        boolean full = true;
        for (char c : board) full &= c != '.';
        if (full) return 0;
        boolean maximizing = toMove == 'X';
        int best = maximizing ? -2 : 2;
        for (int cell = 0; cell < 9; cell++) {
            if (board[cell] != '.') continue;
            board[cell] = toMove;
            int v = ticTacToeValue(board, maximizing ? 'O' : 'X', alpha, beta);
            board[cell] = '.';
            if (maximizing) {
                best = Math.max(best, v);
                alpha = Math.max(alpha, v);
            } else {
                best = Math.min(best, v);
                beta = Math.min(beta, v);
            }
            if (alpha >= beta) break;
        }
        return best;
    }

    /** "Take a number from either end": first player's total minus the second's, with best play, O(n²). */
    public static long endGameDifference(long[] a) {
        int n = a.length;
        if (n == 0) return 0;
        long[][] best = new long[n][n];
        for (int i = n - 1; i >= 0; i--) {
            best[i][i] = a[i];
            for (int j = i + 1; j < n; j++) best[i][j] = Math.max(a[i] - best[i + 1][j], a[j] - best[i][j - 1]);
        }
        return best[0][n - 1];
    }
}
