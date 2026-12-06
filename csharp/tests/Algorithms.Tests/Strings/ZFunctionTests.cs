using ProblemSolving.Algorithms.Strings;

namespace ProblemSolving.Algorithms.Tests.Strings;

public class ZFunctionTests
{
    private static int CommonPrefix(string a, string b)
    {
        var k = 0;
        while (k < a.Length && k < b.Length && a[k] == b[k]) k++;
        return k;
    }

    [Fact]
    public void ZFunctionMatchesTheDefinition()
    {
        Assert.Equal([7, 2, 1, 0, 2, 1, 0], ZFunction.Compute("aaabaab"));
        Assert.Empty(ZFunction.Compute(""));
        var random = new Random(3001);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var s = StringHashTests.RandomString(random, 1 + random.Next(40), 2);
            var z = ZFunction.Compute(s);
            for (var i = 0; i < s.Length; i++) Assert.Equal(CommonPrefix(s, s[i..]), z[i]);
        }
    }

    [Fact]
    public void SearchMatchLengthsAndFullPeriods()
    {
        Assert.Equal([0, 2, 4], ZFunction.Search("abababa", "aba"));
        Assert.Equal(3, ZFunction.SmallestFullPeriod("abcabcabc"));
        Assert.Equal(7, ZFunction.SmallestFullPeriod("abcabca"));
        var random = new Random(3002);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var text = StringHashTests.RandomString(random, random.Next(40), 2);
            var pattern = StringHashTests.RandomString(random, 1 + random.Next(4), 2);
            var expected = new List<int>();
            for (var i = 0; i + pattern.Length <= text.Length; i++)
            {
                if (string.CompareOrdinal(text, i, pattern, 0, pattern.Length) == 0) expected.Add(i);
            }
            Assert.Equal(expected, ZFunction.Search(text, pattern));
            var lengths = ZFunction.MatchLengths(text, pattern);
            Assert.Equal(text.Length, lengths.Length);
            for (var i = 0; i < text.Length; i++) Assert.Equal(CommonPrefix(pattern, text[i..]), lengths[i]);

            var block = StringHashTests.RandomString(random, 1 + random.Next(4), 2);
            var s = string.Concat(Enumerable.Repeat(block, 1 + random.Next(4)));
            var expectedPeriod = s.Length;
            for (var p = s.Length; p >= 1; p--)
            {
                if (s.Length % p != 0) continue;
                var ok = true;
                for (var i = p; i < s.Length; i++) ok &= s[i] == s[i - p];
                if (ok) expectedPeriod = p;
            }
            Assert.Equal(expectedPeriod, ZFunction.SmallestFullPeriod(s));
        }
    }
}
