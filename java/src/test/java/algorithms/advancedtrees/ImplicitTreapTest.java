package algorithms.advancedtrees;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertThrows;

import java.util.ArrayList;
import java.util.Collections;
import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class ImplicitTreapTest {

    @Test
    void sequenceEditsMatchAList() {
        ImplicitTreap small = new ImplicitTreap();
        for (int i = 0; i < 5; i++) small.insert(i, i + 1);
        small.reverse(1, 4);
        assertEquals(List.of(1L, 4L, 3L, 2L, 5L), small.toList());
        small.add(0, 2, 10);
        assertEquals(35, small.sum(0, 5));
        small.erase(2);
        assertEquals(List.of(11L, 14L, 2L, 5L), small.toList());
        assertThrows(IndexOutOfBoundsException.class, () -> small.sum(3, 3));
        Random random = new Random(814);
        for (int iteration = 0; iteration < 60; iteration++) {
            ImplicitTreap treap = new ImplicitTreap(random.nextLong());
            List<Long> plain = new ArrayList<>();
            for (int step = 0; step < 300; step++) {
                int op = random.nextInt(6);
                int n = plain.size();
                if (op == 0 || n == 0) {
                    int pos = random.nextInt(n + 1);
                    long value = random.nextInt(100) - 50;
                    treap.insert(pos, value);
                    plain.add(pos, value);
                    continue;
                }
                int l = random.nextInt(n);
                int r = l + 1 + random.nextInt(n - l);
                switch (op) {
                    case 1 -> {
                        treap.erase(l);
                        plain.remove(l);
                    }
                    case 2 -> {
                        treap.reverse(l, r);
                        Collections.reverse(plain.subList(l, r));
                    }
                    case 3 -> {
                        long d = random.nextInt(21) - 10;
                        treap.add(l, r, d);
                        for (int i = l; i < r; i++) plain.set(i, plain.get(i) + d);
                    }
                    case 4 -> {
                        long s = 0;
                        for (int i = l; i < r; i++) s += plain.get(i);
                        assertEquals(s, treap.sum(l, r));
                    }
                    default -> assertEquals(plain.get(l), treap.get(l));
                }
                assertEquals(plain.size(), treap.size());
            }
            assertEquals(plain, treap.toList());
        }
    }
}
