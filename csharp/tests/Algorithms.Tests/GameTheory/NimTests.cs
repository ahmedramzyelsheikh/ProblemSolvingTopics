using ProblemSolving.Algorithms.GameTheory;

namespace ProblemSolving.Algorithms.Tests.GameTheory;

public class NimTests
{
    private static readonly Dictionary<string, bool> NimMemo = [];
    private static readonly Dictionary<string, bool> StairMemo = [];

    private static bool BruteNim(long[] heaps)
    {
        var key = string.Join(',', heaps);
        if (NimMemo.TryGetValue(key, out var known)) return known;
        var win = false;
        for (var i = 0; i < heaps.Length && !win; i++)
        {
            for (long take = 1; take <= heaps[i] && !win; take++)
            {
                var next = (long[])heaps.Clone();
                next[i] -= take;
                win = !BruteNim(next);
            }
        }
        return NimMemo[key] = win;
    }

    private static bool BruteStaircase(long[] stairs)
    {
        var key = string.Join(',', stairs);
        if (StairMemo.TryGetValue(key, out var known)) return known;
        var win = false;
        for (var k = 1; k < stairs.Length && !win; k++)
        {
            for (long take = 1; take <= stairs[k] && !win; take++)
            {
                var next = (long[])stairs.Clone();
                next[k] -= take;
                next[k - 1] += take;
                win = !BruteStaircase(next);
            }
        }
        return StairMemo[key] = win;
    }

    [Fact]
    public void BoutonAndWinningMoves()
    {
        Assert.Equal(2, Nim.NimSum([3, 4, 5]));
        Assert.False(Nim.FirstPlayerWins([1, 2, 3]));
        Assert.Equal((0, 1L), Nim.WinningMove([3, 4, 5]));
        var random = new Random(13101);
        for (var iteration = 0; iteration < 500; iteration++)
        {
            var heaps = Enumerable.Range(0, 1 + random.Next(4)).Select(_ => (long)random.Next(6)).ToArray();
            var expected = BruteNim(heaps);
            Assert.Equal(expected, Nim.FirstPlayerWins(heaps));
            var move = Nim.WinningMove(heaps);
            Assert.Equal(expected, move.HasValue);
            if (move is not { } m) continue;
            var next = (long[])heaps.Clone();
            Assert.True(m.NewSize < next[m.Heap]);
            next[m.Heap] = m.NewSize;
            Assert.False(BruteNim(next));
        }
    }

    [Fact]
    public void StaircaseIsNimOnEvenStairs()
    {
        var random = new Random(13102);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var stairs = Enumerable.Range(0, 1 + random.Next(4)).Select(_ => (long)random.Next(4)).ToArray();
            Assert.Equal(BruteStaircase(stairs), Nim.StaircaseFirstPlayerWins(stairs));
        }
    }
}
