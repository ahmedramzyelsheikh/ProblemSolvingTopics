namespace ProblemSolving.Algorithms.GameTheory;

public static class Misere
{
    /// <summary>
    /// Misère Nim (whoever takes the last stone loses): with all heaps ≤ 1 the player to move wins exactly when the
    /// number of 1-heaps is even; otherwise the normal rule (XOR ≠ 0) holds.
    /// </summary>
    public static bool NimFirstPlayerWins(IReadOnlyList<long> heaps)
    {
        var x = heaps.Aggregate(0L, (acc, h) => acc ^ h);
        return heaps.Any(h => h > 1) ? x != 0 : heaps.Count(h => h == 1) % 2 == 0;
    }

    /// <summary>Retrograde analysis under misère play: a position with no moves is a win for the player to move.</summary>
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
            outcome[v] = Outcome.Win;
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

    /// <summary>Misère subtraction game: win[i] for heap sizes 0 .. n (no move possible = win).</summary>
    public static bool[] SubtractionGame(int n, IReadOnlyList<int> moves)
    {
        var win = new bool[n + 1];
        for (var i = 0; i <= n; i++)
        {
            var options = moves.Where(m => m <= i).ToList();
            win[i] = options.Count == 0 || options.Any(m => !win[i - m]);
        }
        return win;
    }
}
