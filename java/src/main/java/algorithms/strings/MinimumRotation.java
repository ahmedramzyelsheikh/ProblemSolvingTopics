package algorithms.strings;

public final class MinimumRotation {

    private MinimumRotation() {
    }

    /** The smallest index r whose rotation is lexicographically minimal, O(n), by Duval on s + s. */
    public static int index(String s) {
        int n = s.length();
        String t = s + s;
        int i = 0;
        int answer = 0;
        while (i < n) {
            answer = i;
            int j = i + 1;
            int k = i;
            while (j < 2 * n && t.charAt(k) <= t.charAt(j)) {
                k = t.charAt(k) < t.charAt(j) ? i : k + 1;
                j++;
            }
            while (i <= k) i += j - k;
        }
        return answer;
    }

    /** The lexicographically minimal rotation: a canonical form for circular strings. */
    public static String canonical(String s) {
        int r = index(s);
        return s.substring(r) + s.substring(0, r);
    }

    public static boolean areRotations(String a, String b) {
        return a.length() == b.length() && canonical(a).equals(canonical(b));
    }
}
