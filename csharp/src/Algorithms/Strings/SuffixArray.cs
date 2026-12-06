namespace ProblemSolving.Algorithms.Strings;

public static class SuffixArray
{
    /// <summary>Suffix array by prefix doubling over cyclic shifts with counting sort, O(n log n).</summary>
    public static int[] Build(IReadOnlyList<int> s)
    {
        var values = s.Distinct().Order().ToArray();
        var n = s.Count + 1;
        var classes = new int[n];
        for (var i = 0; i + 1 < n; i++) classes[i] = Array.BinarySearch(values, s[i]) + 1;
        var alphabet = values.Length + 1;
        var order = new int[n];
        var count = new int[Math.Max(alphabet, n)];
        for (var i = 0; i < n; i++) count[classes[i]]++;
        for (var c = 1; c < alphabet; c++) count[c] += count[c - 1];
        for (var i = n - 1; i >= 0; i--) order[--count[classes[i]]] = i;

        var shifted = new int[n];
        var nextClasses = new int[n];
        var classCount = alphabet;
        for (var half = 1; half < n; half *= 2)
        {
            for (var i = 0; i < n; i++) shifted[i] = (order[i] - half + n) % n;
            Array.Clear(count, 0, classCount);
            for (var i = 0; i < n; i++) count[classes[shifted[i]]]++;
            for (var c = 1; c < classCount; c++) count[c] += count[c - 1];
            for (var i = n - 1; i >= 0; i--) order[--count[classes[shifted[i]]]] = shifted[i];
            nextClasses[order[0]] = 0;
            classCount = 1;
            for (var i = 1; i < n; i++)
            {
                int a = order[i], b = order[i - 1];
                if (classes[a] != classes[b] || classes[(a + half) % n] != classes[(b + half) % n]) classCount++;
                nextClasses[a] = classCount - 1;
            }
            (classes, nextClasses) = (nextClasses, classes);
            if (classCount == n) break;
        }
        return order[1..];
    }

    public static int[] Build(string s) => Build(s.Select(c => (int)c).ToArray());

    /// <summary>Kasai: lcp[i] = longest common prefix of the suffixes sa[i] and sa[i + 1], O(n).</summary>
    public static int[] Lcp(IReadOnlyList<int> s, int[] sa)
    {
        var n = sa.Length;
        var rank = new int[n];
        for (var i = 0; i < n; i++) rank[sa[i]] = i;
        var lcp = new int[Math.Max(0, n - 1)];
        for (int i = 0, k = 0; i < n; i++)
        {
            if (rank[i] == n - 1)
            {
                k = 0;
                continue;
            }
            var j = sa[rank[i] + 1];
            while (i + k < n && j + k < n && s[i + k] == s[j + k]) k++;
            lcp[rank[i]] = k;
            if (k > 0) k--;
        }
        return lcp;
    }

    public static int[] Lcp(string s, int[] sa) => Lcp(s.Select(c => (int)c).ToArray(), sa);

    /// <summary>Number of distinct non-empty substrings: n(n + 1)/2 − Σ lcp.</summary>
    public static long CountDistinctSubstrings(string s)
    {
        var lcp = Lcp(s, Build(s));
        long n = s.Length;
        return n * (n + 1) / 2 - lcp.Sum(x => (long)x);
    }

    /// <summary>The k-th (1-based) distinct substring in lexicographic order; empty if k is too large.</summary>
    public static string KthDistinctSubstring(string s, long k)
    {
        var sa = Build(s);
        var lcp = Lcp(s, sa);
        for (var i = 0; i < s.Length; i++)
        {
            var shared = i == 0 ? 0 : lcp[i - 1];
            long fresh = s.Length - sa[i] - shared;
            if (k <= fresh) return s.Substring(sa[i], shared + (int)k);
            k -= fresh;
        }
        return "";
    }

    /// <summary>Number of occurrences of pattern in s: two binary searches over the suffix array.</summary>
    public static int CountOccurrences(string s, int[] sa, string pattern)
    {
        // Compares the first |pattern| characters of the suffix (fewer if it is shorter) with pattern.
        int Compare(int start) => Math.Sign(string.CompareOrdinal(s, start, pattern, 0, pattern.Length));
        int First(bool strict)
        {
            int low = 0, high = sa.Length;
            while (low < high)
            {
                var mid = (low + high) / 2;
                var c = Compare(sa[mid]);
                if (c < 0 || (!strict && c == 0)) low = mid + 1;
                else high = mid;
            }
            return low;
        }
        return First(false) - First(true);
    }

    /// <summary>Length of the longest common substring of a and b, via the suffix array of a + separator + b.</summary>
    public static int LongestCommonSubstring(string a, string b)
    {
        var joined = a.Select(c => (int)c).Append(-1).Concat(b.Select(c => (int)c)).ToArray();
        var sa = Build(joined);
        var lcp = Lcp(joined, sa);
        var best = 0;
        for (var i = 0; i + 1 < sa.Length; i++)
        {
            if (sa[i] < a.Length != sa[i + 1] < a.Length) best = Math.Max(best, lcp[i]);
        }
        return best;
    }
}
