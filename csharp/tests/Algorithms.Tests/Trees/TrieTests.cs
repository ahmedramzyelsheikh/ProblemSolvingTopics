using ProblemSolving.Algorithms.Trees;

namespace ProblemSolving.Algorithms.Tests.Trees;

public class TrieTests
{
    [Fact]
    public void CountsWordsAndPrefixes()
    {
        var trie = new Trie();
        foreach (var word in new[] { "tea", "ten", "to", "inn", "tea" }) trie.Insert(word);
        Assert.Equal(2, trie.Count("tea"));
        Assert.Equal(0, trie.Count("te"));
        Assert.Equal(3, trie.CountPrefix("te"));
        Assert.Equal(5, trie.CountPrefix(""));
        Assert.Equal(0, trie.CountPrefix("x"));
        Assert.Equal(9, trie.NodeCount);
        Assert.True(trie.Remove("tea"));
        Assert.Equal(1, trie.Count("tea"));
        Assert.False(trie.Remove("te"));
        Assert.Throws<ArgumentException>(() => trie.Insert("Tea"));
        var random = new Random(461);
        var randomTrie = new Trie();
        var words = new Dictionary<string, int>();
        for (var step = 0; step < 5000; step++)
        {
            var s = new string(Enumerable.Range(0, random.Next(5)).Select(_ => (char)('a' + random.Next(3))).ToArray());
            var present = words.GetValueOrDefault(s);
            if (random.Next(3) == 0)
            {
                Assert.Equal(present > 0, randomTrie.Remove(s));
                if (present > 0) words[s] = present - 1;
            }
            else if (random.Next(2) == 0)
            {
                randomTrie.Insert(s);
                words[s] = present + 1;
            }
            else
            {
                Assert.Equal(present, randomTrie.Count(s));
                Assert.Equal(words.Where(w => w.Key.StartsWith(s, StringComparison.Ordinal)).Sum(w => w.Value), randomTrie.CountPrefix(s));
            }
        }
    }
}
