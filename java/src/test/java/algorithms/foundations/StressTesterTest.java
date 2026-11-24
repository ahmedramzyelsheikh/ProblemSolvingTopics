package algorithms.foundations;

import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertNotEquals;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.Arrays;
import java.util.Optional;
import java.util.Random;
import org.junit.jupiter.api.Test;

class StressTesterTest {

    private static long[] randomArray(Random random, int iteration) {
        int maxLength = 1 + Math.min(iteration / 20, 9);
        long[] a = new long[1 + random.nextInt(maxLength)];
        for (int i = 0; i < a.length; i++) a[i] = random.nextInt(21) - 10;
        return a;
    }

    private static long kadaneWithZeroStart(long[] a) {
        long current = 0;
        long best = 0;
        for (long x : a) {
            current = Math.max(0, current + x);
            best = Math.max(best, current);
        }
        return best;
    }

    @Test
    void correctSolutionSurvivesRandomTests() {
        Optional<long[]> counterexample = StressTester.findCounterexample(
                StressTesterTest::randomArray, MaxSubarray::kadane, MaxSubarray::cubic, 2000, 7);
        assertFalse(counterexample.isPresent());
    }

    @Test
    void classicKadaneBugIsCaughtOnAllNegativeArray() {
        Optional<long[]> counterexample = StressTester.findCounterexample(
                StressTesterTest::randomArray, StressTesterTest::kadaneWithZeroStart, MaxSubarray::cubic, 2000, 7);
        assertTrue(counterexample.isPresent());
        long[] a = counterexample.get();
        assertTrue(Arrays.stream(a).allMatch(x -> x < 0));
        assertNotEquals(MaxSubarray.cubic(a), kadaneWithZeroStart(a));
    }
}
