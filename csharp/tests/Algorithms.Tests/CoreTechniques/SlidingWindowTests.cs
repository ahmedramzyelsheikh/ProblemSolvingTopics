using ProblemSolving.Algorithms.CoreTechniques;

namespace ProblemSolving.Algorithms.Tests.CoreTechniques;

public class SlidingWindowTests
{
    [Fact]
    public void WindowMaximumAndMinimum()
    {
        long[] a = [1, 3, -1, -3, 5, 3, 6, 7];
        Assert.Equal([3L, 3, 5, 5, 6, 7], SlidingWindow.Max(a, 3));
        Assert.Equal([-1L, -3, -3, -3, 3, 3], SlidingWindow.Min(a, 3));
        Assert.Equal(a, SlidingWindow.Max(a, 1));
        Assert.Throws<ArgumentOutOfRangeException>(() => SlidingWindow.Max(a, 0));
        Assert.Throws<ArgumentOutOfRangeException>(() => SlidingWindow.Min(a, 9));
        var random = new Random(5);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var b = new long[random.Next(1, 26)];
            for (var i = 0; i < b.Length; i++) b[i] = random.Next(-5, 6);
            var k = random.Next(1, b.Length + 1);
            var expectedMax = Enumerable.Range(0, b.Length - k + 1).Select(i => b.Skip(i).Take(k).Max()).ToArray();
            var expectedMin = Enumerable.Range(0, b.Length - k + 1).Select(i => b.Skip(i).Take(k).Min()).ToArray();
            Assert.Equal(expectedMax, SlidingWindow.Max(b, k));
            Assert.Equal(expectedMin, SlidingWindow.Min(b, k));
        }
    }

    [Fact]
    public void LongestSubstringWithoutRepeatingCharacters()
    {
        Assert.Equal(3, SlidingWindow.LongestUniqueSubstring("abcabcbb"));
        Assert.Equal(1, SlidingWindow.LongestUniqueSubstring("bbbbb"));
        Assert.Equal(3, SlidingWindow.LongestUniqueSubstring("pwwkew"));
        Assert.Equal(0, SlidingWindow.LongestUniqueSubstring(""));
        Assert.Equal(2, SlidingWindow.LongestUniqueSubstring("abba"));
        var random = new Random(6);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var s = new string(Enumerable.Range(0, random.Next(20)).Select(_ => (char)('a' + random.Next(4))).ToArray());
            var expected = 0;
            for (var l = 0; l < s.Length; l++)
            {
                var seen = new HashSet<char>();
                for (var r = l; r < s.Length && seen.Add(s[r]); r++) expected = Math.Max(expected, r - l + 1);
            }
            Assert.Equal(expected, SlidingWindow.LongestUniqueSubstring(s));
        }
    }

    [Fact]
    public void ShortestSubarrayWithSumAtLeast()
    {
        Assert.Equal(2, SlidingWindow.ShortestSubarrayWithSumAtLeast([2, 3, 1, 2, 4, 3], 7));
        Assert.Equal(0, SlidingWindow.ShortestSubarrayWithSumAtLeast([1, 1, 1], 10));
        var random = new Random(7);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var a = new long[random.Next(15)];
            for (var i = 0; i < a.Length; i++) a[i] = random.Next(1, 7);
            long target = random.Next(1, 26);
            var expected = 0;
            for (var l = 0; l < a.Length; l++)
            {
                long sum = 0;
                for (var r = l; r < a.Length; r++)
                {
                    sum += a[r];
                    if (sum >= target && (expected == 0 || r - l + 1 < expected)) expected = r - l + 1;
                }
            }
            Assert.Equal(expected, SlidingWindow.ShortestSubarrayWithSumAtLeast(a, target));
        }
    }

    [Fact]
    public void LongestSubarrayWithRangeAtMost()
    {
        Assert.Equal(2, SlidingWindow.LongestSubarrayWithRangeAtMost([8, 2, 4, 7], 4));
        Assert.Equal(4, SlidingWindow.LongestSubarrayWithRangeAtMost([10, 1, 2, 4, 7, 2], 5));
        var random = new Random(8);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var a = new long[random.Next(20)];
            for (var i = 0; i < a.Length; i++) a[i] = random.Next(15);
            long limit = random.Next(8);
            var expected = 0;
            for (var l = 0; l < a.Length; l++)
            {
                long low = a[l], high = a[l];
                for (var r = l; r < a.Length; r++)
                {
                    low = Math.Min(low, a[r]);
                    high = Math.Max(high, a[r]);
                    if (high - low <= limit) expected = Math.Max(expected, r - l + 1);
                }
            }
            Assert.Equal(expected, SlidingWindow.LongestSubarrayWithRangeAtMost(a, limit));
        }
    }

    [Fact]
    public void CountSubarraysWithAtMostAndExactlyKDistinct()
    {
        Assert.Equal(7, SlidingWindow.CountSubarraysWithExactlyKDistinct([1, 2, 1, 2, 3], 2));
        Assert.Equal(3, SlidingWindow.CountSubarraysWithExactlyKDistinct([1, 2, 1, 3, 4], 3));
        var random = new Random(9);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var a = new long[random.Next(15)];
            for (var i = 0; i < a.Length; i++) a[i] = random.Next(4);
            var k = random.Next(5);
            long atMost = 0, exactly = 0;
            for (var l = 0; l < a.Length; l++)
            {
                var seen = new HashSet<long>();
                for (var r = l; r < a.Length; r++)
                {
                    seen.Add(a[r]);
                    if (seen.Count <= k) atMost++;
                    if (seen.Count == k) exactly++;
                }
            }
            Assert.Equal(atMost, SlidingWindow.CountSubarraysWithAtMostKDistinct(a, k));
            Assert.Equal(exactly, SlidingWindow.CountSubarraysWithExactlyKDistinct(a, k));
        }
    }
}
