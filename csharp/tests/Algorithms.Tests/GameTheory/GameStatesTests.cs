using ProblemSolving.Algorithms.GameTheory;

namespace ProblemSolving.Algorithms.Tests.GameTheory;

public class GameStatesTests
{
    private static bool BruteSubtraction(int n, IReadOnlyList<int> moves) => moves.Any(m => m <= n && !BruteSubtraction(n - m, moves));

    private static Outcome[] FixedPoint(IReadOnlyList<IReadOnlyList<int>> moves)
    {
        var value = Enumerable.Repeat(Outcome.Draw, moves.Count).ToArray();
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
    public void SubtractionGames()
    {
        var take123 = GameStates.SubtractionGame(12, [1, 2, 3]);
        for (var i = 0; i <= 12; i++) Assert.Equal(i % 4 != 0, take123[i]);
        var random = new Random(13001);
        for (var iteration = 0; iteration < 100; iteration++)
        {
            var moves = Enumerable.Range(1, 6).Where(_ => random.Next(2) == 1).ToList();
            var win = GameStates.SubtractionGame(20, moves);
            for (var i = 0; i <= 20; i++) Assert.Equal(BruteSubtraction(i, moves), win[i]);
        }
    }

    [Fact]
    public void RetrogradeMatchesFixedPoint()
    {
        IReadOnlyList<IReadOnlyList<int>> example = [[1], [2], [0, 3], [], [4]];
        Assert.Equal([Outcome.Win, Outcome.Lose, Outcome.Win, Outcome.Lose, Outcome.Draw], GameStates.RetrogradeAnalysis(example));
        var random = new Random(13002);
        for (var iteration = 0; iteration < 500; iteration++)
        {
            var n = 1 + random.Next(12);
            var lists = Enumerable.Range(0, n).Select(_ => new List<int>()).ToArray();
            for (var i = random.Next(25); i > 0; i--) lists[random.Next(n)].Add(random.Next(n));
            Assert.Equal(FixedPoint(lists), GameStates.RetrogradeAnalysis(lists));
        }
    }
}
