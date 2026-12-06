namespace ProblemSolving.Algorithms.Strings;

public static class ZFunction
{
    /// <summary>z[i] = length of the longest common prefix of s and s[i..]; by convention z[0] = n.</summary>
    public static int[] Compute<T>(IReadOnlyList<T> s) where T : IEquatable<T>
    {
        var n = s.Count;
        var z = new int[n];
        if (n == 0) return z;
        z[0] = n;
        for (int i = 1, left = 0, right = 0; i < n; i++)
        {
            if (i < right) z[i] = Math.Min(right - i, z[i - left]);
            while (i + z[i] < n && s[z[i]].Equals(s[i + z[i]])) z[i]++;
            if (i + z[i] > right)
            {
                left = i;
                right = i + z[i];
            }
        }
        return z;
    }

    public static int[] Compute(string s) => Compute(s.ToCharArray());

    /// <summary>Every start position of pattern in text, using z of pattern + separator + text.</summary>
    public static List<int> Search(string text, string pattern)
    {
        var found = new List<int>();
        if (pattern.Length == 0) return found;
        var z = Compute(Join(pattern, text));
        var m = pattern.Length;
        for (var i = m + 1; i < z.Length; i++)
        {
            if (z[i] >= m) found.Add(i - m - 1);
        }
        return found;
    }

    /// <summary>For every position i of text: the longest common prefix of pattern and text[i..].</summary>
    public static int[] MatchLengths(string text, string pattern) => Compute(Join(pattern, text))[(pattern.Length + 1)..];

    /// <summary>The length of the shortest t with s = t repeated.</summary>
    public static int SmallestFullPeriod(string s)
    {
        var n = s.Length;
        var z = Compute(s);
        for (var p = 1; p < n; p++)
        {
            if (n % p == 0 && p + z[p] == n) return p;
        }
        return n;
    }

    private static int[] Join(string pattern, string text)
    {
        var joined = new int[pattern.Length + text.Length + 1];
        for (var i = 0; i < pattern.Length; i++) joined[i] = pattern[i];
        joined[pattern.Length] = -1;
        for (var i = 0; i < text.Length; i++) joined[pattern.Length + 1 + i] = text[i];
        return joined;
    }
}
