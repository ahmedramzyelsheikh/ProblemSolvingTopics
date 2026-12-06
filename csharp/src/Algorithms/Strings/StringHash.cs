namespace ProblemSolving.Algorithms.Strings;

/// <summary>Polynomial hash modulo the Mersenne prime 2^61 − 1 with a random base; Get(l, r) hashes s[l, r).</summary>
public sealed class StringHash
{
    public const ulong Mod = (1UL << 61) - 1;
    private readonly ulong[] _prefix;
    private readonly ulong[] _power;

    public StringHash(string s, ulong? baseValue = null)
    {
        Base = baseValue ?? RandomBase();
        _prefix = new ulong[s.Length + 1];
        _power = new ulong[s.Length + 1];
        _power[0] = 1;
        for (var i = 0; i < s.Length; i++)
        {
            _prefix[i + 1] = Add(Mul(_prefix[i], Base), (ulong)s[i] + 1);
            _power[i + 1] = Mul(_power[i], Base);
        }
    }

    public ulong Base { get; }

    public int Length => _prefix.Length - 1;

    public static ulong Mul(ulong a, ulong b)
    {
        var product = (UInt128)a * b;
        var result = (ulong)(product & Mod) + (ulong)(product >> 61);
        return result >= Mod ? result - Mod : result;
    }

    public static ulong RandomBase() => 1000 + (ulong)Random.Shared.NextInt64((long)(Mod - 2000));

    public ulong Get(int left, int right) => Sub(_prefix[right], Mul(_prefix[left], _power[right - left]));

    /// <summary>Every start position of pattern in text (Rabin–Karp).</summary>
    public static List<int> RabinKarp(string text, string pattern, ulong? baseValue = null)
    {
        var found = new List<int>();
        if (pattern.Length == 0 || pattern.Length > text.Length) return found;
        var b = baseValue ?? RandomBase();
        var t = new StringHash(text, b);
        var target = new StringHash(pattern, b).Get(0, pattern.Length);
        for (var i = 0; i + pattern.Length <= text.Length; i++)
        {
            if (t.Get(i, i + pattern.Length) == target) found.Add(i);
        }
        return found;
    }

    /// <summary>Length of the longest common prefix of the suffixes starting at i and j.</summary>
    public int LongestCommonPrefix(int i, int j)
    {
        int low = 0, high = Length - Math.Max(i, j);
        while (low < high)
        {
            var mid = (low + high + 1) / 2;
            if (Get(i, i + mid) == Get(j, j + mid)) low = mid;
            else high = mid - 1;
        }
        return low;
    }

    /// <summary>Lexicographic comparison of s[l1, r1) and s[l2, r2): −1, 0 or 1.</summary>
    public int CompareSubstrings(string s, int l1, int r1, int l2, int r2)
    {
        int len1 = r1 - l1, len2 = r2 - l2;
        var common = Math.Min(LongestCommonPrefix(l1, l2), Math.Min(len1, len2));
        if (common == len1 || common == len2) return len1.CompareTo(len2);
        return s[l1 + common] < s[l2 + common] ? -1 : 1;
    }

    /// <summary>Length of the longest substring that occurs at least twice (occurrences may overlap).</summary>
    public static int LongestRepeatedSubstring(string s, ulong? baseValue = null)
    {
        var h = new StringHash(s, baseValue);
        bool Repeats(int length)
        {
            var seen = new HashSet<ulong>();
            for (var i = 0; i + length <= s.Length; i++)
            {
                if (!seen.Add(h.Get(i, i + length))) return true;
            }
            return false;
        }
        int low = 0, high = Math.Max(0, s.Length - 1);
        while (low < high)
        {
            var mid = (low + high + 1) / 2;
            if (Repeats(mid)) low = mid;
            else high = mid - 1;
        }
        return low;
    }

    private static ulong Add(ulong a, ulong b)
    {
        a += b;
        return a >= Mod ? a - Mod : a;
    }

    private static ulong Sub(ulong a, ulong b) => a >= b ? a - b : a + Mod - b;
}
