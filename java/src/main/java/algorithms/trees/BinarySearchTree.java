package algorithms.trees;

import algorithms.trees.TreeTraversal.BinaryTree;
import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.List;
import java.util.OptionalLong;

public final class BinarySearchTree {

    private final List<long[]> keys = new ArrayList<>();
    private final List<int[]> links = new ArrayList<>();
    private final ArrayDeque<Integer> free = new ArrayDeque<>();
    private int root = -1;
    private int size;

    public boolean insert(long key) {
        int parent = -1;
        int u = root;
        while (u >= 0) {
            if (key == key(u)) return false;
            parent = u;
            u = key < key(u) ? left(u) : right(u);
        }
        int created = allocate(key);
        if (parent < 0) root = created;
        else if (key < key(parent)) links.get(parent)[0] = created;
        else links.get(parent)[1] = created;
        size++;
        return true;
    }

    public boolean contains(long key) {
        int u = root;
        while (u >= 0) {
            if (key == key(u)) return true;
            u = key < key(u) ? left(u) : right(u);
        }
        return false;
    }

    public boolean remove(long key) {
        int parent = -1;
        int u = root;
        while (u >= 0 && key(u) != key) {
            parent = u;
            u = key < key(u) ? left(u) : right(u);
        }
        if (u < 0) return false;
        if (left(u) >= 0 && right(u) >= 0) {
            int successorParent = u;
            int successor = right(u);
            while (left(successor) >= 0) {
                successorParent = successor;
                successor = left(successor);
            }
            keys.get(u)[0] = key(successor);
            parent = successorParent;
            u = successor;
        }
        int child = left(u) >= 0 ? left(u) : right(u);
        if (parent < 0) root = child;
        else if (left(parent) == u) links.get(parent)[0] = child;
        else links.get(parent)[1] = child;
        free.push(u);
        size--;
        return true;
    }

    public OptionalLong lowerBound(long key) {
        OptionalLong best = OptionalLong.empty();
        int u = root;
        while (u >= 0) {
            if (key(u) >= key) {
                best = OptionalLong.of(key(u));
                u = left(u);
            } else {
                u = right(u);
            }
        }
        return best;
    }

    public List<Long> sortedKeys() {
        List<Long> result = new ArrayList<>();
        ArrayDeque<Integer> pending = new ArrayDeque<>();
        int u = root;
        while (u >= 0 || !pending.isEmpty()) {
            while (u >= 0) {
                pending.push(u);
                u = left(u);
            }
            u = pending.pop();
            result.add(key(u));
            u = right(u);
        }
        return result;
    }

    public int height() {
        int best = 0;
        ArrayDeque<int[]> pending = new ArrayDeque<>();
        if (root >= 0) pending.push(new int[] {root, 1});
        while (!pending.isEmpty()) {
            int[] item = pending.pop();
            best = Math.max(best, item[1]);
            if (left(item[0]) >= 0) pending.push(new int[] {left(item[0]), item[1] + 1});
            if (right(item[0]) >= 0) pending.push(new int[] {right(item[0]), item[1] + 1});
        }
        return best;
    }

    public int size() {
        return size;
    }

    public static boolean isValid(BinaryTree tree, long[] value) {
        List<Integer> order = TreeTraversal.inorder(tree);
        for (int i = 1; i < order.size(); i++) {
            if (value[order.get(i - 1)] >= value[order.get(i)]) return false;
        }
        return true;
    }

    private long key(int u) {
        return keys.get(u)[0];
    }

    private int left(int u) {
        return links.get(u)[0];
    }

    private int right(int u) {
        return links.get(u)[1];
    }

    private int allocate(long key) {
        if (!free.isEmpty()) {
            int index = free.pop();
            keys.set(index, new long[] {key});
            links.set(index, new int[] {-1, -1});
            return index;
        }
        keys.add(new long[] {key});
        links.add(new int[] {-1, -1});
        return keys.size() - 1;
    }
}
