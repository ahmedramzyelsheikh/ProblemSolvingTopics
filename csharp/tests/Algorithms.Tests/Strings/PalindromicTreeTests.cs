using ProblemSolving.Algorithms.Strings;

namespace ProblemSolving.Algorithms.Tests.Strings;

public class PalindromicTreeTests
{
    private static bool IsPalindrome(string t) => t.SequenceEqual(t.Reverse());

    [Fact]
    public void Eertree()
    {
        var tree = new PalindromicTree();
        foreach (var c in "eertree") tree.Add(c);
        Assert.Equal(7, tree.DistinctPalindromes);
        Assert.Equal([1, 2, 1, 1, 3, 5, 7], tree.LongestSuffixPalindromes);
    }

    [Fact]
    public void MatchesBruteForce()
    {
        var random = new Random(8001);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var alphabet = 1 + random.Next(3);
            var s = StringHashTests.RandomString(random, random.Next(30), alphabet);
            var tree = new PalindromicTree(alphabet);
            var created = s.Count(tree.Add);
            var expected = new SortedDictionary<string, long>(StringComparer.Ordinal);
            var longest = new int[s.Length];
            var ending = new int[s.Length];
            for (var i = 0; i < s.Length; i++)
            {
                for (var len = 1; i + len <= s.Length; len++)
                {
                    var t = s.Substring(i, len);
                    if (!IsPalindrome(t)) continue;
                    expected[t] = expected.GetValueOrDefault(t) + 1;
                    var end = i + len - 1;
                    longest[end] = Math.Max(longest[end], len);
                    ending[end]++;
                }
            }
            Assert.Equal(expected.Count, tree.DistinctPalindromes);
            Assert.Equal(expected.Count, created);
            var occurrences = tree.Occurrences();
            var actual = new SortedDictionary<string, long>(StringComparer.Ordinal);
            for (var node = 2; node < tree.Size; node++) actual[tree.Palindrome(node)] = occurrences[node];
            Assert.Equal(expected, actual);
            Assert.Equal(longest, tree.LongestSuffixPalindromes);
            Assert.Equal(ending, tree.PalindromesEndingAt);
        }
    }
}
