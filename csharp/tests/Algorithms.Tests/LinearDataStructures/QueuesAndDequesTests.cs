using ProblemSolving.Algorithms.LinearDataStructures;

namespace ProblemSolving.Algorithms.Tests.LinearDataStructures;

public class QueuesAndDequesTests
{
    [Fact]
    public void RingDequeMatchesLinkedListUnderRandomOperations()
    {
        var random = new Random(81);
        var mine = new RingDeque<long>();
        var reference = new LinkedList<long>();
        for (var step = 0; step < 50000; step++)
        {
            var op = random.Next(6);
            long value = random.Next(1000);
            if (op == 0 || reference.Count == 0)
            {
                mine.PushBack(value);
                reference.AddLast(value);
            }
            else if (op == 1)
            {
                mine.PushFront(value);
                reference.AddFirst(value);
            }
            else if (op == 2)
            {
                Assert.Equal(reference.First!.Value, mine.PopFront());
                reference.RemoveFirst();
            }
            else if (op == 3)
            {
                Assert.Equal(reference.Last!.Value, mine.PopBack());
                reference.RemoveLast();
            }
            else
            {
                Assert.Equal(reference.First!.Value, mine.Front);
                Assert.Equal(reference.Last!.Value, mine.Back);
            }
            Assert.Equal(reference.Count, mine.Count);
        }
        Assert.Equal(reference, Enumerable.Range(0, mine.Count).Select(i => mine[i]));
        Assert.Throws<InvalidOperationException>(() => new RingDeque<int>().PopFront());
    }

    [Fact]
    public void QueueFromTwoStacks()
    {
        var q = new QueueFromStacks<int>();
        var reference = new Queue<int>();
        var random = new Random(82);
        for (var step = 0; step < 100000; step++)
        {
            if (reference.Count == 0 || random.Next(2) == 0)
            {
                q.Enqueue(step);
                reference.Enqueue(step);
            }
            else
            {
                Assert.Equal(reference.Peek(), q.Peek());
                Assert.Equal(reference.Dequeue(), q.Dequeue());
            }
        }
        Assert.True(q.Transfers <= 100000);
        Assert.Throws<InvalidOperationException>(() => new QueueFromStacks<int>().Dequeue());
    }

    [Fact]
    public void MinQueueTracksTheMinimum()
    {
        var q = new MinQueue();
        var reference = new Queue<long>();
        var random = new Random(83);
        for (var step = 0; step < 20000; step++)
        {
            if (reference.Count == 0 || random.Next(3) > 0)
            {
                long v = random.Next(1000);
                q.Enqueue(v);
                reference.Enqueue(v);
            }
            else
            {
                Assert.Equal(reference.Dequeue(), q.Dequeue());
            }
            if (reference.Count > 0) Assert.Equal(reference.Min(), q.Min);
        }
        Assert.Throws<InvalidOperationException>(() => new MinQueue().Min);
    }

    [Fact]
    public void JosephusEliminationOrder()
    {
        Assert.Equal([2, 4, 6, 1, 5, 3, 7], Josephus.Order(7, 2));
        Assert.Equal([3, 1, 5, 2, 4], Josephus.Order(5, 3));
        Assert.Empty(Josephus.Order(0, 3));
        for (var n = 1; n <= 20; n++)
            for (var k = 1; k <= 7; k++)
            {
                var circle = Enumerable.Range(1, n).ToList();
                var expected = new List<int>();
                var position = 0;
                while (circle.Count > 0)
                {
                    position = (position + k - 1) % circle.Count;
                    expected.Add(circle[position]);
                    circle.RemoveAt(position);
                }
                Assert.Equal(expected, Josephus.Order(n, k));
            }
    }
}
