using ProblemSolving.Algorithms.GameTheory;

namespace ProblemSolving.Algorithms.Tests.GameTheory;

public class MisereTests
{
    private static readonly Dictionary<string, bool> Memo = [];

    private static bool BruteNim(long[] heaps)
    {
        var key = string.Join(',', heaps);
        if (Memo.TryGetValue(key, out var known)) return known;
        var anyMove = false;
        var win = false;
        for (var i = 0; i < heaps.Length && !win; i++)
        {
            for (long take = 1; take <= heaps[i] && !win; take++)
            {
                anyMove = true;
                var next = (long[])heaps.Clone();
                next[i] -= take;
                win = !BruteNim(next);
            }
        }
        return Memo[key] = !anyMove || win;
    }

    private static bool BruteSubtraction(int n, IReadOnlyList<int> moves)
    {
        var options = moves.Where(m => m <= n).ToList();
        return options.Count == 0 || options.Any(m => !BruteSubtraction(n - m, moves));
    }

    private static Outcome[] FixedPoint(IReadOnlyList<IReadOnlyList<int>> moves)
    {
        var value = moves.Select(list => list.Count == 0 ? Outcome.Win : Outcome.Draw).ToArray();
        var changed = true;
        while (changed)
        {
            changed = false;
            for (var v = 0; v < moves.Count; v++)
            {
                if (value[v] != Outcome.Draw) continue;
                if (moves[v].Any(u => value[u] == Outcome.Lose)) value[v] = Outcome.Win;
                else if (moves[v].All(u => value[u] == Outcome.Win)) value[v] = Outcome.Lose;
                changed |= value[v] != Outcome.Draw;
            }
        }
        return value;
    }

    [Fact]
    public void MisereNim()
    {
        Assert.True(Misere.NimFirstPlayerWins([1, 1]));
        Assert.False(Misere.NimFirstPlayerWins([1, 1, 1]));
        Assert.False(Misere.NimFirstPlayerWins([2, 2]));
        var random = new Random(13301);
        for (var iteration = 0; iteration < 500; iteration++)
        {
            var heaps = Enumerable.Range(0, 1 + random.Next(4)).Select(_ => (long)random.Next(5)).ToArray();
            Assert.Equal(BruteNim(heaps), Misere.NimFirstPlayerWins(heaps));
        }
    }

    [Fact]
    public void SubtractionGamesAndRetrograde()
    {
        var random = new Random(13302);
        for (var iteration = 0; iteration < 100; iteration++)
        {
            var moves = Enumerable.Range(1, 5).Where(_ => random.Next(2) == 1).ToList();
            var win = Misere.SubtractionGame(18, moves);
            for (var i = 0; i <= 18; i++) Assert.Equal(BruteSubtraction(i, moves), win[i]);
        }
        for (var iteration = 0; iteration < 500; iteration++)
        {
            var n = 1 + random.Next(12);
            var lists = Enumerable.Range(0, n).Select(_ => new List<int>()).ToArray();
            for (var i = random.Next(25); i > 0; i--) lists[random.Next(n)].Add(random.Next(n));
            Assert.Equal(FixedPoint(lists), Misere.RetrogradeAnalysis(lists));
        }
    }
}
