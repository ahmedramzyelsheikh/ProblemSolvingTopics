namespace ProblemSolving.Algorithms.Strings;

public static class Lyndon
{
    /// <summary>A Lyndon word is non-empty and strictly smaller than all of its proper suffixes.</summary>
    public static bool IsLyndon(string s)
    {
        if (s.Length == 0) return false;
        for (var i = 1; i < s.Length; i++)
        {
            if (string.CompareOrdinal(s, i, s, 0, s.Length) <= 0) return false;
        }
        return true;
    }

    /// <summary>Duval: the unique factorisation into non-increasing Lyndon words, O(n).</summary>
    public static List<string> Factorization(string s)
    {
        var factors = new List<string>();
        var n = s.Length;
        var i = 0;
        while (i < n)
        {
            int j = i + 1, k = i;
            while (j < n && s[k] <= s[j])
            {
                k = s[k] < s[j] ? i : k + 1;
                j++;
            }
            while (i <= k)
            {
                factors.Add(s.Substring(i, j - k));
                i += j - k;
            }
        }
        return factors;
    }

    /// <summary>All Lyndon words of length 1 .. n over 0 .. k − 1 in lexicographic order.</summary>
    public static List<int[]> Words(int k, int n)
    {
        var words = new List<int[]>();
        if (k <= 0 || n <= 0) return words;
        var w = new List<int> { 0 };
        while (w.Count > 0)
        {
            words.Add(w.ToArray());
            var m = w.Count;
            while (w.Count < n) w.Add(w[^m]);
            while (w.Count > 0 && w[^1] == k - 1) w.RemoveAt(w.Count - 1);
            if (w.Count > 0) w[^1]++;
        }
        return words;
    }

    /// <summary>De Bruijn sequence B(k, n): Lyndon words whose length divides n, concatenated in order.</summary>
    public static int[] DeBruijn(int k, int n) => Words(k, n).Where(w => n % w.Length == 0).SelectMany(w => w).ToArray();
}
