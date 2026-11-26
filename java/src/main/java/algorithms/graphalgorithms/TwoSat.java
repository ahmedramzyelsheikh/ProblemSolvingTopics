package algorithms.graphalgorithms;

import java.util.ArrayList;
import java.util.List;
import java.util.Optional;

public final class TwoSat {

    private final int n;
    private final List<List<Integer>> implications = new ArrayList<>();

    public TwoSat(int variables) {
        n = variables;
        for (int i = 0; i < 2 * variables; i++) implications.add(new ArrayList<>());
    }

    public void addClause(int a, boolean aValue, int b, boolean bValue) {
        check(a);
        check(b);
        implications.get(literal(a, !aValue)).add(literal(b, bValue));
        implications.get(literal(b, !bValue)).add(literal(a, aValue));
    }

    public void force(int a, boolean value) {
        addClause(a, value, a, value);
    }

    public void addImplication(int a, boolean aValue, int b, boolean bValue) {
        addClause(a, !aValue, b, bValue);
    }

    public void addEqual(int a, int b) {
        addImplication(a, true, b, true);
        addImplication(b, true, a, true);
    }

    public void addDifferent(int a, int b) {
        addClause(a, true, b, true);
        addClause(a, false, b, false);
    }

    public Optional<boolean[]> solve() {
        var scc = StronglyConnectedComponents.tarjan(implications);
        boolean[] value = new boolean[n];
        for (int a = 0; a < n; a++) {
            int t = scc.component()[literal(a, true)];
            int f = scc.component()[literal(a, false)];
            if (t == f) return Optional.empty();
            value[a] = t > f;
        }
        return Optional.of(value);
    }

    private static int literal(int a, boolean value) {
        return 2 * a + (value ? 0 : 1);
    }

    private void check(int a) {
        if (a < 0 || a >= n) throw new IndexOutOfBoundsException("variable out of range");
    }
}
