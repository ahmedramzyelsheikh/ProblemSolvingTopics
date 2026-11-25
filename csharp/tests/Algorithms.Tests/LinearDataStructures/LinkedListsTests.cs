using ProblemSolving.Algorithms.LinearDataStructures;

namespace ProblemSolving.Algorithms.Tests.LinearDataStructures;

public class LinkedListsTests
{
    [Fact]
    public void ReverseMiddleAndMerge()
    {
        Assert.Equal([4L, 3, 2, 1], LinkedLists.ToList(LinkedLists.Reverse(LinkedLists.FromValues([1, 2, 3, 4]))));
        Assert.Null(LinkedLists.Reverse(null));
        Assert.Equal(3, LinkedLists.Middle(LinkedLists.FromValues([1, 2, 3, 4, 5]))!.Value);
        Assert.Equal(3, LinkedLists.Middle(LinkedLists.FromValues([1, 2, 3, 4]))!.Value);
        var random = new Random(91);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var a = Enumerable.Range(0, random.Next(10)).Select(_ => (long)random.Next(20)).Order().ToArray();
            var b = Enumerable.Range(0, random.Next(10)).Select(_ => (long)random.Next(20)).Order().ToArray();
            Assert.Equal(a.Concat(b).Order(), LinkedLists.ToList(LinkedLists.MergeSorted(LinkedLists.FromValues(a), LinkedLists.FromValues(b))));
            Assert.Equal(a.Reverse(), LinkedLists.ToList(LinkedLists.Reverse(LinkedLists.FromValues(a))));
        }
    }

    [Fact]
    public void RemoveNthFromEnd()
    {
        Assert.Equal([1L, 2, 3, 5], LinkedLists.ToList(LinkedLists.RemoveNthFromEnd(LinkedLists.FromValues([1, 2, 3, 4, 5]), 2)));
        Assert.Empty(LinkedLists.ToList(LinkedLists.RemoveNthFromEnd(LinkedLists.FromValues([1]), 1)));
        Assert.Equal([2L], LinkedLists.ToList(LinkedLists.RemoveNthFromEnd(LinkedLists.FromValues([1, 2]), 2)));
        Assert.Throws<ArgumentOutOfRangeException>(() => LinkedLists.RemoveNthFromEnd(LinkedLists.FromValues([1, 2]), 3));
        Assert.Throws<ArgumentOutOfRangeException>(() => LinkedLists.RemoveNthFromEnd(LinkedLists.FromValues([1, 2]), 0));
    }

    [Fact]
    public void FloydFindsTheStartOfTheCycle()
    {
        for (var length = 1; length <= 12; length++)
        {
            for (var entry = 0; entry <= length; entry++)
            {
                var head = LinkedLists.FromValues(Enumerable.Range(0, length).Select(i => (long)i).ToArray());
                var nodes = new List<ListNode>();
                for (var node = head; node is not null; node = node.Next) nodes.Add(node);
                if (entry < length) nodes[^1].Next = nodes[entry];
                var start = LinkedLists.CycleStart(head);
                if (entry < length)
                {
                    Assert.Same(nodes[entry], start);
                    Assert.True(LinkedLists.HasCycle(head));
                }
                else
                {
                    Assert.Null(start);
                    Assert.False(LinkedLists.HasCycle(head));
                }
            }
        }
    }

    [Fact]
    public void FindTheDuplicateNumber()
    {
        Assert.Equal(2, LinkedLists.FindDuplicate([1, 3, 4, 2, 2]));
        Assert.Equal(3, LinkedLists.FindDuplicate([3, 1, 3, 4, 2]));
        Assert.Equal(2, LinkedLists.FindDuplicate([2, 2, 2, 2]));
        var random = new Random(92);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var n = random.Next(1, 31);
            var nums = Enumerable.Range(1, n).Select(i => (long)i).Append(0).ToArray();
            long duplicate = random.Next(1, n + 1);
            nums[n] = duplicate;
            for (var c = random.Next(n); c > 0; c--) nums[random.Next(n)] = duplicate;
            random.Shuffle(nums);
            Assert.Equal(duplicate, LinkedLists.FindDuplicate(nums));
        }
    }

    [Fact]
    public void DoublyLinkedListWithASentinel()
    {
        var list = new DoublyLinkedList();
        var b = list.AddLast(2);
        list.AddLast(3);
        var a = list.AddFirst(1);
        Assert.Equal([1L, 2, 3], list.ToList());
        Assert.Equal([3L, 2, 1], list.ToListBackwards());
        list.Remove(b);
        Assert.Equal([1L, 3], list.ToList());
        list.MoveToFront(list.Last!);
        Assert.Equal([3L, 1], list.ToList());
        list.Remove(a);
        Assert.Equal(1, list.Count);
        list.Remove(list.First!);
        Assert.Null(list.First);
        Assert.Empty(list.ToList());
    }
}
