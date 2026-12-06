using ProblemSolving.Algorithms.Strings;

namespace ProblemSolving.Algorithms.Tests.Strings;

public class AhoCorasickTests
{
    [Fact]
    public void ClassicExample()
    {
        var ac = new AhoCorasick();
        foreach (var p in new[] { "he", "she", "his", "hers" }) ac.Add(p);
        ac.Build();
        Assert.Equal([2, 2, 1, 1], ac.CountOccurrences("ushershishe"));
        Assert.Equal([(1, 1), (2, 0), (2, 3)], ac.FindAll("ushers").Order().ToList());
    }

    [Fact]
    public void CountsAndPositionsMatchBruteForce()
    {
        var random = new Random(5001);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var alphabet = 2 + random.Next(2);
            var ac = new AhoCorasick(alphabet);
            var patterns = Enumerable.Range(0, 1 + random.Next(8))
                .Select(_ => StringHashTests.RandomString(random, 1 + random.Next(4), alphabet)).ToList();
            foreach (var p in patterns) ac.Add(p);
            ac.Build();
            var text = StringHashTests.RandomString(random, random.Next(50), alphabet);
            var counts = ac.CountOccurrences(text);
            var expected = new List<(int, int)>();
            for (var id = 0; id < patterns.Count; id++)
            {
                long occurrences = 0;
                for (var i = 0; i + patterns[id].Length <= text.Length; i++)
                {
                    if (string.CompareOrdinal(text, i, patterns[id], 0, patterns[id].Length) != 0) continue;
                    occurrences++;
                    expected.Add((i, id));
                }
                Assert.Equal(occurrences, counts[id]);
            }
            Assert.Equal(expected.Order().ToList(), ac.FindAll(text).Order().ToList());
        }
    }

    [Fact]
    public void DpOverTheAutomatonCountsAvoidingStrings()
    {
        var random = new Random(5002);
        for (var iteration = 0; iteration < 100; iteration++)
        {
            var ac = new AhoCorasick(2);
            var patterns = Enumerable.Range(0, 1 + random.Next(3))
                .Select(_ => StringHashTests.RandomString(random, 1 + random.Next(4), 2)).ToList();
            foreach (var p in patterns) ac.Add(p);
            ac.Build();
            var length = random.Next(11);
            var ways = new long[ac.Size];
            ways[0] = 1;
            for (var step = 0; step < length; step++)
            {
                var next = new long[ac.Size];
                for (var v = 0; v < ac.Size; v++)
                {
                    foreach (var c in "ab")
                    {
                        var u = ac.Go(v, c);
                        if (ac.Matches(u) == 0) next[u] += ways[v];
                    }
                }
                ways = next;
            }
            long expected = 0;
            for (var mask = 0; mask < 1 << length; mask++)
            {
                var s = new string(Enumerable.Range(0, length).Select(i => (mask >> i & 1) == 1 ? 'b' : 'a').ToArray());
                if (patterns.All(p => !s.Contains(p, StringComparison.Ordinal))) expected++;
            }
            Assert.Equal(expected, ways.Sum());
        }
    }
}
