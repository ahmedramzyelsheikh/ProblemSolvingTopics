namespace ProblemSolving.Algorithms.Strings;

/// <summary>
/// Palindromic tree (eertree): one node per distinct palindrome of the string read so far. Node 0 is the imaginary
/// root of length −1, node 1 the empty palindrome; every other node is a palindrome.
/// </summary>
public sealed class PalindromicTree
{
    private readonly int _alphabet;
    private readonly char _first;
    private readonly List<int> _text = [];
    private readonly List<int> _len = [];
    private readonly List<int> _link = [];
    private readonly List<int> _firstEnd = [];
    private readonly List<long> _count = [];
    private readonly List<int> _depth = [];
    private readonly List<int[]> _next = [];
    private readonly List<int> _longestSuffix = [];
    private readonly List<int> _suffixCount = [];

    public PalindromicTree(int alphabet = 26, char first = 'a')
    {
        _alphabet = alphabet;
        _first = first;
        NewNode(-1, 0, -1);
        NewNode(0, 0, -1);
        Last = 1;
    }

    public int Size => _len.Count;

    public int DistinctPalindromes => Size - 2;

    public int Last { get; private set; }

    /// <summary>For every position i: the length of the longest palindrome ending at i.</summary>
    public IReadOnlyList<int> LongestSuffixPalindromes => _longestSuffix;

    /// <summary>For every position i: the number of palindromes ending at i.</summary>
    public IReadOnlyList<int> PalindromesEndingAt => _suffixCount;

    public int Len(int node) => _len[node];

    public int Link(int node) => _link[node];

    /// <summary>Appends ch; returns true if a new distinct palindrome appeared.</summary>
    public bool Add(char ch)
    {
        var c = ch - _first;
        var position = _text.Count;
        _text.Add(c);
        var parent = Extendable(Last, position, c);
        var created = false;
        if (_next[parent][c] < 0)
        {
            var length = _len[parent] + 2;
            var link = length == 1 ? 1 : _next[Extendable(_link[parent], position, c)][c];
            var node = NewNode(length, link, position);
            _depth[node] = _depth[link] + 1;
            _next[parent][c] = node;
            created = true;
        }
        Last = _next[parent][c];
        _count[Last]++;
        _longestSuffix.Add(_len[Last]);
        _suffixCount.Add(_depth[Last]);
        return created;
    }

    /// <summary>The palindrome of a node (nodes 2 .. Size − 1).</summary>
    public string Palindrome(int node)
    {
        var start = _firstEnd[node] - _len[node] + 1;
        return new string(Enumerable.Range(start, _len[node]).Select(i => (char)(_first + _text[i])).ToArray());
    }

    /// <summary>occurrences[node] = how many times the node's palindrome occurs in the whole string.</summary>
    public long[] Occurrences()
    {
        var total = _count.ToArray();
        for (var node = Size - 1; node >= 2; node--) total[_link[node]] += total[node];
        return total;
    }

    private int NewNode(int length, int link, int firstEnd)
    {
        _len.Add(length);
        _link.Add(link);
        _firstEnd.Add(firstEnd);
        _count.Add(0);
        _depth.Add(0);
        _next.Add(Enumerable.Repeat(-1, _alphabet).ToArray());
        return _len.Count - 1;
    }

    private int Extendable(int v, int position, int c)
    {
        while (true)
        {
            var before = position - 1 - _len[v];
            if (before >= 0 && _text[before] == c) return v;
            v = _link[v];
        }
    }
}
