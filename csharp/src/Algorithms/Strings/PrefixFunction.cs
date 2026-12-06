namespace ProblemSolving.Algorithms.Strings;

public static class PrefixFunction
{
    /// <summary>pi[i] = length of the longest proper prefix of s[0..i] that is also a suffix of it.</summary>
    public static int[] Compute(string s)
    {
        var pi = new int[s.Length];
        for (var i = 1; i < s.Length; i++)
        {
            var k = pi[i - 1];
            while (k > 0 && s[i] != s[k]) k = pi[k - 1];
            if (s[i] == s[k]) k++;
            pi[i] = k;
        }
        return pi;
    }

    /// <summary>Knuth–Morris–Pratt: every start position of pattern in text.</summary>
    public static List<int> KmpSearch(string text, string pattern)
    {
        var found = new List<int>();
        var m = pattern.Length;
        if (m == 0) return found;
        var pi = Compute(pattern);
        var k = 0;
        for (var i = 0; i < text.Length; i++)
        {
            while (k > 0 && (k == m || text[i] != pattern[k])) k = pi[k - 1];
            if (text[i] == pattern[k]) k++;
            if (k == m) found.Add(i - m + 1);
        }
        return found;
    }

    /// <summary>count[len] = occurrences of the prefix of length len in s (count[0] = n + 1).</summary>
    public static long[] CountPrefixOccurrences(string s)
    {
        var n = s.Length;
        var pi = Compute(s);
        var count = new long[n + 1];
        for (var i = 0; i < n; i++) count[pi[i]]++;
        for (var len = n; len > 0; len--) count[pi[len - 1]] += count[len];
        for (var len = 0; len <= n; len++) count[len]++;
        return count;
    }

    /// <summary>Every border length (proper prefix that is also a suffix), increasing.</summary>
    public static List<int> Borders(string s)
    {
        var result = new List<int>();
        if (s.Length == 0) return result;
        var pi = Compute(s);
        for (var k = pi[^1]; k > 0; k = pi[k - 1]) result.Add(k);
        result.Reverse();
        return result;
    }

    /// <summary>The smallest p &gt; 0 with s[i] == s[i + p] for every valid i.</summary>
    public static int ShortestPeriod(string s) => s.Length == 0 ? 0 : s.Length - Compute(s)[^1];

    /// <summary>next[state][c]: the longest prefix of pattern that is a suffix of (prefix of length state) + c.</summary>
    public static int[][] Automaton(string pattern, int alphabet = 26, char first = 'a')
    {
        var m = pattern.Length;
        var pi = Compute(pattern);
        var next = new int[m + 1][];
        for (var state = 0; state <= m; state++)
        {
            next[state] = new int[alphabet];
            for (var c = 0; c < alphabet; c++)
            {
                if (state < m && pattern[state] - first == c) next[state][c] = state + 1;
                else if (state > 0) next[state][c] = next[pi[state - 1]][c];
            }
        }
        return next;
    }
}
