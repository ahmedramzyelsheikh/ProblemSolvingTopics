using ProblemSolving.Algorithms.CoreTechniques;

namespace ProblemSolving.Algorithms.Tests.CoreTechniques;

public class BacktrackingTests
{
    [Fact]
    public void SubsetsListsAllSubsets()
    {
        var all = Backtracking.Subsets([1, 2, 3]);
        Assert.Equal(8, all.Count);
        Assert.Empty(all[0]);
        Assert.Equal([1L, 2, 3], all[^1]);
        Assert.Equal(8, all.Select(s => string.Join(',', s)).Distinct().Count());
        Assert.Single(Backtracking.Subsets([]));
    }

    [Fact]
    public void UniquePermutationsAreSortedAndDistinct()
    {
        Assert.Equal(20, Backtracking.UniquePermutations("aabac").Count);
        Assert.Equal(["aab", "aba", "baa"], Backtracking.UniquePermutations("aba"));
        Assert.Equal([""], Backtracking.UniquePermutations(""));
        var random = new Random(51);
        for (var iteration = 0; iteration < 100; iteration++)
        {
            var s = new string(Enumerable.Range(0, random.Next(7)).Select(_ => (char)('a' + random.Next(3))).ToArray());
            var expected = new SortedSet<string>(StringComparer.Ordinal);
            void All(string prefix, string rest)
            {
                if (rest.Length == 0) expected.Add(prefix);
                for (var i = 0; i < rest.Length; i++) All(prefix + rest[i], rest.Remove(i, 1));
            }
            All("", s);
            Assert.Equal(expected.ToList(), Backtracking.UniquePermutations(s));
        }
    }

    [Fact]
    public void CombinationsInLexicographicOrder()
    {
        var c = Backtracking.Combinations(4, 2);
        Assert.Equal(["1,2", "1,3", "1,4", "2,3", "2,4", "3,4"], c.Select(x => string.Join(',', x)));
        Assert.Single(Backtracking.Combinations(5, 0));
        Assert.Equal(184756, Backtracking.Combinations(20, 10).Count);
        Assert.Throws<ArgumentOutOfRangeException>(() => Backtracking.Combinations(2, 3));
    }

    [Fact]
    public void CombinationSumWithUnlimitedReuse()
    {
        Assert.Equal(["2,2,3", "7"], Backtracking.CombinationSum([2, 3, 6, 7], 7).Select(x => string.Join(',', x)));
        Assert.Equal(["2,2,2,2", "2,3,3", "3,5"], Backtracking.CombinationSum([2, 3, 5], 8).Select(x => string.Join(',', x)));
        Assert.Empty(Backtracking.CombinationSum([2], 1));
        Assert.Equal(["3,3"], Backtracking.CombinationSum([3, 3, 3], 6).Select(x => string.Join(',', x)));
    }

    [Fact]
    public void NQueensWithBlockedSquares()
    {
        long[] known = [1, 1, 0, 0, 2, 10, 4, 40, 92, 352, 724];
        for (var n = 1; n <= 10; n++)
            Assert.Equal(known[n], Backtracking.CountQueens(Enumerable.Repeat(new string('.', n), n).ToArray()));
        string[] csesSample = ["........", "........", "..*.....", "........", "........", ".....**.", "...*....", "........"];
        Assert.Equal(65, Backtracking.CountQueens(csesSample));
    }

    [Fact]
    public void SudokuSolver()
    {
        var grid = new int[,]
        {
            { 5, 3, 0, 0, 7, 0, 0, 0, 0 },
            { 6, 0, 0, 1, 9, 5, 0, 0, 0 },
            { 0, 9, 8, 0, 0, 0, 0, 6, 0 },
            { 8, 0, 0, 0, 6, 0, 0, 0, 3 },
            { 4, 0, 0, 8, 0, 3, 0, 0, 1 },
            { 7, 0, 0, 0, 2, 0, 0, 0, 6 },
            { 0, 6, 0, 0, 0, 0, 2, 8, 0 },
            { 0, 0, 0, 4, 1, 9, 0, 0, 5 },
            { 0, 0, 0, 0, 8, 0, 0, 7, 9 },
        };
        var original = (int[,])grid.Clone();
        Assert.True(Backtracking.SolveSudoku(grid));
        for (var i = 0; i < 9; i++)
        {
            Assert.Equal(9, Enumerable.Range(0, 9).Select(c => grid[i, c]).Distinct().Count());
            Assert.Equal(9, Enumerable.Range(0, 9).Select(r => grid[r, i]).Distinct().Count());
            Assert.Equal(9, Enumerable.Range(0, 9).Select(k => grid[i / 3 * 3 + k / 3, i % 3 * 3 + k % 3]).Distinct().Count());
            for (var c = 0; c < 9; c++)
                if (original[i, c] != 0) Assert.Equal(original[i, c], grid[i, c]);
        }
        var invalid = new int[9, 9];
        invalid[0, 0] = 5;
        invalid[0, 1] = 5;
        Assert.False(Backtracking.SolveSudoku(invalid));
        Assert.Equal(0, invalid[0, 2]);
    }

    [Fact]
    public void TowerOfHanoiNeedsTwoToTheNMinusOneLegalMoves()
    {
        for (var n = 0; n <= 10; n++)
        {
            var moves = Backtracking.TowerOfHanoi(n);
            Assert.Equal((1 << n) - 1, moves.Count);
            var pegs = Enumerable.Range(0, 4).Select(_ => new Stack<int>()).ToArray();
            for (var disk = n; disk >= 1; disk--) pegs[1].Push(disk);
            foreach (var (from, to) in moves)
            {
                var disk = pegs[from].Pop();
                Assert.True(pegs[to].Count == 0 || pegs[to].Peek() > disk);
                pegs[to].Push(disk);
            }
            Assert.Equal(n, pegs[3].Count);
        }
    }
}
