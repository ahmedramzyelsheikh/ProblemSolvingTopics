namespace ProblemSolving.Algorithms.Strings;

public static class MinimumRotation
{
    /// <summary>The smallest index r whose rotation is lexicographically minimal, O(n), by Duval on s + s.</summary>
    public static int Index(string s)
    {
        var n = s.Length;
        var t = s + s;
        int i = 0, answer = 0;
        while (i < n)
        {
            answer = i;
            int j = i + 1, k = i;
            while (j < 2 * n && t[k] <= t[j])
            {
                k = t[k] < t[j] ? i : k + 1;
                j++;
            }
            while (i <= k) i += j - k;
        }
        return answer;
    }

    /// <summary>The lexicographically minimal rotation: a canonical form for circular strings.</summary>
    public static string Canonical(string s)
    {
        var r = Index(s);
        return s[r..] + s[..r];
    }

    public static bool AreRotations(string a, string b) => a.Length == b.Length && Canonical(a) == Canonical(b);
}
