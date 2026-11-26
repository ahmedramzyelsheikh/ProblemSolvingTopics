package algorithms.graphalgorithms;

import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.Random;
import org.junit.jupiter.api.Test;

class TwoSatTest {

    @Test
    void solvesExactlyWhenSatisfiable() {
        TwoSat simple = new TwoSat(2);
        simple.addClause(0, true, 1, true);
        simple.force(0, false);
        assertArrayEquals(new boolean[] {false, true}, simple.solve().orElseThrow());
        TwoSat impossible = new TwoSat(1);
        impossible.force(0, true);
        impossible.force(0, false);
        assertTrue(impossible.solve().isEmpty());
        TwoSat relations = new TwoSat(3);
        relations.addEqual(0, 1);
        relations.addDifferent(1, 2);
        relations.force(2, true);
        assertArrayEquals(new boolean[] {false, false, true}, relations.solve().orElseThrow());
        assertThrows(IndexOutOfBoundsException.class, () -> relations.force(3, true));
        Random random = new Random(612);
        for (int iteration = 0; iteration < 400; iteration++) {
            int n = 1 + random.nextInt(8);
            int m = random.nextInt(20);
            int[][] clauses = new int[m][];
            TwoSat sat = new TwoSat(n);
            for (int i = 0; i < m; i++) {
                clauses[i] = new int[] {random.nextInt(n), random.nextInt(2), random.nextInt(n), random.nextInt(2)};
                sat.addClause(clauses[i][0], clauses[i][1] == 1, clauses[i][2], clauses[i][3] == 1);
            }
            boolean exists = false;
            for (int mask = 0; mask < (1 << n) && !exists; mask++) {
                boolean[] x = new boolean[n];
                for (int i = 0; i < n; i++) x[i] = ((mask >> i) & 1) == 1;
                exists = satisfied(clauses, x);
            }
            var answer = sat.solve();
            assertEquals(exists, answer.isPresent());
            answer.ifPresent(x -> assertTrue(satisfied(clauses, x)));
        }
    }

    private static boolean satisfied(int[][] clauses, boolean[] x) {
        for (int[] c : clauses) if (x[c[0]] != (c[1] == 1) && x[c[2]] != (c[3] == 1)) return false;
        return true;
    }
}
