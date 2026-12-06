package algorithms.strings;

/**
 * odd[i]: the longest odd palindrome centred at i has length 2·odd[i] − 1. even[i]: the longest even palindrome
 * centred between i − 1 and i has length 2·even[i].
 */
public final class Manacher {

    private final int[] odd;
    private final int[] even;

    public Manacher(String s) {
        int n = s.length();
        odd = new int[n];
        even = new int[n];
        for (int i = 0, left = 0, right = -1; i < n; i++) {
            int k = i > right ? 1 : Math.min(odd[left + right - i], right - i + 1);
            while (i - k >= 0 && i + k < n && s.charAt(i - k) == s.charAt(i + k)) k++;
            odd[i] = k--;
            if (i + k > right) {
                left = i - k;
                right = i + k;
            }
        }
        for (int i = 0, left = 0, right = -1; i < n; i++) {
            int k = i > right ? 0 : Math.min(even[left + right - i + 1], right - i + 1);
            while (i - k - 1 >= 0 && i + k < n && s.charAt(i - k - 1) == s.charAt(i + k)) k++;
            even[i] = k--;
            if (i + k > right) {
                left = i - k - 1;
                right = i + k;
            }
        }
    }

    public int[] odd() {
        return odd.clone();
    }

    public int[] even() {
        return even.clone();
    }

    /** Is s[left, right) a palindrome? O(1). */
    public boolean isPalindrome(int left, int right) {
        int length = right - left;
        if (length <= 1) return true;
        int centre = left + length / 2;
        return length % 2 == 1 ? odd[centre] >= length / 2 + 1 : even[centre] >= length / 2;
    }

    /** The leftmost longest palindromic substring as {start, length}. */
    public static int[] longestPalindrome(String s) {
        Manacher m = new Manacher(s);
        int bestStart = 0;
        int bestLength = 0;
        for (int i = 0; i < s.length(); i++) {
            int oddLength = 2 * m.odd[i] - 1;
            int oddStart = i - m.odd[i] + 1;
            if (oddLength > bestLength || (oddLength == bestLength && oddStart < bestStart)) {
                bestStart = oddStart;
                bestLength = oddLength;
            }
            int evenLength = 2 * m.even[i];
            int evenStart = i - m.even[i];
            if (evenLength > bestLength || (evenLength == bestLength && evenStart < bestStart)) {
                bestStart = evenStart;
                bestLength = evenLength;
            }
        }
        return new int[] {bestStart, bestLength};
    }

    /** Number of palindromic substrings, counted by position. */
    public static long countPalindromicSubstrings(String s) {
        Manacher m = new Manacher(s);
        long total = 0;
        for (int i = 0; i < s.length(); i++) total += m.odd[i] + m.even[i];
        return total;
    }
}
