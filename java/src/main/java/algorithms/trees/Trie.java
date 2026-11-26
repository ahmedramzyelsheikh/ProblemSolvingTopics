package algorithms.trees;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public final class Trie {

    private final List<int[]> next = new ArrayList<>();
    private final List<int[]> counts = new ArrayList<>();

    public Trie() {
        addNode();
    }

    public void insert(String word) {
        int u = 0;
        counts.get(u)[0]++;
        for (int i = 0; i < word.length(); i++) {
            int letter = indexOf(word.charAt(i));
            if (next.get(u)[letter] < 0) {
                next.get(u)[letter] = next.size();
                addNode();
            }
            u = next.get(u)[letter];
            counts.get(u)[0]++;
        }
        counts.get(u)[1]++;
    }

    public boolean remove(String word) {
        if (count(word) == 0) return false;
        int u = 0;
        counts.get(u)[0]--;
        for (int i = 0; i < word.length(); i++) {
            u = next.get(u)[indexOf(word.charAt(i))];
            counts.get(u)[0]--;
        }
        counts.get(u)[1]--;
        return true;
    }

    public int count(String word) {
        int u = walk(word);
        return u < 0 ? 0 : counts.get(u)[1];
    }

    public int countPrefix(String prefix) {
        int u = walk(prefix);
        return u < 0 ? 0 : counts.get(u)[0];
    }

    public int nodeCount() {
        return next.size();
    }

    private void addNode() {
        int[] children = new int[26];
        Arrays.fill(children, -1);
        next.add(children);
        counts.add(new int[2]);
    }

    private static int indexOf(char c) {
        if (c < 'a' || c > 'z') throw new IllegalArgumentException("only lowercase letters are supported");
        return c - 'a';
    }

    private int walk(String s) {
        int u = 0;
        for (int i = 0; i < s.length(); i++) {
            u = next.get(u)[indexOf(s.charAt(i))];
            if (u < 0) return -1;
        }
        return u;
    }
}
