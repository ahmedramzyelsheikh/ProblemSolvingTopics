package algorithms.trees;

import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Collections;
import java.util.List;

public final class TreeTraversal {

    public record RootedTree(int[] parent, int[] depth, int[] subtreeSize, int[] preorder) {
    }

    public record BinaryTree(int[] left, int[] right, int root) {
    }

    private TreeTraversal() {
    }

    public static List<List<Integer>> adjacencyFromEdges(int n, int[][] edges) {
        List<List<Integer>> adjacency = new ArrayList<>();
        for (int i = 0; i < n; i++) adjacency.add(new ArrayList<>());
        for (int[] e : edges) {
            adjacency.get(e[0]).add(e[1]);
            adjacency.get(e[1]).add(e[0]);
        }
        return adjacency;
    }

    public static RootedTree rootTree(List<List<Integer>> adjacency, int root) {
        int n = adjacency.size();
        int[] parent = new int[n];
        int[] depth = new int[n];
        int[] size = new int[n];
        Arrays.fill(parent, -1);
        Arrays.fill(size, 1);
        int[] preorder = new int[n];
        int visited = 0;
        ArrayDeque<Integer> pending = new ArrayDeque<>();
        pending.push(root);
        while (!pending.isEmpty()) {
            int u = pending.pop();
            if (visited == n) throw new IllegalArgumentException("the graph has a cycle");
            preorder[visited++] = u;
            List<Integer> neighbours = adjacency.get(u);
            for (int i = neighbours.size() - 1; i >= 0; i--) {
                int v = neighbours.get(i);
                if (v == parent[u]) continue;
                parent[v] = u;
                depth[v] = depth[u] + 1;
                pending.push(v);
            }
        }
        if (visited != n) throw new IllegalArgumentException("the graph is not connected");
        for (int i = n - 1; i > 0; i--) size[parent[preorder[i]]] += size[preorder[i]];
        return new RootedTree(parent, depth, size, preorder);
    }

    public static List<List<Integer>> levelOrder(List<List<Integer>> adjacency, int root) {
        List<List<Integer>> levels = new ArrayList<>();
        int[] parent = new int[adjacency.size()];
        Arrays.fill(parent, -1);
        ArrayDeque<int[]> pending = new ArrayDeque<>();
        pending.add(new int[] {root, 0});
        while (!pending.isEmpty()) {
            int[] item = pending.poll();
            int u = item[0];
            int level = item[1];
            if (level == levels.size()) levels.add(new ArrayList<>());
            levels.get(level).add(u);
            for (int v : adjacency.get(u)) {
                if (v == parent[u]) continue;
                parent[v] = u;
                pending.add(new int[] {v, level + 1});
            }
        }
        return levels;
    }

    public static List<Integer> preorder(BinaryTree tree) {
        List<Integer> order = new ArrayList<>();
        ArrayDeque<Integer> pending = new ArrayDeque<>();
        if (tree.root() >= 0) pending.push(tree.root());
        while (!pending.isEmpty()) {
            int u = pending.pop();
            order.add(u);
            if (tree.right()[u] >= 0) pending.push(tree.right()[u]);
            if (tree.left()[u] >= 0) pending.push(tree.left()[u]);
        }
        return order;
    }

    public static List<Integer> inorder(BinaryTree tree) {
        List<Integer> order = new ArrayList<>();
        ArrayDeque<Integer> pending = new ArrayDeque<>();
        int u = tree.root();
        while (u >= 0 || !pending.isEmpty()) {
            while (u >= 0) {
                pending.push(u);
                u = tree.left()[u];
            }
            u = pending.pop();
            order.add(u);
            u = tree.right()[u];
        }
        return order;
    }

    public static List<Integer> postorder(BinaryTree tree) {
        List<Integer> order = new ArrayList<>();
        ArrayDeque<Integer> pending = new ArrayDeque<>();
        if (tree.root() >= 0) pending.push(tree.root());
        while (!pending.isEmpty()) {
            int u = pending.pop();
            order.add(u);
            if (tree.left()[u] >= 0) pending.push(tree.left()[u]);
            if (tree.right()[u] >= 0) pending.push(tree.right()[u]);
        }
        Collections.reverse(order);
        return order;
    }

    public static BinaryTree buildFromPreorderInorder(int[] pre, int[] in) {
        int n = pre.length;
        if (in.length != n) throw new IllegalArgumentException("traversals have different lengths");
        int[] left = new int[n];
        int[] right = new int[n];
        Arrays.fill(left, -1);
        Arrays.fill(right, -1);
        ArrayDeque<Integer> path = new ArrayDeque<>();
        if (n > 0) path.push(pre[0]);
        int j = 0;
        for (int i = 1; i < n; i++) {
            int node = pre[i];
            int top = path.peek();
            if (top != in[j]) {
                left[top] = node;
            } else {
                while (!path.isEmpty() && path.peek() == in[j]) {
                    top = path.pop();
                    j++;
                }
                right[top] = node;
            }
            path.push(node);
        }
        return new BinaryTree(left, right, n == 0 ? -1 : pre[0]);
    }
}
