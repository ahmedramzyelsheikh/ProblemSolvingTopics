namespace ProblemSolving.Algorithms.Strings;

/// <summary>
/// Aho–Corasick automaton over the letters first .. first + alphabet − 1. Add every pattern, then Build();
/// after that Go is a full transition function.
/// </summary>
public sealed class AhoCorasick
{
    private readonly int _alphabet;
    private readonly char _first;
    private readonly List<int[]> _next = [];
    private readonly List<int> _link = [];
    private readonly List<int> _dictionary = [];
    private readonly List<int> _depth = [];
    private readonly List<long> _matches = [];
    private readonly List<List<int>> _ends = [];
    private readonly List<int> _nodeOf = [];
    private readonly List<int> _order = [];

    public AhoCorasick(int alphabet = 26, char first = 'a')
    {
        _alphabet = alphabet;
        _first = first;
        NewNode();
    }

    public int Size => _next.Count;

    public int Add(string pattern)
    {
        var v = 0;
        foreach (var ch in pattern)
        {
            var c = ch - _first;
            if (_next[v][c] == -1)
            {
                var created = NewNode();
                _next[v][c] = created;
                _depth[created] = _depth[v] + 1;
            }
            v = _next[v][c];
        }
        _ends[v].Add(_nodeOf.Count);
        _nodeOf.Add(v);
        return _nodeOf.Count - 1;
    }

    /// <summary>Suffix links, dictionary links and the completed transitions, in BFS order.</summary>
    public void Build()
    {
        _order.Clear();
        _order.Add(0);
        for (var head = 0; head < _order.Count; head++)
        {
            var v = _order[head];
            _matches[v] = _ends[v].Count + (v == 0 ? 0 : _matches[_link[v]]);
            _dictionary[v] = v == 0 ? -1 : (_ends[_link[v]].Count == 0 ? _dictionary[_link[v]] : _link[v]);
            for (var c = 0; c < _alphabet; c++)
            {
                var u = _next[v][c];
                if (u == -1)
                {
                    _next[v][c] = v == 0 ? 0 : _next[_link[v]][c];
                }
                else
                {
                    _link[u] = v == 0 ? 0 : _next[_link[v]][c];
                    _order.Add(u);
                }
            }
        }
    }

    public int Go(int state, char ch) => _next[state][ch - _first];

    public int Link(int state) => _link[state];

    /// <summary>Number of patterns (with multiplicity) that are suffixes of the state's string.</summary>
    public long Matches(int state) => _matches[state];

    /// <summary>occurrences[id] = number of occurrences of pattern id in text.</summary>
    public long[] CountOccurrences(string text)
    {
        var visits = new long[_next.Count];
        var v = 0;
        foreach (var ch in text)
        {
            v = Go(v, ch);
            visits[v]++;
        }
        for (var i = _order.Count - 1; i >= 1; i--) visits[_link[_order[i]]] += visits[_order[i]];
        return _nodeOf.Select(node => visits[node]).ToArray();
    }

    /// <summary>Every occurrence as (start position, pattern id), in order of the end position.</summary>
    public List<(int Start, int Id)> FindAll(string text)
    {
        var found = new List<(int, int)>();
        var v = 0;
        for (var i = 0; i < text.Length; i++)
        {
            v = Go(v, text[i]);
            for (var u = _ends[v].Count == 0 ? _dictionary[v] : v; u > 0; u = _dictionary[u])
            {
                foreach (var id in _ends[u]) found.Add((i - _depth[u] + 1, id));
            }
        }
        return found;
    }

    private int NewNode()
    {
        _next.Add(Enumerable.Repeat(-1, _alphabet).ToArray());
        _link.Add(0);
        _dictionary.Add(-1);
        _depth.Add(0);
        _matches.Add(0);
        _ends.Add([]);
        return _next.Count - 1;
    }
}
