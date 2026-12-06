package algorithms.advancedtechniques;

import java.util.ArrayList;
import java.util.HashMap;
import java.util.List;
import java.util.Map;
import java.util.PriorityQueue;

public final class Constructive {

    private Constructive() {
    }

    /** A permutation of 1..n with exactly k inversions, O(n), from a greedy Lehmer code. */
    public static int[] permutationWithInversions(int n, long k) {
        int[] result = new int[n];
        int largest = n;
        int i = 0;
        while (i < n && n - 1 - i > 0 && k >= n - 1 - i) {
            result[i] = largest--;
            k -= n - 1 - i;
            i++;
        }
        if (i < n) {
            int pick = (int) k + 1;
            result[i++] = pick;
            for (int v = 1; v <= largest; v++) {
                if (v != pick) result[i++] = v;
            }
        }
        return result;
    }

    /** Havel–Hakimi: a simple graph with the given degrees as edges {u, v}, or null if none exists. */
    public static List<int[]> havelHakimi(int[] degrees) {
        PriorityQueue<int[]> heap = new PriorityQueue<>((x, y) -> x[0] != y[0] ? Integer.compare(y[0], x[0]) : Integer.compare(y[1], x[1]));
        for (int v = 0; v < degrees.length; v++) {
            if (degrees[v] < 0) return null;
            if (degrees[v] > 0) heap.add(new int[] {degrees[v], v});
        }
        List<int[]> edges = new ArrayList<>();
        while (!heap.isEmpty()) {
            int[] top = heap.poll();
            int d = top[0];
            if (heap.size() < d) return null;
            List<int[]> taken = new ArrayList<>();
            for (int j = 0; j < d; j++) taken.add(heap.poll());
            for (int[] u : taken) {
                edges.add(new int[] {top[1], u[1]});
                if (u[0] > 1) heap.add(new int[] {u[0] - 1, u[1]});
            }
        }
        return edges;
    }

    /** No two equal values adjacent, or an empty array if some value occurs more than ⌈n / 2⌉ times. */
    public static int[] rearrangeNoAdjacentEqual(int[] a) {
        Map<Integer, Integer> frequency = new HashMap<>();
        for (int x : a) frequency.merge(x, 1, Integer::sum);
        List<int[]> groups = new ArrayList<>();
        for (Map.Entry<Integer, Integer> e : frequency.entrySet()) groups.add(new int[] {e.getValue(), e.getKey()});
        groups.sort((x, y) -> x[0] != y[0] ? Integer.compare(y[0], x[0]) : Integer.compare(y[1], x[1]));
        int n = a.length;
        if (!groups.isEmpty() && groups.get(0)[0] > (n + 1) / 2) return new int[0];
        int[] result = new int[n];
        int position = 0;
        for (int[] group : groups) {
            for (int c = 0; c < group[0]; c++) {
                if (position >= n) position = 1;
                result[position] = group[1];
                position += 2;
            }
        }
        return result;
    }
}
