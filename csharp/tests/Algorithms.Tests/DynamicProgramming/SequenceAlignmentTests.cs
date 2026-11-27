using ProblemSolving.Algorithms.DynamicProgramming;

namespace ProblemSolving.Algorithms.Tests.DynamicProgramming;

public class SequenceAlignmentTests
{
    private static bool IsSubsequence(string small, string big)
    {
        var i = 0;
        foreach (var ch in big)
            if (i < small.Length && small[i] == ch) i++;
        return i == small.Length;
    }

    private static int BruteEdit(string a, string b)
    {
        if (a.Length == 0) return b.Length;
        if (b.Length == 0) return a.Length;
        if (a[0] == b[0]) return BruteEdit(a[1..], b[1..]);
        return 1 + Math.Min(BruteEdit(a[1..], b[1..]), Math.Min(BruteEdit(a[1..], b), BruteEdit(a, b[1..])));
    }

    [Fact]
    public void LcsAndEditDistanceMatchBruteForce()
    {
        Assert.Equal(4, SequenceAlignment.LcsLength("ABCBDAB", "BDCABA"));
        Assert.Equal("GTAB", SequenceAlignment.LcsString("AGGTAB", "GXTXAYB"));
        Assert.Equal(2, SequenceAlignment.EditDistance("LOVE", "MOVIE"));
        Assert.Equal(3, SequenceAlignment.EditDistance("", "abc"));
        Assert.Equal(4, SequenceAlignment.LongestPalindromicSubsequence("bbbab"));
        var random = new Random(904);
        string RandomString() => new(Enumerable.Range(0, random.Next(9)).Select(_ => (char)('a' + random.Next(3))).ToArray());
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var a = RandomString();
            var b = RandomString();
            var best = 0;
            for (var mask = 0; mask < 1 << a.Length; mask++)
            {
                var sub = new string(Enumerable.Range(0, a.Length).Where(i => (mask >> i & 1) == 1).Select(i => a[i]).ToArray());
                if (IsSubsequence(sub, b)) best = Math.Max(best, sub.Length);
            }
            Assert.Equal(best, SequenceAlignment.LcsLength(a, b));
            var common = SequenceAlignment.LcsString(a, b);
            Assert.Equal(best, common.Length);
            Assert.True(IsSubsequence(common, a) && IsSubsequence(common, b));
            Assert.Equal(BruteEdit(a, b), SequenceAlignment.EditDistance(a, b));
        }
    }
}
