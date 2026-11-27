using System.Text;

namespace ProblemSolving.Algorithms.DynamicProgramming;

public static class SequenceAlignment
{
    public static int LcsLength(string a, string b)
    {
        var previous = new int[b.Length + 1];
        var current = new int[b.Length + 1];
        for (var i = 1; i <= a.Length; i++)
        {
            for (var j = 1; j <= b.Length; j++)
                current[j] = a[i - 1] == b[j - 1] ? previous[j - 1] + 1 : Math.Max(previous[j], current[j - 1]);
            (previous, current) = (current, previous);
        }
        return previous[b.Length];
    }

    public static string LcsString(string a, string b)
    {
        int n = a.Length, m = b.Length;
        var best = new int[n + 1, m + 1];
        for (var i = 1; i <= n; i++)
            for (var j = 1; j <= m; j++)
                best[i, j] = a[i - 1] == b[j - 1] ? best[i - 1, j - 1] + 1 : Math.Max(best[i - 1, j], best[i, j - 1]);
        var result = new StringBuilder();
        for (int i = n, j = m; i > 0 && j > 0;)
        {
            if (a[i - 1] == b[j - 1])
            {
                result.Append(a[i - 1]);
                i--;
                j--;
            }
            else if (best[i - 1, j] >= best[i, j - 1])
            {
                i--;
            }
            else
            {
                j--;
            }
        }
        var chars = result.ToString().ToCharArray();
        Array.Reverse(chars);
        return new string(chars);
    }

    public static int EditDistance(string a, string b)
    {
        var previous = Enumerable.Range(0, b.Length + 1).ToArray();
        var current = new int[b.Length + 1];
        for (var i = 1; i <= a.Length; i++)
        {
            current[0] = i;
            for (var j = 1; j <= b.Length; j++)
            {
                var replace = previous[j - 1] + (a[i - 1] == b[j - 1] ? 0 : 1);
                current[j] = Math.Min(replace, Math.Min(previous[j] + 1, current[j - 1] + 1));
            }
            (previous, current) = (current, previous);
        }
        return previous[b.Length];
    }

    public static int LongestPalindromicSubsequence(string s)
    {
        var reversed = s.ToCharArray();
        Array.Reverse(reversed);
        return LcsLength(s, new string(reversed));
    }
}
