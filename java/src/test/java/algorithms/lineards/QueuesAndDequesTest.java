package algorithms.lineards;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import algorithms.lineards.QueuesAndDeques.MinQueue;
import algorithms.lineards.QueuesAndDeques.QueueFromStacks;
import algorithms.lineards.QueuesAndDeques.RingDeque;
import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.Collections;
import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class QueuesAndDequesTest {

    @Test
    void ringDequeMatchesArrayDequeUnderRandomOperations() {
        Random random = new Random(81);
        RingDeque<Long> mine = new RingDeque<>();
        ArrayDeque<Long> reference = new ArrayDeque<>();
        for (int step = 0; step < 50000; step++) {
            int op = random.nextInt(6);
            long value = random.nextInt(1000);
            if (op == 0 || reference.isEmpty()) {
                mine.pushBack(value);
                reference.addLast(value);
            } else if (op == 1) {
                mine.pushFront(value);
                reference.addFirst(value);
            } else if (op == 2) {
                assertEquals(reference.pollFirst(), mine.popFront());
            } else if (op == 3) {
                assertEquals(reference.pollLast(), mine.popBack());
            } else {
                assertEquals(reference.peekFirst(), mine.front());
                assertEquals(reference.peekLast(), mine.back());
            }
            assertEquals(reference.size(), mine.size());
        }
        List<Long> contents = new ArrayList<>();
        for (int i = 0; i < mine.size(); i++) contents.add(mine.get(i));
        assertEquals(new ArrayList<>(reference), contents);
        assertThrows(IllegalStateException.class, () -> new RingDeque<Integer>().popFront());
    }

    @Test
    void queueFromTwoStacks() {
        QueueFromStacks<Integer> q = new QueueFromStacks<>();
        ArrayDeque<Integer> reference = new ArrayDeque<>();
        Random random = new Random(82);
        for (int step = 0; step < 100000; step++) {
            if (reference.isEmpty() || random.nextBoolean()) {
                q.enqueue(step);
                reference.addLast(step);
            } else {
                assertEquals(reference.peekFirst(), q.peek());
                assertEquals(reference.pollFirst(), q.dequeue());
            }
        }
        assertTrue(q.transfers() <= 100000);
        assertThrows(IllegalStateException.class, () -> new QueueFromStacks<Integer>().dequeue());
    }

    @Test
    void minQueueTracksTheMinimum() {
        MinQueue q = new MinQueue();
        ArrayDeque<Long> reference = new ArrayDeque<>();
        Random random = new Random(83);
        for (int step = 0; step < 20000; step++) {
            if (reference.isEmpty() || random.nextInt(3) > 0) {
                long v = random.nextInt(1000);
                q.enqueue(v);
                reference.addLast(v);
            } else {
                assertEquals(reference.pollFirst(), q.dequeue());
            }
            if (!reference.isEmpty()) assertEquals(Collections.min(reference), q.min());
        }
        assertThrows(IllegalStateException.class, () -> new MinQueue().min());
    }

    @Test
    void josephusEliminationOrder() {
        assertEquals(List.of(2, 4, 6, 1, 5, 3, 7), QueuesAndDeques.josephusOrder(7, 2));
        assertEquals(List.of(3, 1, 5, 2, 4), QueuesAndDeques.josephusOrder(5, 3));
        assertTrue(QueuesAndDeques.josephusOrder(0, 3).isEmpty());
        for (int n = 1; n <= 20; n++) {
            for (int k = 1; k <= 7; k++) {
                List<Integer> circle = new ArrayList<>();
                for (int i = 1; i <= n; i++) circle.add(i);
                List<Integer> expected = new ArrayList<>();
                int position = 0;
                while (!circle.isEmpty()) {
                    position = (position + k - 1) % circle.size();
                    expected.add(circle.remove(position));
                }
                assertEquals(expected, QueuesAndDeques.josephusOrder(n, k));
            }
        }
    }
}
