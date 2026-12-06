using ProblemSolving.Algorithms.Strings;

namespace ProblemSolving.Algorithms.Tests.Strings;

public class MinimumRotationTests
{
    [Fact]
    public void Examples()
    {
        Assert.Equal(2, MinimumRotation.Index("bbaaccaadd"));
        Assert.Equal("aaccaaddbb", MinimumRotation.Canonical("bbaaccaadd"));
        Assert.Equal(0, MinimumRotation.Index("abab"));
        Assert.Equal(1, MinimumRotation.Index("baba"));
        Assert.Equal(0, MinimumRotation.Index(""));
        Assert.True(MinimumRotation.AreRotations("abcde", "cdeab"));
        Assert.False(MinimumRotation.AreRotations("abcde", "abced"));
    }

    [Fact]
    public void MatchesTryingEveryRotation()
    {
        var random = new Random(9101);
        for (var iteration = 0; iteration < 500; iteration++)
        {
            var s = StringHashTests.RandomString(random, 1 + random.Next(30), 1 + random.Next(3));
            var best = 0;
            var bestRotation = s;
            for (var r = 1; r < s.Length; r++)
            {
                var rotation = s[r..] + s[..r];
                if (string.CompareOrdinal(rotation, bestRotation) < 0)
                {
                    bestRotation = rotation;
                    best = r;
                }
            }
            Assert.Equal(best, MinimumRotation.Index(s));
            Assert.Equal(bestRotation, MinimumRotation.Canonical(s));
            var shift = random.Next(s.Length);
            Assert.True(MinimumRotation.AreRotations(s, s[shift..] + s[..shift]));
        }
    }
}
