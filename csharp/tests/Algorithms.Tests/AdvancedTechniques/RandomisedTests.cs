using ProblemSolving.Algorithms.AdvancedTechniques;

namespace ProblemSolving.Algorithms.Tests.AdvancedTechniques;

public class RandomisedTests
{
    [Fact]
    public void QuickselectMatchesSorting()
    {
        var random = new Random(14401);
        for (var iteration = 0; iteration < 500; iteration++)
        {
            var a = Enumerable.Range(0, 1 + random.Next(50)).Select(_ => (long)random.Next(10)).ToArray();
            var k = random.Next(a.Length);
            Assert.Equal(a.Order().ElementAt(k), Randomised.Quickselect(a, k, random));
        }
    }

    [Fact]
    public void FreivaldsAcceptsTrueAndRejectsWrongProducts()
    {
        var random = new Random(14402);
        for (var iteration = 0; iteration < 100; iteration++)
        {
            var n = 1 + random.Next(8);
            long[][] Random2D() => Enumerable.Range(0, n).Select(_ => Enumerable.Range(0, n).Select(_ => (long)random.Next(100)).ToArray()).ToArray();
            var a = Random2D();
            var b = Random2D();
            var c = Enumerable.Range(0, n).Select(i => Enumerable.Range(0, n).Select(j => Enumerable.Range(0, n).Sum(t => a[i][t] * b[t][j])).ToArray()).ToArray();
            Assert.True(Randomised.Freivalds(a, b, c, 20, random));
            c[random.Next(n)][random.Next(n)] += 1 + random.Next(5);
            Assert.False(Randomised.Freivalds(a, b, c, 40, random));
        }
    }

    [Fact]
    public void RangeMultisetHashing()
    {
        var random = new Random(14403);
        for (var iteration = 0; iteration < 200; iteration++)
        {
            var a = Enumerable.Range(0, 1 + random.Next(30)).Select(_ => 1 + random.Next(6)).ToArray();
            var hash = new RangeMultisetHash(a, random);
            for (var query = 0; query < 50; query++)
            {
                var l1 = random.Next(a.Length);
                var len = random.Next(a.Length - l1 + 1);
                var l2 = random.Next(a.Length - len + 1);
                var x = a[l1..(l1 + len)].Order().ToArray();
                var y = a[l2..(l2 + len)].Order().ToArray();
                Assert.Equal(x.SequenceEqual(y), hash.SameMultiset(l1, l1 + len, l2, l2 + len));
                Assert.Equal(x.SequenceEqual(Enumerable.Range(1, len)), hash.IsPermutation(l1, l1 + len));
            }
        }
    }

    [Fact]
    public void ShufflesAndSamplesAreUniform()
    {
        var random = new Random(14404);
        var seen = new Dictionary<string, int>();
        for (var trial = 0; trial < 60000; trial++)
        {
            int[] a = [1, 2, 3];
            Randomised.Shuffle(a, random);
            var key = string.Join(',', a);
            seen[key] = seen.GetValueOrDefault(key) + 1;
        }
        Assert.Equal(6, seen.Count);
        Assert.All(seen.Values, count => Assert.InRange(count, 9400, 10600));
        var picked = new int[10];
        for (var trial = 0; trial < 50000; trial++)
        {
            var sample = Randomised.ReservoirSample(Enumerable.Range(0, 10), 3, random);
            Assert.Equal(3, sample.Count);
            foreach (var x in sample) picked[x]++;
        }
        Assert.All(picked, count => Assert.InRange(count, 14100, 15900));
    }
}
