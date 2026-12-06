namespace ProblemSolving.Algorithms.Strings;

/// <summary>
/// Odd[i]: the longest odd palindrome centred at i has length 2·Odd[i] − 1.
/// Even[i]: the longest even palindrome centred between i − 1 and i has length 2·Even[i].
/// </summary>
public sealed class Manacher
{
    public Manacher(string s)
    {
        var n = s.Length;
        Odd = new int[n];
        Even = new int[n];
        for (int i = 0, left = 0, right = -1; i < n; i++)
        {
            var k = i > right ? 1 : Math.Min(Odd[left + right - i], right - i + 1);
            while (i - k >= 0 && i + k < n && s[i - k] == s[i + k]) k++;
            Odd[i] = k--;
            if (i + k > right)
            {
                left = i - k;
                right = i + k;
            }
        }
        for (int i = 0, left = 0, right = -1; i < n; i++)
        {
            var k = i > right ? 0 : Math.Min(Even[left + right - i + 1], right - i + 1);
            while (i - k - 1 >= 0 && i + k < n && s[i - k - 1] == s[i + k]) k++;
            Even[i] = k--;
            if (i + k > right)
            {
                left = i - k - 1;
                right = i + k;
            }
        }
    }

    public int[] Odd { get; }

    public int[] Even { get; }

    /// <summary>Is s[left, right) a palindrome? O(1).</summary>
    public bool IsPalindrome(int left, int right)
    {
        var length = right - left;
        if (length <= 1) return true;
        var centre = left + length / 2;
        return length % 2 == 1 ? Odd[centre] >= length / 2 + 1 : Even[centre] >= length / 2;
    }

    /// <summary>The leftmost longest palindromic substring as (start, length).</summary>
    public static (int Start, int Length) LongestPalindrome(string s)
    {
        var m = new Manacher(s);
        var best = (Start: 0, Length: 0);
        for (var i = 0; i < s.Length; i++)
        {
            var oddLength = 2 * m.Odd[i] - 1;
            var oddStart = i - m.Odd[i] + 1;
            if (oddLength > best.Length || (oddLength == best.Length && oddStart < best.Start)) best = (oddStart, oddLength);
            var evenLength = 2 * m.Even[i];
            var evenStart = i - m.Even[i];
            if (evenLength > best.Length || (evenLength == best.Length && evenStart < best.Start)) best = (evenStart, evenLength);
        }
        return best;
    }

    /// <summary>Number of palindromic substrings, counted by position.</summary>
    public static long CountPalindromicSubstrings(string s)
    {
        var m = new Manacher(s);
        long total = 0;
        for (var i = 0; i < s.Length; i++) total += m.Odd[i] + m.Even[i];
        return total;
    }
}
