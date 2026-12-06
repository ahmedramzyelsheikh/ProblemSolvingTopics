namespace ProblemSolving.Algorithms.Strings;

/// <summary>
/// The minimal DFA that accepts exactly the substrings of s, over the letters first .. first + alphabet − 1.
/// Every state is a class of substrings with the same set of end positions; state 0 is the empty string.
/// </summary>
public sealed class SuffixAutomaton
{
    private readonly int _alphabet;
    private readonly char _first;
    private readonly List<int> _len = [];
    private readonly List<int> _link = [];
    private readonly List<long> _occurrences = [];
    private readonly List<int> _firstEnd = [];
    private readonly List<int[]> _next = [];
    private int _last;

    public SuffixAutomaton(string s, int alphabet = 26, char first = 'a')
    {
        _alphabet = alphabet;
        _first = first;
        NewState(0, -1, 0, -1);
        foreach (var ch in s) Extend(ch - first);
        foreach (var v in Enumerable.Range(0, Size).OrderByDescending(v => _len[v]))
        {
            if (_link[v] >= 0) _occurrences[_link[v]] += _occurrences[v];
        }
    }

    public int Size => _len.Count;

    public int Len(int state) => _len[state];

    public int Link(int state) => _link[state];

    public int Go(int state, char ch) => _next[state][ch - _first];

    /// <summary>The state reached by reading pattern, or −1 if pattern is not a substring.</summary>
    public int Find(string pattern)
    {
        var v = 0;
        foreach (var ch in pattern)
        {
            v = _next[v][ch - _first];
            if (v < 0) return -1;
        }
        return v;
    }

    public bool Contains(string pattern) => Find(pattern) >= 0;

    public long CountOccurrences(string pattern)
    {
        if (pattern.Length == 0) return _len[_last] + 1L;
        var v = Find(pattern);
        return v < 0 ? 0 : _occurrences[v];
    }

    /// <summary>Start of the first occurrence of pattern, or −1.</summary>
    public int FirstOccurrence(string pattern)
    {
        var v = Find(pattern);
        return v < 0 ? -1 : _firstEnd[v] - pattern.Length + 1;
    }

    public long CountDistinctSubstrings()
    {
        long total = 0;
        for (var v = 1; v < Size; v++) total += _len[v] - _len[_link[v]];
        return total;
    }

    /// <summary>Length of the longest substring of t that is also a substring of s.</summary>
    public int LongestCommonSubstring(string t)
    {
        int v = 0, length = 0, best = 0;
        foreach (var ch in t)
        {
            var c = ch - _first;
            while (v > 0 && _next[v][c] < 0)
            {
                v = _link[v];
                length = _len[v];
            }
            if (_next[v][c] >= 0)
            {
                v = _next[v][c];
                length++;
            }
            best = Math.Max(best, length);
        }
        return best;
    }

    private int NewState(int length, int suffixLink, long occurrences, int firstEnd)
    {
        _len.Add(length);
        _link.Add(suffixLink);
        _occurrences.Add(occurrences);
        _firstEnd.Add(firstEnd);
        _next.Add(Enumerable.Repeat(-1, _alphabet).ToArray());
        return _len.Count - 1;
    }

    private void Extend(int c)
    {
        var current = NewState(_len[_last] + 1, 0, 1, _len[_last]);
        var p = _last;
        while (p >= 0 && _next[p][c] < 0)
        {
            _next[p][c] = current;
            p = _link[p];
        }
        if (p >= 0)
        {
            var q = _next[p][c];
            if (_len[p] + 1 == _len[q])
            {
                _link[current] = q;
            }
            else
            {
                var clone = NewState(_len[p] + 1, _link[q], 0, _firstEnd[q]);
                _next[clone] = (int[])_next[q].Clone();
                while (p >= 0 && _next[p][c] == q)
                {
                    _next[p][c] = clone;
                    p = _link[p];
                }
                _link[q] = clone;
                _link[current] = clone;
            }
        }
        _last = current;
    }
}
