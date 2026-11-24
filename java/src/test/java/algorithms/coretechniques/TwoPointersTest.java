package algorithms.coretechniques;

import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.Arrays;
import java.util.HashSet;
import java.util.List;
import java.util.Optional;
import java.util.Random;
import java.util.Set;
import org.junit.jupiter.api.Test;

class TwoPointersTest {

    private static long[] randomArray(Random random, int maxN, int low, int high) {
        long[] a = new long[random.nextInt(maxN + 1)];
        for (int i = 0; i < a.length; i++) a[i] = low + random.nextInt(high - low + 1);
        return a;
    }

    @Test
    void pairWithSumOnASortedArray() {
        long[] a = {1, 2, 4, 7, 11, 15};
        Optional<TwoPointers.Pair> found = TwoPointers.pairWithSum(a, 15);
        assertTrue(found.isPresent());
        assertEquals(15, a[found.get().i()] + a[found.get().j()]);
        assertFalse(TwoPointers.pairWithSum(a, 100).isPresent());
        assertFalse(TwoPointers.pairWithSum(new long[] {5}, 10).isPresent());
        Random random = new Random(1);
        for (int iteration = 0; iteration < 500; iteration++) {
            long[] s = randomArray(random, 12, -10, 10);
            Arrays.sort(s);
            long target = random.nextInt(41) - 20;
            boolean exists = false;
            for (int i = 0; i < s.length; i++)
                for (int j = i + 1; j < s.length; j++)
                    if (s[i] + s[j] == target) exists = true;
            Optional<TwoPointers.Pair> result = TwoPointers.pairWithSum(s, target);
            assertEquals(exists, result.isPresent());
            result.ifPresent(p -> assertEquals(target, s[p.i()] + s[p.j()]));
        }
    }

    @Test
    void countPairsWithSumAtMost() {
        Random random = new Random(2);
        for (int iteration = 0; iteration < 500; iteration++) {
            long[] s = randomArray(random, 15, -10, 10);
            Arrays.sort(s);
            long limit = random.nextInt(41) - 20;
            long expected = 0;
            for (int i = 0; i < s.length; i++)
                for (int j = i + 1; j < s.length; j++)
                    if (s[i] + s[j] <= limit) expected++;
            assertEquals(expected, TwoPointers.countPairsWithSumAtMost(s, limit));
        }
    }

    @Test
    void countSubarraysWithSumOfPositiveNumbers() {
        assertEquals(3, TwoPointers.countSubarraysWithSumPositive(new long[] {2, 4, 1, 2, 7}, 7));
        assertEquals(0, TwoPointers.countSubarraysWithSumPositive(new long[] {1, 2, 3}, 0));
        Random random = new Random(3);
        for (int iteration = 0; iteration < 500; iteration++) {
            long[] a = randomArray(random, 15, 1, 5);
            long target = random.nextInt(15);
            long expected = 0;
            for (int l = 0; l < a.length; l++) {
                long sum = 0;
                for (int r = l; r < a.length; r++) {
                    sum += a[r];
                    if (sum == target) expected++;
                }
            }
            assertEquals(expected, TwoPointers.countSubarraysWithSumPositive(a, target));
        }
    }

    @Test
    void threeSumReturnsEachUniqueTripletOnce() {
        assertEquals(List.of(new TwoPointers.Triplet(-1, -1, 2), new TwoPointers.Triplet(-1, 0, 1)),
                TwoPointers.threeSum(new long[] {-1, 0, 1, 2, -1, -4}, 0));
        assertEquals(1, TwoPointers.threeSum(new long[] {0, 0, 0, 0}, 0).size());
        Random random = new Random(4);
        for (int iteration = 0; iteration < 300; iteration++) {
            long[] a = randomArray(random, 10, -5, 5);
            long target = random.nextInt(7) - 3;
            Set<TwoPointers.Triplet> brute = new HashSet<>();
            for (int i = 0; i < a.length; i++)
                for (int j = i + 1; j < a.length; j++)
                    for (int k = j + 1; k < a.length; k++)
                        if (a[i] + a[j] + a[k] == target) {
                            long[] t = {a[i], a[j], a[k]};
                            Arrays.sort(t);
                            brute.add(new TwoPointers.Triplet(t[0], t[1], t[2]));
                        }
            List<TwoPointers.Triplet> actual = TwoPointers.threeSum(a, target);
            assertEquals(brute.size(), actual.size());
            assertEquals(brute, new HashSet<>(actual));
        }
    }

    @Test
    void dedupeSortedInPlace() {
        long[] a = {1, 1, 2, 3, 3, 3, 7};
        assertEquals(4, TwoPointers.dedupeSorted(a));
        assertArrayEquals(new long[] {1, 2, 3, 7}, Arrays.copyOf(a, 4));
        assertEquals(0, TwoPointers.dedupeSorted(new long[0]));
    }
}
