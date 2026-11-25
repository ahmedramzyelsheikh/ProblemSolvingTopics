package algorithms.lineards;

import java.util.ArrayList;
import java.util.List;

public final class LinkedLists {

    public static final class ListNode {
        public final long value;
        public ListNode next;

        public ListNode(long value, ListNode next) {
            this.value = value;
            this.next = next;
        }
    }

    private LinkedLists() {
    }

    public static ListNode fromValues(long... values) {
        ListNode head = null;
        for (int i = values.length - 1; i >= 0; i--) head = new ListNode(values[i], head);
        return head;
    }

    public static List<Long> toList(ListNode head) {
        List<Long> values = new ArrayList<>();
        for (; head != null; head = head.next) {
            if (values.size() == 1_000_000) throw new IllegalStateException("list too long or cyclic");
            values.add(head.value);
        }
        return values;
    }

    public static ListNode reverse(ListNode head) {
        ListNode previous = null;
        while (head != null) {
            ListNode next = head.next;
            head.next = previous;
            previous = head;
            head = next;
        }
        return previous;
    }

    public static ListNode middle(ListNode head) {
        ListNode slow = head;
        ListNode fast = head;
        while (fast != null && fast.next != null) {
            slow = slow.next;
            fast = fast.next.next;
        }
        return slow;
    }

    public static ListNode mergeSorted(ListNode a, ListNode b) {
        ListNode dummy = new ListNode(0, null);
        ListNode tail = dummy;
        while (a != null && b != null) {
            if (b.value < a.value) {
                tail.next = b;
                b = b.next;
            } else {
                tail.next = a;
                a = a.next;
            }
            tail = tail.next;
        }
        tail.next = a != null ? a : b;
        return dummy.next;
    }

    public static ListNode removeNthFromEnd(ListNode head, int n) {
        if (n <= 0) throw new IndexOutOfBoundsException("n must be positive");
        ListNode dummy = new ListNode(0, head);
        ListNode fast = dummy;
        for (int i = 0; i < n; i++) {
            if (fast.next == null) throw new IndexOutOfBoundsException("n is larger than the list");
            fast = fast.next;
        }
        ListNode slow = dummy;
        while (fast.next != null) {
            fast = fast.next;
            slow = slow.next;
        }
        slow.next = slow.next.next;
        return dummy.next;
    }

    public static ListNode cycleStart(ListNode head) {
        ListNode slow = head;
        ListNode fast = head;
        while (fast != null && fast.next != null) {
            slow = slow.next;
            fast = fast.next.next;
            if (slow == fast) {
                ListNode fromHead = head;
                while (fromHead != slow) {
                    fromHead = fromHead.next;
                    slow = slow.next;
                }
                return fromHead;
            }
        }
        return null;
    }

    public static boolean hasCycle(ListNode head) {
        return cycleStart(head) != null;
    }

    public static long findDuplicate(long[] nums) {
        if (nums.length < 2) throw new IllegalArgumentException("need at least two values");
        long slow = nums[0];
        long fast = nums[(int) nums[0]];
        while (slow != fast) {
            slow = nums[(int) slow];
            fast = nums[(int) nums[(int) fast]];
        }
        slow = 0;
        while (slow != fast) {
            slow = nums[(int) slow];
            fast = nums[(int) fast];
        }
        return slow;
    }

    public static final class DoublyLinkedList {
        public static final class Node {
            public final long value;
            private Node previous;
            private Node next;

            private Node(long value) {
                this.value = value;
            }
        }

        private final Node sentinel = new Node(0);
        private int size;

        public DoublyLinkedList() {
            sentinel.previous = sentinel;
            sentinel.next = sentinel;
        }

        public int size() {
            return size;
        }

        public Node first() {
            return size == 0 ? null : sentinel.next;
        }

        public Node last() {
            return size == 0 ? null : sentinel.previous;
        }

        public Node addFirst(long value) {
            return insertAfter(sentinel, value);
        }

        public Node addLast(long value) {
            return insertAfter(sentinel.previous, value);
        }

        public void remove(Node node) {
            unlink(node);
            size--;
        }

        public void moveToFront(Node node) {
            unlink(node);
            linkAfter(sentinel, node);
        }

        public List<Long> toList() {
            List<Long> values = new ArrayList<>();
            for (Node node = sentinel.next; node != sentinel; node = node.next) values.add(node.value);
            return values;
        }

        public List<Long> toListBackwards() {
            List<Long> values = new ArrayList<>();
            for (Node node = sentinel.previous; node != sentinel; node = node.previous) values.add(node.value);
            return values;
        }

        private Node insertAfter(Node position, long value) {
            Node node = new Node(value);
            linkAfter(position, node);
            size++;
            return node;
        }

        private static void linkAfter(Node position, Node node) {
            node.previous = position;
            node.next = position.next;
            position.next.previous = node;
            position.next = node;
        }

        private static void unlink(Node node) {
            node.previous.next = node.next;
            node.next.previous = node.previous;
        }
    }
}
