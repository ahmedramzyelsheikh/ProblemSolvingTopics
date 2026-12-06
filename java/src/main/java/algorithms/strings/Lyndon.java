package algorithms.strings;

import java.util.ArrayList;
import java.util.List;

public final class Lyndon {

    private Lyndon() {
    }

    /** A Lyndon word is non-empty and strictly smaller than all of its proper suffixes. */
    public static boolean isLyndon(String s) {
        if (s.isEmpty()) return false;
        for (int i = 1; i < s.length(); i++) {
            if (s.substring(i).compareTo(s) <= 0) return false;
        }
        return true;
    }

    /** Duval: the unique factorisation into non-increasing Lyndon words, O(n). */
    public static List<String> factorization(String s) {
        List<String> factors = new ArrayList<>();
        int n = s.length();
        int i = 0;
        while (i < n) {
            int j = i + 1;
            int k = i;
            while (j < n && s.charAt(k) <= s.charAt(j)) {
                k = s.charAt(k) < s.charAt(j) ? i : k + 1;
                j++;
            }
            while (i <= k) {
                factors.add(s.substring(i, i + j - k));
                i += j - k;
            }
        }
        return factors;
    }

    /** All Lyndon words of length 1 .. n over 0 .. k − 1 in lexicographic order. */
    public static List<int[]> words(int k, int n) {
        List<int[]> words = new ArrayList<>();
        if (k <= 0 || n <= 0) return words;
        List<Integer> w = new ArrayList<>(List.of(0));
        while (!w.isEmpty()) {
            words.add(w.stream().mapToInt(Integer::intValue).toArray());
            int m = w.size();
            while (w.size() < n) w.add(w.get(w.size() - m));
            while (!w.isEmpty() && w.get(w.size() - 1) == k - 1) w.remove(w.size() - 1);
            if (!w.isEmpty()) w.set(w.size() - 1, w.get(w.size() - 1) + 1);
        }
        return words;
    }

    /** De Bruijn sequence B(k, n): Lyndon words whose length divides n, concatenated in order. */
    public static int[] deBruijn(int k, int n) {
        List<Integer> sequence = new ArrayList<>();
        for (int[] word : words(k, n)) {
            if (n % word.length == 0) {
                for (int x : word) sequence.add(x);
            }
        }
        return sequence.stream().mapToInt(Integer::intValue).toArray();
    }
}
