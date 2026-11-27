package algorithms.advancedtrees;

import algorithms.trees.EulerTour;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Comparator;
import java.util.List;

public final class VirtualTreeBuilder {

    public record VirtualTree(int[] vertices, int[] parent) {
    }

    private final EulerTour tour;
    private final BinaryLifting lifting;

    public VirtualTreeBuilder(List<List<Integer>> adjacency, int root) {
        tour = EulerTour.build(adjacency, root);
        lifting = new BinaryLifting(adjacency, root);
    }

    public VirtualTree build(int[] keys) {
        Comparator<Integer> byEntry = Comparator.comparingInt(v -> tour.tin()[v]);
        List<Integer> sorted = new ArrayList<>(Arrays.stream(keys).distinct().boxed().sorted(byEntry).toList());
        if (sorted.isEmpty()) return new VirtualTree(new int[0], new int[0]);
        int count = sorted.size();
        for (int i = 0; i + 1 < count; i++) sorted.add(lifting.lca(sorted.get(i), sorted.get(i + 1)));
        int[] vertices = sorted.stream().distinct().sorted(byEntry).mapToInt(Integer::intValue).toArray();
        int[] parent = new int[vertices.length];
        Arrays.fill(parent, -1);
        int[] stack = new int[vertices.length];
        int top = 0;
        for (int i = 0; i < vertices.length; i++) {
            while (top > 0 && !tour.isAncestor(vertices[stack[top - 1]], vertices[i])) top--;
            if (top > 0) parent[i] = stack[top - 1];
            stack[top++] = i;
        }
        return new VirtualTree(vertices, parent);
    }

    public long steinerEdges(int[] keys) {
        VirtualTree tree = build(keys);
        long edges = 0;
        for (int i = 0; i < tree.vertices().length; i++) {
            if (tree.parent()[i] >= 0) edges += lifting.depth(tree.vertices()[i]) - lifting.depth(tree.vertices()[tree.parent()[i]]);
        }
        return edges;
    }
}
