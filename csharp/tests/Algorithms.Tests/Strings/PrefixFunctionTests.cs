using ProblemSolving.Algorithms.Strings;

namespace ProblemSolving.Algorithms.Tests.Strings;

public class PrefixFunctionTests
{
    private static bool IsBorder(string s, int length) => string.CompareOrdinal(s, 0, s, s.Length - length, length) == 0;

    [Fact]
    public void PrefixFunctionMatchesTheDefinition()
    {
        Assert.Equal([0, 1, 0, 1, 2, 2, 3], PrefixFunction.Compute("aabaaab"));
        var random = new Random(2001);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var s = StringHashTests.RandomString(random, random.Next(30), 2);
            var pi = PrefixFunction.Compute(s);
            for (var i = 0; i < s.Length; i++)
            {
                var prefix = s[..(i + 1)];
                var expected = 0;
                for (var k = 1; k <= i; k++)
                {
                    if (IsBorder(prefix, k)) expected = k;
                }
                Assert.Equal(expected, pi[i]);
            }
        }
    }

    [Fact]
    public void SearchCountsBordersAndPeriods()
    {
        Assert.Equal([0, 2, 4], PrefixFunction.KmpSearch("abababa", "aba"));
        Assert.Equal([1, 3], PrefixFunction.Borders("abacaba"));
        Assert.Equal(3, PrefixFunction.ShortestPeriod("abcabca"));
        var random = new Random(2002);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var text = StringHashTests.RandomString(random, random.Next(40), 2);
            var pattern = StringHashTests.RandomString(random, 1 + random.Next(4), 2);
            var expected = new List<int>();
            for (var i = 0; i + pattern.Length <= text.Length; i++)
            {
                if (string.CompareOrdinal(text, i, pattern, 0, pattern.Length) == 0) expected.Add(i);
            }
            Assert.Equal(expected, PrefixFunction.KmpSearch(text, pattern));

            var s = StringHashTests.RandomString(random, 1 + random.Next(20), 2);
            var count = PrefixFunction.CountPrefixOccurrences(s);
            for (var len = 1; len <= s.Length; len++)
            {
                long occurrences = 0;
                for (var i = 0; i + len <= s.Length; i++)
                {
                    if (string.CompareOrdinal(s, i, s, 0, len) == 0) occurrences++;
                }
                Assert.Equal(occurrences, count[len]);
            }
            var expectedBorders = Enumerable.Range(1, s.Length - 1).Where(k => IsBorder(s, k)).ToList();
            Assert.Equal(expectedBorders, PrefixFunction.Borders(s));
            var period = s.Length;
            for (var p = s.Length; p >= 1; p--)
            {
                var ok = true;
                for (var i = 0; i + p < s.Length; i++) ok &= s[i] == s[i + p];
                if (ok) period = p;
            }
            Assert.Equal(period, PrefixFunction.ShortestPeriod(s));
        }
    }

    [Fact]
    public void AutomatonTracksTheLongestPrefixThatIsASuffix()
    {
        var random = new Random(2003);
        for (var iteration = 0; iteration < 200; iteration++)
        {
            var pattern = StringHashTests.RandomString(random, 1 + random.Next(6), 3);
            var text = StringHashTests.RandomString(random, random.Next(30), 3);
            var next = PrefixFunction.Automaton(pattern, 3);
            var state = 0;
            for (var i = 0; i < text.Length; i++)
            {
                state = next[state][text[i] - 'a'];
                var read = text[..(i + 1)];
                var expected = 0;
                for (var k = 1; k <= Math.Min(pattern.Length, read.Length); k++)
                {
                    if (string.CompareOrdinal(read, read.Length - k, pattern, 0, k) == 0) expected = k;
                }
                Assert.Equal(expected, state);
            }
        }
    }
}
