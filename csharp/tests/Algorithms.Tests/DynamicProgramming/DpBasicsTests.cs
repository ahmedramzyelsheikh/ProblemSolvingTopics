using ProblemSolving.Algorithms.DynamicProgramming;

namespace ProblemSolving.Algorithms.Tests.DynamicProgramming;

public class DpBasicsTests
{
    [Fact]
    public void CoinSumsMatchExhaustiveSearch()
    {
        Assert.Equal(4, DpBasics.CountDiceSums(3, 1_000_000_007));
        Assert.Equal(3, DpBasics.MinCoins([1, 5, 7], 11));
        Assert.Equal(-1, DpBasics.MinCoins([4, 6], 7));
        Assert.Equal(8, DpBasics.CountOrderedCoinSums([2, 3, 5], 9, 1_000_000_007));
        Assert.Equal(3, DpBasics.CountCoinCombinations([2, 3, 5], 9, 1_000_000_007));
        Assert.Equal(5, DpBasics.MinDigitRemovals(27));
        Assert.Throws<ArgumentException>(() => DpBasics.MinCoins([0, 2], 5));
        var random = new Random(901);
        for (var iteration = 0; iteration < 200; iteration++)
        {
            var coins = Enumerable.Range(0, 1 + random.Next(4)).Select(_ => 1 + random.Next(7)).Distinct().Order().ToArray();
            var target = random.Next(25);
            long ordered = 0;
            var multisets = new HashSet<string>();
            var fewest = int.MaxValue;
            var used = new List<int>();
            void Search(int left)
            {
                if (left == 0)
                {
                    ordered++;
                    multisets.Add(string.Join(",", used.Order()));
                    fewest = Math.Min(fewest, used.Count);
                    return;
                }
                foreach (var c in coins)
                {
                    if (c > left) continue;
                    used.Add(c);
                    Search(left - c);
                    used.RemoveAt(used.Count - 1);
                }
            }
            Search(target);
            Assert.Equal(ordered, DpBasics.CountOrderedCoinSums(coins, target, long.MaxValue));
            Assert.Equal(multisets.Count, DpBasics.CountCoinCombinations(coins, target, long.MaxValue));
            Assert.Equal(fewest == int.MaxValue ? -1 : fewest, DpBasics.MinCoins(coins, target));
        }
        var steps = new int[201];
        for (var x = 1; x <= 200; x++)
            steps[x] = x.ToString().Where(ch => ch != '0').Min(ch => steps[x - (ch - '0')] + 1);
        for (var n = 0; n <= 200; n++) Assert.Equal(steps[n], DpBasics.MinDigitRemovals(n));
    }
}
