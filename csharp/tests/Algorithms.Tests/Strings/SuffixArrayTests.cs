using ProblemSolving.Algorithms.Strings;

namespace ProblemSolving.Algorithms.Tests.Strings;

public class SuffixArrayTests
{
    [Fact]
    public void Banana()
    {
        Assert.Equal([5, 3, 1, 0, 4, 2], SuffixArray.Build("banana"));
        Assert.Equal([1, 3, 0, 0, 2], SuffixArray.Lcp("banana", SuffixArray.Build("banana")));
        Assert.Empty(SuffixArray.Build(""));
        Assert.Equal(15, SuffixArray.CountDistinctSubstrings("banana"));
    }

    [Fact]
    public void SuffixArrayLcpAndCountsMatchSorting()
    {
        var random = new Random(6001);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var s = StringHashTests.RandomString(random, 1 + random.Next(40), 1 + random.Next(3));
            var n = s.Length;
            var expected = Enumerable.Range(0, n).OrderBy(i => s[i..], StringComparer.Ordinal).ToArray();
            var sa = SuffixArray.Build(s);
            Assert.Equal(expected, sa);
            var lcp = SuffixArray.Lcp(s, sa);
            for (var i = 0; i + 1 < n; i++)
            {
                var k = 0;
                while (sa[i] + k < n && sa[i + 1] + k < n && s[sa[i] + k] == s[sa[i + 1] + k]) k++;
                Assert.Equal(k, lcp[i]);
            }
            var pattern = StringHashTests.RandomString(random, 1 + random.Next(3), 2);
            var occurrences = 0;
            for (var i = 0; i + pattern.Length <= n; i++)
            {
                if (string.CompareOrdinal(s, i, pattern, 0, pattern.Length) == 0) occurrences++;
            }
            Assert.Equal(occurrences, SuffixArray.CountOccurrences(s, sa, pattern));
        }
    }

    [Fact]
    public void DistinctKthAndLongestCommonSubstring()
    {
        var random = new Random(6002);
        for (var iteration = 0; iteration < 200; iteration++)
        {
            var s = StringHashTests.RandomString(random, 1 + random.Next(15), 2 + random.Next(2));
            var all = new SortedSet<string>(StringComparer.Ordinal);
            for (var i = 0; i < s.Length; i++)
            {
                for (var len = 1; i + len <= s.Length; len++) all.Add(s.Substring(i, len));
            }
            Assert.Equal(all.Count, SuffixArray.CountDistinctSubstrings(s));
            long k = 1;
            foreach (var t in all) Assert.Equal(t, SuffixArray.KthDistinctSubstring(s, k++));
            Assert.Equal("", SuffixArray.KthDistinctSubstring(s, k));

            var a = StringHashTests.RandomString(random, random.Next(15), 2);
            var b = StringHashTests.RandomString(random, random.Next(15), 2);
            var best = 0;
            for (var i = 0; i < a.Length; i++)
            {
                for (var j = 0; j < b.Length; j++)
                {
                    var len = 0;
                    while (i + len < a.Length && j + len < b.Length && a[i + len] == b[j + len]) len++;
                    best = Math.Max(best, len);
                }
            }
            Assert.Equal(best, SuffixArray.LongestCommonSubstring(a, b));
        }
    }
}
