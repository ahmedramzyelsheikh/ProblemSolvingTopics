using ProblemSolving.Algorithms.GameTheory;

namespace ProblemSolving.Algorithms.Tests.GameTheory;

public class MinimaxTests
{
    private static GameTree RandomTree(Random random, int depth, int branching)
    {
        var children = new List<List<int>>();
        var value = new List<int>();
        int Build(int level)
        {
            var id = children.Count;
            children.Add([]);
            value.Add(random.Next(-20, 21));
            if (level == depth) return id;
            for (var k = 1 + random.Next(branching); k > 0; k--) children[id].Add(Build(level + 1));
            return id;
        }
        Build(0);
        return new GameTree(children, value);
    }

    private static int TicTacToeMinimax(char[] board, char toMove)
    {
        int[][] lines = [[0, 1, 2], [3, 4, 5], [6, 7, 8], [0, 3, 6], [1, 4, 7], [2, 5, 8], [0, 4, 8], [2, 4, 6]];
        foreach (var l in lines)
        {
            if (board[l[0]] != '.' && board[l[0]] == board[l[1]] && board[l[1]] == board[l[2]]) return board[l[0]] == 'X' ? 1 : -1;
        }
        if (!board.Contains('.')) return 0;
        var best = toMove == 'X' ? -2 : 2;
        for (var cell = 0; cell < 9; cell++)
        {
            if (board[cell] != '.') continue;
            board[cell] = toMove;
            var v = TicTacToeMinimax(board, toMove == 'X' ? 'O' : 'X');
            board[cell] = '.';
            best = toMove == 'X' ? Math.Max(best, v) : Math.Min(best, v);
        }
        return best;
    }

    private static long BruteEndGame(IReadOnlyList<long> a, int i, int j) =>
        i > j ? 0 : Math.Max(a[i] - BruteEndGame(a, i + 1, j), a[j] - BruteEndGame(a, i, j - 1));

    [Fact]
    public void AlphaBetaMatchesMinimax()
    {
        var random = new Random(13401);
        long totalPlain = 0, totalPruned = 0;
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var tree = RandomTree(random, 1 + random.Next(6), 1 + random.Next(4));
            long plain = 0, pruned = 0;
            var expected = Minimax.Evaluate(tree, 0, iteration % 2 == 0, ref plain);
            Assert.Equal(expected, Minimax.AlphaBeta(tree, 0, int.MinValue, int.MaxValue, iteration % 2 == 0, ref pruned));
            Assert.True(pruned <= plain);
            totalPlain += plain;
            totalPruned += pruned;
        }
        Assert.True(totalPruned < totalPlain);
    }

    [Fact]
    public void TicTacToe()
    {
        Assert.Equal(0, Minimax.TicTacToeValue(".........", 'X'));
        Assert.Equal(1, Minimax.TicTacToeValue("XX.OO....", 'X'));
        Assert.Equal(-1, Minimax.TicTacToeValue("XX.OO....", 'O'));
        var random = new Random(13402);
        for (var iteration = 0; iteration < 200; iteration++)
        {
            var board = ".........".ToCharArray();
            var toMove = 'X';
            for (var k = random.Next(6); k > 0; k--)
            {
                int cell;
                do cell = random.Next(9);
                while (board[cell] != '.');
                board[cell] = toMove;
                toMove = toMove == 'X' ? 'O' : 'X';
            }
            Assert.Equal(TicTacToeMinimax((char[])board.Clone(), toMove), Minimax.TicTacToeValue(new string(board), toMove));
        }
    }

    [Fact]
    public void TakeFromEitherEnd()
    {
        Assert.Equal(-2, Minimax.EndGameDifference([1, 5, 2]));
        Assert.Equal(222, Minimax.EndGameDifference([1, 5, 233, 7]));
        var random = new Random(13403);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var a = Enumerable.Range(0, random.Next(13)).Select(_ => (long)random.Next(-5, 16)).ToArray();
            Assert.Equal(BruteEndGame(a, 0, a.Length - 1), Minimax.EndGameDifference(a));
        }
    }
}
