using ProblemSolving.Algorithms.Strings;

namespace ProblemSolving.Algorithms.Tests.Strings;

public class ManacherTests
{
    private static bool NaivePalindrome(string s, int left, int right)
    {
        for (int i = left, j = right - 1; i < j; i++, j--)
        {
            if (s[i] != s[j]) return false;
        }
        return true;
    }

    [Fact]
    public void RadiiMatchTheDefinition()
    {
        var example = new Manacher("abacaba");
        Assert.Equal([1, 2, 1, 4, 1, 2, 1], example.Odd);
        Assert.Equal([0, 0, 0, 0, 0, 0, 0], example.Even);
        var random = new Random(4001);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var s = StringHashTests.RandomString(random, 1 + random.Next(30), 2);
            var n = s.Length;
            var m = new Manacher(s);
            for (var i = 0; i < n; i++)
            {
                var odd = 0;
                while (i - odd >= 0 && i + odd < n && NaivePalindrome(s, i - odd, i + odd + 1)) odd++;
                Assert.Equal(odd, m.Odd[i]);
                var even = 0;
                while (i - even - 1 >= 0 && i + even < n && NaivePalindrome(s, i - even - 1, i + even + 1)) even++;
                Assert.Equal(even, m.Even[i]);
            }
        }
    }

    [Fact]
    public void LongestCountAndChecks()
    {
        Assert.Equal((0, 3), Manacher.LongestPalindrome("babad"));
        Assert.Equal((1, 2), Manacher.LongestPalindrome("cbbd"));
        Assert.Equal(6, Manacher.CountPalindromicSubstrings("aaa"));
        var random = new Random(4002);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var s = StringHashTests.RandomString(random, 1 + random.Next(25), 2 + random.Next(2));
            var n = s.Length;
            var checker = new Manacher(s);
            long count = 0;
            var best = (Start: 0, Length: 0);
            for (var left = 0; left < n; left++)
            {
                for (var right = left + 1; right <= n; right++)
                {
                    var palindrome = NaivePalindrome(s, left, right);
                    Assert.Equal(palindrome, checker.IsPalindrome(left, right));
                    if (!palindrome) continue;
                    count++;
                    if (right - left > best.Length) best = (left, right - left);
                }
            }
            Assert.Equal(count, Manacher.CountPalindromicSubstrings(s));
            Assert.Equal(best, Manacher.LongestPalindrome(s));
        }
    }
}
