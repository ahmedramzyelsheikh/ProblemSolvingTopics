package algorithms.lineards;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertNull;
import static org.junit.jupiter.api.Assertions.assertSame;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import algorithms.lineards.LinkedLists.DoublyLinkedList;
import algorithms.lineards.LinkedLists.ListNode;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Collections;
import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class LinkedListsTest {

    private static List<Long> listOf(long[] values) {
        List<Long> result = new ArrayList<>();
        for (long v : values) result.add(v);
        return result;
    }

    @Test
    void reverseMiddleAndMerge() {
        assertEquals(List.of(4L, 3L, 2L, 1L), LinkedLists.toList(LinkedLists.reverse(LinkedLists.fromValues(1, 2, 3, 4))));
        assertNull(LinkedLists.reverse(null));
        assertEquals(3, LinkedLists.middle(LinkedLists.fromValues(1, 2, 3, 4, 5)).value);
        assertEquals(3, LinkedLists.middle(LinkedLists.fromValues(1, 2, 3, 4)).value);
        Random random = new Random(91);
        for (int iteration = 0; iteration < 300; iteration++) {
            long[] a = random.longs(random.nextInt(10), 0, 20).sorted().toArray();
            long[] b = random.longs(random.nextInt(10), 0, 20).sorted().toArray();
            List<Long> expected = listOf(a);
            expected.addAll(listOf(b));
            Collections.sort(expected);
            assertEquals(expected, LinkedLists.toList(LinkedLists.mergeSorted(LinkedLists.fromValues(a), LinkedLists.fromValues(b))));
            List<Long> reversed = listOf(a);
            Collections.reverse(reversed);
            assertEquals(reversed, LinkedLists.toList(LinkedLists.reverse(LinkedLists.fromValues(a))));
        }
    }

    @Test
    void removeNthFromEnd() {
        assertEquals(List.of(1L, 2L, 3L, 5L), LinkedLists.toList(LinkedLists.removeNthFromEnd(LinkedLists.fromValues(1, 2, 3, 4, 5), 2)));
        assertTrue(LinkedLists.toList(LinkedLists.removeNthFromEnd(LinkedLists.fromValues(1), 1)).isEmpty());
        assertEquals(List.of(2L), LinkedLists.toList(LinkedLists.removeNthFromEnd(LinkedLists.fromValues(1, 2), 2)));
        assertThrows(IndexOutOfBoundsException.class, () -> LinkedLists.removeNthFromEnd(LinkedLists.fromValues(1, 2), 3));
        assertThrows(IndexOutOfBoundsException.class, () -> LinkedLists.removeNthFromEnd(LinkedLists.fromValues(1, 2), 0));
    }

    @Test
    void floydFindsTheStartOfTheCycle() {
        for (int length = 1; length <= 12; length++) {
            for (int entry = 0; entry <= length; entry++) {
                long[] values = new long[length];
                for (int i = 0; i < length; i++) values[i] = i;
                ListNode head = LinkedLists.fromValues(values);
                List<ListNode> nodes = new ArrayList<>();
                for (ListNode node = head; node != null; node = node.next) nodes.add(node);
                if (entry < length) nodes.getLast().next = nodes.get(entry);
                ListNode start = LinkedLists.cycleStart(head);
                if (entry < length) {
                    assertSame(nodes.get(entry), start);
                    assertTrue(LinkedLists.hasCycle(head));
                } else {
                    assertNull(start);
                    assertFalse(LinkedLists.hasCycle(head));
                }
            }
        }
    }

    @Test
    void findTheDuplicateNumber() {
        assertEquals(2, LinkedLists.findDuplicate(new long[] {1, 3, 4, 2, 2}));
        assertEquals(3, LinkedLists.findDuplicate(new long[] {3, 1, 3, 4, 2}));
        assertEquals(2, LinkedLists.findDuplicate(new long[] {2, 2, 2, 2}));
        Random random = new Random(92);
        for (int iteration = 0; iteration < 300; iteration++) {
            int n = 1 + random.nextInt(30);
            long[] nums = new long[n + 1];
            for (int i = 0; i < n; i++) nums[i] = i + 1;
            long duplicate = 1 + random.nextInt(n);
            nums[n] = duplicate;
            for (int c = random.nextInt(n); c > 0; c--) nums[random.nextInt(n)] = duplicate;
            List<Long> shuffled = listOf(nums);
            Collections.shuffle(shuffled, random);
            long[] input = shuffled.stream().mapToLong(Long::longValue).toArray();
            assertEquals(duplicate, LinkedLists.findDuplicate(input), Arrays.toString(input));
        }
    }

    @Test
    void doublyLinkedListWithASentinel() {
        DoublyLinkedList list = new DoublyLinkedList();
        DoublyLinkedList.Node b = list.addLast(2);
        list.addLast(3);
        DoublyLinkedList.Node a = list.addFirst(1);
        assertEquals(List.of(1L, 2L, 3L), list.toList());
        assertEquals(List.of(3L, 2L, 1L), list.toListBackwards());
        list.remove(b);
        assertEquals(List.of(1L, 3L), list.toList());
        list.moveToFront(list.last());
        assertEquals(List.of(3L, 1L), list.toList());
        list.remove(a);
        assertEquals(1, list.size());
        list.remove(list.first());
        assertNull(list.first());
        assertTrue(list.toList().isEmpty());
    }
}
