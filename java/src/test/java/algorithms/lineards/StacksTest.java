package algorithms.lineards;

import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.ArrayList;
import java.util.Collections;
import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class StacksTest {

    private static long[] randomArray(Random random, int maxLength, int bound) {
        long[] a = new long[random.nextInt(maxLength)];
        for (int i = 0; i < a.length; i++) a[i] = random.nextInt(bound);
        return a;
    }

    @Test
    void balancedBrackets() {
        assertTrue(Stacks.balancedBrackets(""));
        assertTrue(Stacks.balancedBrackets("([]{()})"));
        assertTrue(Stacks.balancedBrackets("a(b)c"));
        assertFalse(Stacks.balancedBrackets("(]"));
        assertFalse(Stacks.balancedBrackets("(()"));
        assertFalse(Stacks.balancedBrackets("())("));
    }

    @Test
    void nextGreaterElement() {
        assertArrayEquals(new long[] {3, 2, 3, -1, -1}, Stacks.nextGreaterIndex(new long[] {2, 1, 2, 4, 3}));
        Random random = new Random(72);
        for (int iteration = 0; iteration < 300; iteration++) {
            long[] a = randomArray(random, 20, 10);
            long[] expected = new long[a.length];
            for (int i = 0; i < a.length; i++) {
                expected[i] = -1;
                for (int j = i + 1; j < a.length; j++) {
                    if (a[j] > a[i]) {
                        expected[i] = j;
                        break;
                    }
                }
            }
            assertArrayEquals(expected, Stacks.nextGreaterIndex(a));
        }
    }

    @Test
    void largestRectangleInAHistogram() {
        assertEquals(10, Stacks.largestRectangle(new long[] {2, 1, 5, 6, 2, 3}));
        assertEquals(0, Stacks.largestRectangle(new long[0]));
        assertEquals(9, Stacks.largestRectangle(new long[] {3, 3, 3}));
        Random random = new Random(73);
        for (int iteration = 0; iteration < 300; iteration++) {
            long[] h = randomArray(random, 15, 8);
            long expected = 0;
            for (int l = 0; l < h.length; l++) {
                long low = h[l];
                for (int r = l; r < h.length; r++) {
                    low = Math.min(low, h[r]);
                    expected = Math.max(expected, low * (r - l + 1));
                }
            }
            assertEquals(expected, Stacks.largestRectangle(h));
        }
    }

    @Test
    void sumOfSubarrayMinimums() {
        assertEquals(17, Stacks.sumOfSubarrayMinimums(new long[] {3, 1, 2, 4}));
        Random random = new Random(74);
        for (int iteration = 0; iteration < 300; iteration++) {
            long[] a = randomArray(random, 15, 5);
            long expected = 0;
            for (int l = 0; l < a.length; l++) {
                long low = a[l];
                for (int r = l; r < a.length; r++) {
                    low = Math.min(low, a[r]);
                    expected += low;
                }
            }
            assertEquals(expected, Stacks.sumOfSubarrayMinimums(a));
        }
    }

    @Test
    void expressionEvaluation() {
        assertEquals(9, Stacks.evaluateRpn(List.of("2", "1", "+", "3", "*")));
        assertEquals(6, Stacks.evaluateRpn(List.of("4", "13", "5", "/", "+")));
        assertEquals(-3, Stacks.evaluateRpn(List.of("-7", "2", "/")));
        assertThrows(IllegalArgumentException.class, () -> Stacks.evaluateRpn(List.of("1", "+")));
        assertThrows(ArithmeticException.class, () -> Stacks.evaluateRpn(List.of("1", "0", "/")));
        assertEquals(List.of("3", "4", "2", "*", "+"), Stacks.toPostfix("3 + 4 * 2"));
        assertEquals(List.of("1", "2", "+", "3", "4", "-", "*"), Stacks.toPostfix("(1 + 2) * (3 - 4)"));
        assertEquals(3, Stacks.evaluateInfix("10 - 4 - 3"));
        assertEquals(8, Stacks.evaluateInfix("2 * (3 + 4) - 18 / 3"));
        assertEquals(42, Stacks.evaluateInfix("((42))"));
        assertThrows(IllegalArgumentException.class, () -> Stacks.toPostfix("(1 + 2"));
        assertThrows(IllegalArgumentException.class, () -> Stacks.toPostfix("1 + * 2"));
        assertThrows(IllegalArgumentException.class, () -> Stacks.toPostfix("1 2"));
    }

    @Test
    void minStackTracksTheMinimum() {
        Stacks.MinStack s = new Stacks.MinStack();
        assertThrows(IllegalStateException.class, s::min);
        Random random = new Random(75);
        List<Long> reference = new ArrayList<>();
        for (int step = 0; step < 5000; step++) {
            if (reference.isEmpty() || random.nextInt(3) > 0) {
                long v = random.nextInt(100);
                s.push(v);
                reference.add(v);
            } else {
                assertEquals(reference.removeLast(), s.pop());
            }
            if (!reference.isEmpty()) assertEquals(Collections.min(reference), s.min());
        }
    }
}
