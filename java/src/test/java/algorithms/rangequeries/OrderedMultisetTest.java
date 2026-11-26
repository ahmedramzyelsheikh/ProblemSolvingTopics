package algorithms.rangequeries;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.ArrayList;
import java.util.Collections;
import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class OrderedMultisetTest {

    @Test
    void ranksAndOrderStatistics() {
        OrderedMultiset set = new OrderedMultiset(10);
        for (int x : new int[] {5, 1, 5, 9}) set.insert(x);
        assertEquals(4, set.size());
        assertEquals(2, set.count(5));
        assertEquals(1, set.countLess(5));
        assertEquals(3, set.countIn(2, 10));
        assertEquals(1, set.kth(0));
        assertEquals(5, set.kth(2));
        assertEquals(9, set.kth(3));
        assertTrue(set.remove(5));
        assertFalse(set.remove(4));
        assertThrows(IndexOutOfBoundsException.class, () -> set.kth(3));
        Random random = new Random(709);
        OrderedMultiset randomSet = new OrderedMultiset(200);
        List<Integer> reference = new ArrayList<>();
        for (int step = 0; step < 20000; step++) {
            int x = random.nextInt(200);
            switch (random.nextInt(4)) {
                case 0, 1 -> {
                    randomSet.insert(x);
                    int position = Collections.binarySearch(reference, x);
                    reference.add(position < 0 ? -position - 1 : position, x);
                }
                case 2 -> assertEquals(reference.remove(Integer.valueOf(x)), randomSet.remove(x));
                default -> {
                    long less = reference.stream().filter(y -> y < x).count();
                    long equal = reference.stream().filter(y -> y == x).count();
                    assertEquals(less, randomSet.countLess(x));
                    assertEquals(equal, randomSet.count(x));
                    if (!reference.isEmpty()) {
                        int k = random.nextInt(reference.size());
                        assertEquals(reference.get(k), randomSet.kth(k));
                    }
                }
            }
            assertEquals(reference.size(), randomSet.size());
        }
    }
}
