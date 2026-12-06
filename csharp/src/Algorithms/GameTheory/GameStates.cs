namespace ProblemSolving.Algorithms.GameTheory;

public enum Outcome
{
    Lose = 0,
    Win = 1,
    Draw = 2,
}

public static class GameStates
{
    /// <summary>Subtraction game: win[i] = the player to move from i wins (who cannot move loses).</summary>
    public static bool[] SubtractionGame(int n, IReadOnlyList<int> moves)
    {
        var win = new bool[n + 1];
        for (var i = 0; i <= n; i++) win[i] = moves.Any(m => m <= i && !win[i - m]);
        return win;
    }

    /// <summary>
    /// Retrograde analysis of a game graph (cycles allowed): a position with no moves is lost; win if some move reaches
    /// a lost position, lose if every move reaches a won one; undecided positions are draws. O(V + E).
    /// </summary>
    public static Outcome[] RetrogradeAnalysis(IReadOnlyList<IReadOnlyList<int>> moves)
    {
        var n = moves.Count;
        var back = Enumerable.Range(0, n).Select(_ => new List<int>()).ToArray();
        var remaining = new int[n];
        for (var v = 0; v < n; v++)
        {
            remaining[v] = moves[v].Count;
            foreach (var u in moves[v]) back[u].Add(v);
        }
        var outcome = Enumerable.Repeat(Outcome.Draw, n).ToArray();
        var decided = new bool[n];
        var queue = new Queue<int>();
        for (var v = 0; v < n; v++)
        {
            if (remaining[v] != 0) continue;
            outcome[v] = Outcome.Lose;
            decided[v] = true;
            queue.Enqueue(v);
        }
        while (queue.Count > 0)
        {
            var v = queue.Dequeue();
            foreach (var u in back[v])
            {
                if (decided[u]) continue;
                if (outcome[v] == Outcome.Lose) outcome[u] = Outcome.Win;
                else if (--remaining[u] == 0) outcome[u] = Outcome.Lose;
                else continue;
                decided[u] = true;
                queue.Enqueue(u);
            }
        }
        return outcome;
    }
}
