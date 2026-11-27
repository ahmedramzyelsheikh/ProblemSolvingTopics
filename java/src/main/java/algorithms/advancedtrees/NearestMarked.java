package algorithms.advancedtrees;

import java.util.Arrays;
import java.util.List;

public final class NearestMarked {

    private final CentroidDecomposition decomposition;
    private final int[] best;

    public NearestMarked(List<List<Integer>> adjacency) {
        decomposition = new CentroidDecomposition(adjacency);
        best = new int[adjacency.size()];
        Arrays.fill(best, Integer.MAX_VALUE);
    }

    public void mark(int v) {
        for (CentroidDecomposition.Ancestor a : decomposition.ancestors(v)) {
            best[a.centroid()] = Math.min(best[a.centroid()], a.distance());
        }
    }

    public int nearest(int v) {
        long answer = Long.MAX_VALUE;
        for (CentroidDecomposition.Ancestor a : decomposition.ancestors(v)) {
            if (best[a.centroid()] != Integer.MAX_VALUE) answer = Math.min(answer, (long) best[a.centroid()] + a.distance());
        }
        return answer == Long.MAX_VALUE ? -1 : (int) answer;
    }
}
