namespace ProblemSolving.Algorithms.Trees;

public sealed class Trie
{
    private readonly List<Node> _nodes = [new()];

    public int NodeCount => _nodes.Count;

    public void Insert(string word)
    {
        var u = 0;
        _nodes[u].Pass++;
        foreach (var c in word)
        {
            var letter = IndexOf(c);
            if (_nodes[u].Next[letter] < 0)
            {
                _nodes[u].Next[letter] = _nodes.Count;
                _nodes.Add(new Node());
            }
            u = _nodes[u].Next[letter];
            _nodes[u].Pass++;
        }
        _nodes[u].End++;
    }

    public bool Remove(string word)
    {
        if (Count(word) == 0) return false;
        var u = 0;
        _nodes[u].Pass--;
        foreach (var c in word)
        {
            u = _nodes[u].Next[IndexOf(c)];
            _nodes[u].Pass--;
        }
        _nodes[u].End--;
        return true;
    }

    public int Count(string word)
    {
        var u = Walk(word);
        return u < 0 ? 0 : _nodes[u].End;
    }

    public int CountPrefix(string prefix)
    {
        var u = Walk(prefix);
        return u < 0 ? 0 : _nodes[u].Pass;
    }

    private static int IndexOf(char c)
    {
        if (c < 'a' || c > 'z') throw new ArgumentException("Only lowercase letters are supported.");
        return c - 'a';
    }

    private int Walk(string s)
    {
        var u = 0;
        foreach (var c in s)
        {
            u = _nodes[u].Next[IndexOf(c)];
            if (u < 0) return -1;
        }
        return u;
    }

    private sealed class Node
    {
        public int[] Next { get; } = Enumerable.Repeat(-1, 26).ToArray();
        public int Pass { get; set; }
        public int End { get; set; }
    }
}
