namespace ProblemSolving.Algorithms.GameTheory;

/// <summary>An explicit game tree: Children[v] are the positions after each move; leaves carry Value.</summary>
public sealed record GameTree(IReadOnlyList<IReadOnlyList<int>> Children, IReadOnlyList<int> Value);

public static class Minimax
{
    private static readonly int[][] Lines = [[0, 1, 2], [3, 4, 5], [6, 7, 8], [0, 3, 6], [1, 4, 7], [2, 5, 8], [0, 4, 8], [2, 4, 6]];

    /// <summary>Plain minimax; visited counts evaluated nodes.</summary>
    public static int Evaluate(GameTree tree, int node, bool maximizing, ref long visited)
    {
        visited++;
        if (tree.Children[node].Count == 0) return tree.Value[node];
        var best = maximizing ? int.MinValue : int.MaxValue;
        foreach (var child in tree.Children[node])
        {
            var v = Evaluate(tree, child, !maximizing, ref visited);
            best = maximizing ? Math.Max(best, v) : Math.Min(best, v);
        }
        return best;
    }

    /// <summary>Alpha-beta pruning: the minimax value, cutting subtrees once alpha ≥ beta.</summary>
    public static int AlphaBeta(GameTree tree, int node, int alpha, int beta, bool maximizing, ref long visited)
    {
        visited++;
        if (tree.Children[node].Count == 0) return tree.Value[node];
        var best = maximizing ? int.MinValue : int.MaxValue;
        foreach (var child in tree.Children[node])
        {
            var v = AlphaBeta(tree, child, alpha, beta, !maximizing, ref visited);
            if (maximizing)
            {
                best = Math.Max(best, v);
                alpha = Math.Max(alpha, best);
            }
            else
            {
                best = Math.Min(best, v);
                beta = Math.Min(beta, best);
            }
            if (alpha >= beta) break;
        }
        return best;
    }

    /// <summary>Tic-tac-toe with alpha-beta: +1 X wins, 0 draw, −1 O wins. Board: 9 chars of 'X', 'O', '.'.</summary>
    public static int TicTacToeValue(string board, char toMove, int alpha = -1, int beta = 1)
    {
        foreach (var l in Lines)
        {
            if (board[l[0]] != '.' && board[l[0]] == board[l[1]] && board[l[1]] == board[l[2]]) return board[l[0]] == 'X' ? 1 : -1;
        }
        if (!board.Contains('.')) return 0;
        var maximizing = toMove == 'X';
        var best = maximizing ? -2 : 2;
        var cells = board.ToCharArray();
        for (var cell = 0; cell < 9; cell++)
        {
            if (cells[cell] != '.') continue;
            cells[cell] = toMove;
            var v = TicTacToeValue(new string(cells), maximizing ? 'O' : 'X', alpha, beta);
            cells[cell] = '.';
            if (maximizing)
            {
                best = Math.Max(best, v);
                alpha = Math.Max(alpha, v);
            }
            else
            {
                best = Math.Min(best, v);
                beta = Math.Min(beta, v);
            }
            if (alpha >= beta) break;
        }
        return best;
    }

    /// <summary>"Take a number from either end": first player's total minus the second's, with best play, O(n²).</summary>
    public static long EndGameDifference(IReadOnlyList<long> a)
    {
        var n = a.Count;
        if (n == 0) return 0;
        var best = new long[n, n];
        for (var i = n - 1; i >= 0; i--)
        {
            best[i, i] = a[i];
            for (var j = i + 1; j < n; j++) best[i, j] = Math.Max(a[i] - best[i + 1, j], a[j] - best[i, j - 1]);
        }
        return best[0, n - 1];
    }
}
