package algorithms.rangequeries;

import static org.junit.jupiter.api.Assertions.assertEquals;

import java.util.Arrays;
import java.util.Random;
import org.junit.jupiter.api.Test;

class MergeSortTreeTest {

    @Test
    void countsAndKthMatchSorting() {
        Random random = new Random(728);
        for (int iteration = 0; iteration < 100; iteration++) {
            int n = 1 + random.nextInt(50);
            long[] a = new long[n];
            for (int i = 0; i < n; i++) a[i] = random.nextInt(40) - 15;
            MergeSortTree tree = new MergeSortTree(a);
            for (int q = 0; q < 50; q++) {
                int l = random.nextInt(n);
                int r = l + 1 + random.nextInt(n - l);
                long[] part = Arrays.copyOfRange(a, l, r);
                Arrays.sort(part);
                long low = random.nextInt(44) - 17;
                long high = low + random.nextInt(20);
                long inside = Arrays.stream(part).filter(v -> v >= low && v < high).count();
                assertEquals(inside, tree.countIn(l, r, low, high));
                int k = random.nextInt(r - l);
                assertEquals(part[k], tree.kth(l, r, k));
            }
        }
    }
}
