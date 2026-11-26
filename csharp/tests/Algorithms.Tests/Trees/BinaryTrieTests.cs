using ProblemSolving.Algorithms.Trees;

namespace ProblemSolving.Algorithms.Tests.Trees;

public class BinaryTrieTests
{
    [Fact]
    public void AnswersXorQueries()
    {
        var trie = new BinaryTrie(4);
        foreach (var x in new ulong[] { 3, 10, 5, 9 }) trie.Insert(x);
        Assert.Equal(11UL, trie.MaxXor(2));
        Assert.Equal(1UL, trie.MinXor(2));
        Assert.Equal(2, trie.CountXorLess(0, 6));
        Assert.Equal(4, trie.CountXorLess(2, 100));
        Assert.True(trie.Remove(9));
        Assert.False(trie.Remove(9));
        Assert.Equal(3, trie.Count);
        Assert.Throws<ArgumentOutOfRangeException>(() => trie.Insert(16));
        Assert.Throws<InvalidOperationException>(() => new BinaryTrie(4).MaxXor(1));
        var random = new Random(471);
        var randomTrie = new BinaryTrie(10);
        var stored = new List<ulong>();
        for (var step = 0; step < 4000; step++)
        {
            var x = (ulong)random.Next(1024);
            var op = random.Next(4);
            if (op == 0)
            {
                randomTrie.Insert(x);
                stored.Add(x);
            }
            else if (op == 1)
            {
                Assert.Equal(stored.Remove(x), randomTrie.Remove(x));
            }
            else
            {
                Assert.Equal(stored.Count, randomTrie.Count);
                Assert.Equal(stored.Contains(x), randomTrie.Contains(x));
                var limit = (ulong)random.Next(1100);
                Assert.Equal(stored.Count(y => (x ^ y) < limit), randomTrie.CountXorLess(x, limit));
                if (stored.Count == 0) continue;
                Assert.Equal(stored.Max(y => x ^ y), randomTrie.MaxXor(x));
                Assert.Equal(stored.Min(y => x ^ y), randomTrie.MinXor(x));
            }
        }
    }
}
