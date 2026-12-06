package algorithms.gametheory;

import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public final class SpragueGrundy {

    private SpragueGrundy() {
    }

    /** Minimum excluded value: the smallest non-negative integer not in values. */
    public static int mex(List<Integer> values) {
        boolean[] seen = new boolean[values.size() + 1];
        for (int v : values) {
            if (v >= 0 && v < seen.length) seen[v] = true;
        }
        int m = 0;
        while (seen[m]) m++;
        return m;
    }

    /** Grundy numbers of a subtraction game for heap sizes 0 .. n. */
    public static int[] subtraction(int n, int[] moves) {
        int[] g = new int[n + 1];
        for (int i = 1; i <= n; i++) {
            List<Integer> options = new ArrayList<>();
            for (int m : moves) {
                if (m <= i) options.add(g[i - m]);
            }
            g[i] = mex(options);
        }
        return g;
    }

    /** Grundy numbers of every position of an acyclic game graph. */
    public static int[] ofDag(List<List<Integer>> moves) {
        int n = moves.size();
        int[] g = new int[n];
        Arrays.fill(g, -1);
        ArrayDeque<Integer> stack = new ArrayDeque<>();
        for (int start = 0; start < n; start++) {
            if (g[start] >= 0) continue;
            stack.push(start);
            while (!stack.isEmpty()) {
                int v = stack.peek();
                boolean ready = true;
                for (int u : moves.get(v)) {
                    if (g[u] >= 0) continue;
                    stack.push(u);
                    ready = false;
                }
                if (!ready) continue;
                stack.pop();
                if (g[v] >= 0) continue;
                List<Integer> options = new ArrayList<>();
                for (int u : moves.get(v)) options.add(g[u]);
                g[v] = mex(options);
            }
        }
        return g;
    }

    /** Grundy's game (split a heap into two different non-empty heaps): values for 0 .. n, O(n²). */
    public static int[] splitGame(int n) {
        int[] g = new int[n + 1];
        for (int i = 3; i <= n; i++) {
            List<Integer> options = new ArrayList<>();
            for (int a = 1; 2 * a < i; a++) options.add(g[a] ^ g[i - a]);
            g[i] = mex(options);
        }
        return g;
    }

    /** A sum of independent games is a first-player win exactly when the XOR of the Grundy values is non-zero. */
    public static boolean sumFirstPlayerWins(int... grundyValues) {
        int x = 0;
        for (int g : grundyValues) x ^= g;
        return x != 0;
    }
}
