package algorithms.trees;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import java.util.Optional;

public final class ParityDsu {

    private final int[] parent;
    private final int[] size;
    private final int[] parity;

    public ParityDsu(int n) {
        parent = new int[n];
        size = new int[n];
        parity = new int[n];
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
            if (p != x) parity[v] ^= parity[p];
            parent[v] = x;
        }
        return x;
    }

    public boolean unite(int a, int b, boolean different) {
        int ra = find(a);
        int rb = find(b);
        int relation = parity[a] ^ parity[b] ^ (different ? 1 : 0);
        if (ra == rb) return relation == 0;
        int keep = size[ra] >= size[rb] ? ra : rb;
        int attach = keep == ra ? rb : ra;
        parent[attach] = keep;
        parity[attach] = relation;
        size[keep] += size[attach];
        return true;
    }

    public Optional<Boolean> different(int a, int b) {
        if (find(a) != find(b)) return Optional.empty();
        return Optional.of(parity[a] != parity[b]);
    }
}
