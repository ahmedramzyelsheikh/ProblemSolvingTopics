package algorithms.trees;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import java.util.OptionalLong;

public final class WeightedDsu {

    private final int[] parent;
    private final int[] size;
    private final long[] offset;

    public WeightedDsu(int n) {
        parent = new int[n];
        size = new int[n];
        offset = new long[n];
        for (int i = 0; i < n; i++) parent[i] = i;
        Arrays.fill(size, 1);
    }

    public int find(int x) {
        List<Integer> path = new ArrayList<>();
        while (parent[x] != x) {
            path.add(x);
            x = parent[x];
        }
        for (int i = path.size() - 1; i >= 0; i--) {
            int v = path.get(i);
            int p = parent[v];
            if (p != x) offset[v] += offset[p];
            parent[v] = x;
        }
        return x;
    }

    public long potential(int x) {
        find(x);
        return offset[x];
    }

    public boolean unite(int a, int b, long difference) {
        int ra = find(a);
        int rb = find(b);
        long pa = offset[a];
        long pb = offset[b];
        if (ra == rb) return pb - pa == difference;
        long rootDifference = difference + pa - pb;
        if (size[ra] >= size[rb]) {
            parent[rb] = ra;
            offset[rb] = rootDifference;
            size[ra] += size[rb];
        } else {
            parent[ra] = rb;
            offset[ra] = -rootDifference;
            size[rb] += size[ra];
        }
        return true;
    }

    public OptionalLong difference(int a, int b) {
        if (find(a) != find(b)) return OptionalLong.empty();
        return OptionalLong.of(offset[b] - offset[a]);
    }
}
