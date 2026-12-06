using ProblemSolving.Algorithms.GameTheory;

namespace ProblemSolving.Algorithms.Tests.GameTheory;

public class SpragueGrundyTests
{
    private static bool BrutePair(int a, int b, IReadOnlyList<int> moves, Dictionary<(int, int), bool> memo)
    {
        if (memo.TryGetValue((a, b), out var known)) return known;
        var win = moves.Any(m => (m <= a && !BrutePair(a - m, b, moves, memo)) || (m <= b && !BrutePair(a, b - m, moves, memo)));
        return memo[(a, b)] = win;
    }

    private static bool BruteSplit(List<int> heaps, Dictionary<string, bool> memo)
    {
        heaps.Sort();
        var key = string.Join(',', heaps);
        if (memo.TryGetValue(key, out var known)) return known;
        var win = false;
        for (var i = 0; i < heaps.Count && !win; i++)
        {
            for (var a = 1; 2 * a < heaps[i] && !win; a++)
            {
                var next = new List<int>(heaps) { heaps[i] - a };
                next[i] = a;
                win = !BruteSplit(next, memo);
            }
        }
        return memo[key] = win;
    }

    [Fact]
    public void MexAndSimpleGames()
    {
        Assert.Equal(0, SpragueGrundy.Mex([]));
        Assert.Equal(2, SpragueGrundy.Mex([0, 1, 3]));
        Assert.Equal([0, 1, 2, 3, 0, 1, 2, 3, 0], SpragueGrundy.Subtraction(8, [1, 2, 3]));
        Assert.Equal([0, 0, 0, 1, 0, 2, 1, 0, 2], SpragueGrundy.SplitGame(8));
    }

    [Fact]
    public void ZeroMeansLosingAndSumsFollowXor()
    {
        var random = new Random(13201);
        for (var iteration = 0; iteration < 60; iteration++)
        {
            var moves = Enumerable.Range(1, 5).Where(_ => random.Next(2) == 1).ToList();
            var g = SpragueGrundy.Subtraction(15, moves);
            var win = GameStates.SubtractionGame(15, moves);
            for (var i = 0; i <= 15; i++) Assert.Equal(win[i], g[i] != 0);
            var memo = new Dictionary<(int, int), bool>();
            for (var a = 0; a <= 15; a++)
            {
                for (var b = 0; b <= 15; b++) Assert.Equal(BrutePair(a, b, moves, memo), SpragueGrundy.SumFirstPlayerWins([g[a], g[b]]));
            }
        }
    }

    [Fact]
    public void RandomDagsAndGrundysGame()
    {
        var random = new Random(13202);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var n = 1 + random.Next(15);
            IReadOnlyList<IReadOnlyList<int>> moves = Enumerable.Range(0, n)
                .Select(v => (IReadOnlyList<int>)Enumerable.Range(0, v).Where(_ => random.Next(3) == 0).ToList()).ToList();
            var g = SpragueGrundy.OfDag(moves);
            for (var v = 0; v < n; v++) Assert.Equal(SpragueGrundy.Mex(moves[v].Select(u => g[u])), g[v]);
            var outcome = GameStates.RetrogradeAnalysis(moves);
            for (var v = 0; v < n; v++) Assert.Equal(outcome[v] == Outcome.Win, g[v] != 0);
        }
        var split = SpragueGrundy.SplitGame(14);
        var memo = new Dictionary<string, bool>();
        for (var a = 1; a <= 14; a++)
        {
            Assert.Equal(BruteSplit([a], memo), split[a] != 0);
            for (var b = 1; b <= 9; b++) Assert.Equal(BruteSplit([a, b], memo), SpragueGrundy.SumFirstPlayerWins([split[a], split[b]]));
        }
    }
}
