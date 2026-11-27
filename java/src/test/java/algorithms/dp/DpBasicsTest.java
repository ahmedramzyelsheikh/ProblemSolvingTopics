package algorithms.dp;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertThrows;

import java.util.ArrayList;
import java.util.HashSet;
import java.util.List;
import java.util.Random;
import java.util.Set;
import java.util.TreeSet;
import org.junit.jupiter.api.Test;

class DpBasicsTest {

    private long ordered;
    private int fewest;
    private final Set<List<Integer>> multisets = new HashSet<>();

    private void search(int[] coins, int left, List<Integer> used) {
        if (left == 0) {
            ordered++;
            List<Integer> sorted = new ArrayList<>(used);
            sorted.sort(null);
            multisets.add(sorted);
            fewest = Math.min(fewest, used.size());
            return;
        }
        for (int c : coins) {
            if (c > left) continue;
            used.add(c);
            search(coins, left - c, used);
            used.remove(used.size() - 1);
        }
    }

    @Test
    void coinSumsMatchExhaustiveSearch() {
        assertEquals(4, DpBasics.countDiceSums(3, 1_000_000_007));
        assertEquals(3, DpBasics.minCoins(new int[] {1, 5, 7}, 11));
        assertEquals(-1, DpBasics.minCoins(new int[] {4, 6}, 7));
        assertEquals(8, DpBasics.countOrderedCoinSums(new int[] {2, 3, 5}, 9, 1_000_000_007));
        assertEquals(3, DpBasics.countCoinCombinations(new int[] {2, 3, 5}, 9, 1_000_000_007));
        assertEquals(5, DpBasics.minDigitRemovals(27));
        assertThrows(IllegalArgumentException.class, () -> DpBasics.minCoins(new int[] {0, 2}, 5));
        Random random = new Random(901);
        for (int iteration = 0; iteration < 200; iteration++) {
            TreeSet<Integer> set = new TreeSet<>();
            int k = 1 + random.nextInt(4);
            for (int i = 0; i < k; i++) set.add(1 + random.nextInt(7));
            int[] coins = set.stream().mapToInt(Integer::intValue).toArray();
            int target = random.nextInt(25);
            ordered = 0;
            fewest = Integer.MAX_VALUE;
            multisets.clear();
            search(coins, target, new ArrayList<>());
            assertEquals(ordered, DpBasics.countOrderedCoinSums(coins, target, Long.MAX_VALUE));
            assertEquals(multisets.size(), DpBasics.countCoinCombinations(coins, target, Long.MAX_VALUE));
            assertEquals(fewest == Integer.MAX_VALUE ? -1 : fewest, DpBasics.minCoins(coins, target));
        }
        int[] steps = new int[201];
        for (int x = 1; x <= 200; x++) {
            int best = Integer.MAX_VALUE;
            for (char ch : Integer.toString(x).toCharArray()) {
                if (ch != '0') best = Math.min(best, steps[x - (ch - '0')] + 1);
            }
            steps[x] = best;
        }
        for (int n = 0; n <= 200; n++) assertEquals(steps[n], DpBasics.minDigitRemovals(n));
    }
}
