package algorithms.advancedtechniques;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.Collections;
import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class InteractiveTest {

    @Test
    void guessNumberWithinBudget() {
        Random random = new Random(14501);
        for (int iteration = 0; iteration < 1000; iteration++) {
            long n = 1 + random.nextLong(1_000_000_000_000L);
            long hidden = 1 + random.nextLong(n);
            int[] questions = {0};
            long found = Interactive.guessNumber(n, x -> {
                questions[0]++;
                return hidden < x ? -1 : hidden == x ? 0 : 1;
            });
            assertEquals(hidden, found);
            int budget = 1;
            for (long p = 1; p * 2 <= n; p *= 2) budget++;
            assertTrue(questions[0] <= budget);
        }
    }

    @Test
    void localMinimumWithFewQuestions() {
        Random random = new Random(14502);
        for (int iteration = 0; iteration < 500; iteration++) {
            int n = 1 + random.nextInt(2000);
            List<Integer> values = new ArrayList<>();
            for (int v = 1; v <= n; v++) values.add(v);
            Collections.shuffle(values, random);
            int[] a = new int[n + 2];
            a[0] = n + 1;
            a[n + 1] = n + 1;
            for (int i = 0; i < n; i++) a[i + 1] = values.get(i);
            int[] questions = {0};
            int i = Interactive.findLocalMinimum(n, index -> {
                questions[0]++;
                return a[index];
            });
            assertTrue(i >= 1 && i <= n);
            assertTrue(a[i] < a[i - 1] && a[i] < a[i + 1]);
            assertTrue(questions[0] <= 24);
        }
    }

    @Test
    void minAndMaxWithFewComparisons() {
        Random random = new Random(14503);
        for (int iteration = 0; iteration < 500; iteration++) {
            int n = 1 + random.nextInt(100);
            int[] a = new int[n];
            for (int i = 0; i < n; i++) a[i] = random.nextInt(1000);
            int[] comparisons = {0};
            int[] result = Interactive.minAndMax(n, (i, j) -> {
                comparisons[0]++;
                return a[i] < a[j];
            });
            assertEquals(Arrays.stream(a).min().orElseThrow(), a[result[0]]);
            assertEquals(Arrays.stream(a).max().orElseThrow(), a[result[1]]);
            assertTrue(comparisons[0] <= (3 * n + 1) / 2 - 2 + (n == 1 ? 2 : 0));
        }
    }
}
