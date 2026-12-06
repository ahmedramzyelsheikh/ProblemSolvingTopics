using ProblemSolving.Algorithms.Strings;

namespace ProblemSolving.Algorithms.Tests.Strings;

public class LyndonTests
{
    private static string AsString(IEnumerable<int> word) => new(word.Select(x => (char)('a' + x)).ToArray());

    [Fact]
    public void ClassicExamples()
    {
        Assert.True(Lyndon.IsLyndon("aab"));
        Assert.False(Lyndon.IsLyndon("abab"));
        Assert.Equal(["abb", "aabb", "aab"], Lyndon.Factorization("abbaabbaab"));
        Assert.Equal(["c", "b", "ab", "a"], Lyndon.Factorization("cbaba"));
    }

    [Fact]
    public void DuvalMatchesGreedyLongestLyndonPrefix()
    {
        var random = new Random(9001);
        for (var iteration = 0; iteration < 400; iteration++)
        {
            var s = StringHashTests.RandomString(random, random.Next(25), 1 + random.Next(3));
            var expected = new List<string>();
            for (var i = 0; i < s.Length;)
            {
                var best = 1;
                for (var len = 1; i + len <= s.Length; len++)
                {
                    if (Lyndon.IsLyndon(s.Substring(i, len))) best = len;
                }
                expected.Add(s.Substring(i, best));
                i += best;
            }
            var factors = Lyndon.Factorization(s);
            Assert.Equal(expected, factors);
            for (var i = 0; i + 1 < factors.Count; i++) Assert.True(string.CompareOrdinal(factors[i], factors[i + 1]) >= 0);
        }
    }

    [Fact]
    public void WordGenerationAndDeBruijn()
    {
        for (var k = 1; k <= 3; k++)
        {
            for (var n = 1; n <= 6; n++)
            {
                var expected = new List<string>();
                for (var length = 1; length <= n; length++)
                {
                    var total = (int)Math.Pow(k, length);
                    for (var code = 0; code < total; code++)
                    {
                        var word = new int[length];
                        for (int i = length - 1, c = code; i >= 0; i--, c /= k) word[i] = c % k;
                        if (Lyndon.IsLyndon(AsString(word))) expected.Add(AsString(word));
                    }
                }
                expected.Sort(StringComparer.Ordinal);
                Assert.Equal(expected, Lyndon.Words(k, n).Select(AsString).ToList());

                var sequence = Lyndon.DeBruijn(k, n);
                var power = (int)Math.Pow(k, n);
                Assert.Equal(power, sequence.Length);
                var windows = new HashSet<string>();
                for (var start = 0; start < power; start++)
                {
                    windows.Add(AsString(Enumerable.Range(0, n).Select(i => sequence[(start + i) % power])));
                }
                Assert.Equal(power, windows.Count);
            }
        }
    }
}
