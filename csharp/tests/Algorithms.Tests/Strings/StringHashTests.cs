using ProblemSolving.Algorithms.Strings;

namespace ProblemSolving.Algorithms.Tests.Strings;

public class StringHashTests
{
    internal static string RandomString(Random random, int length, int alphabet) =>
        new(Enumerable.Range(0, length).Select(_ => (char)('a' + random.Next(alphabet))).ToArray());

    [Fact]
    public void SubstringHashesAreEqualExactlyWhenSubstringsAre()
    {
        var random = new Random(1001);
        for (var iteration = 0; iteration < 100; iteration++)
        {
            var s = RandomString(random, 1 + random.Next(30), 2);
            var h = new StringHash(s);
            for (var l1 = 0; l1 < s.Length; l1++)
            {
                for (var r1 = l1 + 1; r1 <= s.Length; r1++)
                {
                    var l2 = random.Next(s.Length - (r1 - l1) + 1);
                    var r2 = l2 + (r1 - l1);
                    Assert.Equal(s[l1..r1] == s[l2..r2], h.Get(l1, r1) == h.Get(l2, r2));
                }
            }
        }
    }

    [Fact]
    public void RabinKarpFindsEveryOccurrence()
    {
        Assert.Equal([0, 2, 4], StringHash.RabinKarp("abababa", "aba"));
        Assert.Empty(StringHash.RabinKarp("abc", "abcd"));
        var random = new Random(1002);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var text = RandomString(random, random.Next(40), 2);
            var pattern = RandomString(random, 1 + random.Next(4), 2);
            var expected = new List<int>();
            for (var i = 0; i + pattern.Length <= text.Length; i++)
            {
                if (string.CompareOrdinal(text, i, pattern, 0, pattern.Length) == 0) expected.Add(i);
            }
            Assert.Equal(expected, StringHash.RabinKarp(text, pattern));
        }
    }

    [Fact]
    public void LongestCommonPrefixAndComparison()
    {
        var random = new Random(1003);
        for (var iteration = 0; iteration < 200; iteration++)
        {
            var s = RandomString(random, 1 + random.Next(40), 2);
            var h = new StringHash(s);
            for (var query = 0; query < 30; query++)
            {
                var i = random.Next(s.Length);
                var j = random.Next(s.Length);
                var expected = 0;
                while (Math.Max(i, j) + expected < s.Length && s[i + expected] == s[j + expected]) expected++;
                Assert.Equal(expected, h.LongestCommonPrefix(i, j));
                var r1 = i + 1 + random.Next(s.Length - i);
                var r2 = j + 1 + random.Next(s.Length - j);
                var naive = Math.Sign(string.CompareOrdinal(s[i..r1], s[j..r2]));
                Assert.Equal(naive, h.CompareSubstrings(s, i, r1, j, r2));
            }
        }
    }

    [Fact]
    public void LongestRepeatedSubstring()
    {
        Assert.Equal(3, StringHash.LongestRepeatedSubstring("banana"));
        Assert.Equal(0, StringHash.LongestRepeatedSubstring("abcd"));
        Assert.Equal(3, StringHash.LongestRepeatedSubstring("aaaa"));
        var random = new Random(1004);
        for (var iteration = 0; iteration < 200; iteration++)
        {
            var s = RandomString(random, random.Next(25), 3);
            var expected = 0;
            for (var i = 0; i < s.Length; i++)
            {
                for (var j = i + 1; j < s.Length; j++)
                {
                    var k = 0;
                    while (j + k < s.Length && s[i + k] == s[j + k]) k++;
                    expected = Math.Max(expected, k);
                }
            }
            Assert.Equal(expected, StringHash.LongestRepeatedSubstring(s));
        }
    }
}
