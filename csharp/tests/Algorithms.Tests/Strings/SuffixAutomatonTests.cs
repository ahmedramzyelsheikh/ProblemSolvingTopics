using ProblemSolving.Algorithms.Strings;

namespace ProblemSolving.Algorithms.Tests.Strings;

public class SuffixAutomatonTests
{
    [Fact]
    public void Abcbc()
    {
        var sam = new SuffixAutomaton("abcbc");
        Assert.Equal(8, sam.Size);
        Assert.Equal(12, sam.CountDistinctSubstrings());
        Assert.Equal(2, sam.CountOccurrences("bc"));
        Assert.Equal(2, sam.FirstOccurrence("cb"));
        Assert.False(sam.Contains("ca"));
    }

    [Fact]
    public void QueriesMatchBruteForce()
    {
        var random = new Random(7001);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var alphabet = 1 + random.Next(3);
            var s = StringHashTests.RandomString(random, random.Next(30), alphabet);
            var sam = new SuffixAutomaton(s, alphabet);
            Assert.True(sam.Size <= Math.Max(2, 2 * s.Length - 1));
            var all = new HashSet<string>();
            for (var i = 0; i < s.Length; i++)
            {
                for (var len = 1; i + len <= s.Length; len++) all.Add(s.Substring(i, len));
            }
            Assert.Equal(all.Count, sam.CountDistinctSubstrings());
            for (var query = 0; query < 20; query++)
            {
                var pattern = StringHashTests.RandomString(random, 1 + random.Next(4), alphabet);
                long occurrences = 0;
                var first = -1;
                for (var i = 0; i + pattern.Length <= s.Length; i++)
                {
                    if (string.CompareOrdinal(s, i, pattern, 0, pattern.Length) != 0) continue;
                    occurrences++;
                    if (first < 0) first = i;
                }
                Assert.Equal(occurrences > 0, sam.Contains(pattern));
                Assert.Equal(occurrences, sam.CountOccurrences(pattern));
                Assert.Equal(first, sam.FirstOccurrence(pattern));
            }
            var t = StringHashTests.RandomString(random, random.Next(30), alphabet);
            var best = 0;
            for (var i = 0; i < t.Length; i++)
            {
                for (var len = 1; i + len <= t.Length; len++)
                {
                    if (all.Contains(t.Substring(i, len))) best = Math.Max(best, len);
                }
            }
            Assert.Equal(best, sam.LongestCommonSubstring(t));
        }
    }
}
