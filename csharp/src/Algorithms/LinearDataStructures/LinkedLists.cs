namespace ProblemSolving.Algorithms.LinearDataStructures;

public sealed class ListNode(long value, ListNode? next = null)
{
    public long Value { get; } = value;

    public ListNode? Next { get; set; } = next;
}

public static class LinkedLists
{
    public static ListNode? FromValues(IReadOnlyList<long> values)
    {
        ListNode? head = null;
        for (var i = values.Count - 1; i >= 0; i--) head = new ListNode(values[i], head);
        return head;
    }

    public static List<long> ToList(ListNode? head, int limit = 1_000_000)
    {
        var values = new List<long>();
        for (; head is not null; head = head.Next)
        {
            if (values.Count == limit) throw new InvalidOperationException("List too long or cyclic.");
            values.Add(head.Value);
        }
        return values;
    }

    public static ListNode? Reverse(ListNode? head)
    {
        ListNode? previous = null;
        while (head is not null)
        {
            var next = head.Next;
            head.Next = previous;
            previous = head;
            head = next;
        }
        return previous;
    }

    public static ListNode? Middle(ListNode? head)
    {
        var slow = head;
        var fast = head;
        while (fast?.Next is not null)
        {
            slow = slow!.Next;
            fast = fast.Next.Next;
        }
        return slow;
    }

    public static ListNode? MergeSorted(ListNode? a, ListNode? b)
    {
        var dummy = new ListNode(0);
        var tail = dummy;
        while (a is not null && b is not null)
        {
            if (b.Value < a.Value)
            {
                tail.Next = b;
                b = b.Next;
            }
            else
            {
                tail.Next = a;
                a = a.Next;
            }
            tail = tail.Next;
        }
        tail.Next = a ?? b;
        return dummy.Next;
    }

    public static ListNode? RemoveNthFromEnd(ListNode? head, int n)
    {
        if (n <= 0) throw new ArgumentOutOfRangeException(nameof(n), "n must be positive.");
        var dummy = new ListNode(0, head);
        var fast = dummy;
        for (var i = 0; i < n; i++) fast = fast.Next ?? throw new ArgumentOutOfRangeException(nameof(n), "n is larger than the list.");
        var slow = dummy;
        while (fast.Next is not null)
        {
            fast = fast.Next;
            slow = slow.Next!;
        }
        slow.Next = slow.Next!.Next;
        return dummy.Next;
    }

    public static ListNode? CycleStart(ListNode? head)
    {
        var slow = head;
        var fast = head;
        while (fast?.Next is not null)
        {
            slow = slow!.Next;
            fast = fast.Next.Next;
            if (!ReferenceEquals(slow, fast)) continue;
            var fromHead = head;
            while (!ReferenceEquals(fromHead, slow))
            {
                fromHead = fromHead!.Next;
                slow = slow!.Next;
            }
            return fromHead;
        }
        return null;
    }

    public static bool HasCycle(ListNode? head) => CycleStart(head) is not null;

    public static long FindDuplicate(IReadOnlyList<long> nums)
    {
        if (nums.Count < 2) throw new ArgumentException("Need at least two values.", nameof(nums));
        long Next(long i) => nums[(int)i];
        var slow = Next(0);
        var fast = Next(Next(0));
        while (slow != fast)
        {
            slow = Next(slow);
            fast = Next(Next(fast));
        }
        slow = 0;
        while (slow != fast)
        {
            slow = Next(slow);
            fast = Next(fast);
        }
        return slow;
    }
}

public sealed class DoublyLinkedList
{
    public sealed class Node
    {
        internal Node(long value) => Value = value;

        public long Value { get; }

        internal Node Previous { get; set; } = null!;

        internal Node Next { get; set; } = null!;
    }

    private readonly Node _sentinel = new(0);

    public DoublyLinkedList()
    {
        _sentinel.Previous = _sentinel;
        _sentinel.Next = _sentinel;
    }

    public int Count { get; private set; }

    public Node? First => Count == 0 ? null : _sentinel.Next;

    public Node? Last => Count == 0 ? null : _sentinel.Previous;

    public Node AddFirst(long value) => InsertAfter(_sentinel, value);

    public Node AddLast(long value) => InsertAfter(_sentinel.Previous, value);

    public void Remove(Node node)
    {
        Unlink(node);
        Count--;
    }

    public void MoveToFront(Node node)
    {
        Unlink(node);
        LinkAfter(_sentinel, node);
    }

    public List<long> ToList()
    {
        var values = new List<long>();
        for (var node = _sentinel.Next; node != _sentinel; node = node.Next) values.Add(node.Value);
        return values;
    }

    public List<long> ToListBackwards()
    {
        var values = new List<long>();
        for (var node = _sentinel.Previous; node != _sentinel; node = node.Previous) values.Add(node.Value);
        return values;
    }

    private Node InsertAfter(Node position, long value)
    {
        var node = new Node(value);
        LinkAfter(position, node);
        Count++;
        return node;
    }

    private static void LinkAfter(Node position, Node node)
    {
        node.Previous = position;
        node.Next = position.Next;
        position.Next.Previous = node;
        position.Next = node;
    }

    private static void Unlink(Node node)
    {
        node.Previous.Next = node.Next;
        node.Next.Previous = node.Previous;
    }
}
