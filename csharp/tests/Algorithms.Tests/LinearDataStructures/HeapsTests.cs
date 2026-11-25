using ProblemSolving.Algorithms.LinearDataStructures;

namespace ProblemSolving.Algorithms.Tests.LinearDataStructures;

public class HeapsTests
{
    [Fact]
    public void BinaryHeapMatchesPriorityQueue()
    {
        var random = new Random(111);
        var mine = new BinaryHeap<long>();
        var reference = new PriorityQueue<long, long>();
        for (var step = 0; step < 50000; step++)
        {
            if (reference.Count == 0 || random.Next(3) > 0)
            {
                long v = random.Next(1000);
                mine.Push(v);
                reference.Enqueue(v, v);
            }
            else
            {
                Assert.Equal(reference.Peek(), mine.Top);
                Assert.Equal(reference.Dequeue(), mine.Pop());
            }
            Assert.Equal(reference.Count, mine.Count);
        }
        Assert.Throws<InvalidOperationException>(() => new BinaryHeap<int>().Pop());
    }

    [Fact]
    public void HeapifyProducesAValidHeap()
    {
        var random = new Random(112);
        var descending = Comparer<long>.Create((a, b) => b.CompareTo(a));
        for (var iteration = 0; iteration < 100; iteration++)
        {
            var values = Enumerable.Range(0, random.Next(200)).Select(_ => (long)random.Next(50)).ToArray();
            var heap = new BinaryHeap<long>(values, descending);
            for (var i = 1; i < heap.Raw.Count; i++) Assert.True(heap.Raw[(i - 1) / 2] >= heap.Raw[i]);
            foreach (var expected in values.OrderDescending()) Assert.Equal(expected, heap.Pop());
        }
    }

    [Fact]
    public void KLargestElements()
    {
        Assert.Equal([6L, 5], Heaps.KLargest([3, 2, 1, 5, 6, 4], 2));
        Assert.Empty(Heaps.KLargest([1, 2], 0));
        Assert.Equal([2L, 1], Heaps.KLargest([1, 2], 5));
        var random = new Random(113);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var a = Enumerable.Range(0, random.Next(30)).Select(_ => (long)random.Next(20)).ToArray();
            var k = random.Next(35);
            Assert.Equal(a.OrderDescending().Take(k), Heaps.KLargest(a, k));
        }
    }

    [Fact]
    public void MergeKSortedLists()
    {
        Assert.Equal([1L, 1, 2, 3, 4, 4, 5, 6], Heaps.MergeKSorted([[1, 4, 5], [1, 3, 4], [2, 6]]));
        Assert.Empty(Heaps.MergeKSorted([]));
        Assert.Empty(Heaps.MergeKSorted([[], []]));
    }

    [Fact]
    public void RunningMedianWithTwoHeaps()
    {
        var median = new RunningMedian();
        Assert.Throws<InvalidOperationException>(() => median.Median);
        var seen = new List<long>();
        var random = new Random(114);
        for (var step = 0; step < 2000; step++)
        {
            long x = random.Next(-50, 50);
            median.Add(x);
            seen.Add(x);
            var sorted = seen.Order().ToArray();
            var n = sorted.Length;
            Assert.Equal(sorted[(n - 1) / 2], median.LowerMedian);
            var expected = n % 2 == 1 ? sorted[n / 2] : (sorted[n / 2 - 1] + (double)sorted[n / 2]) / 2;
            Assert.Equal(expected, median.Median, 1e-9);
        }
    }

    [Fact]
    public void MinimumTotalMergeCost()
    {
        Assert.Equal(29, Heaps.MinMergeCost([4, 3, 2, 6]));
        Assert.Equal(0, Heaps.MinMergeCost([5]));
        Assert.Equal(0, Heaps.MinMergeCost([]));
        static long Brute(List<long> piles)
        {
            if (piles.Count <= 1) return 0;
            var best = long.MaxValue;
            for (var i = 0; i < piles.Count; i++)
                for (var j = i + 1; j < piles.Count; j++)
                {
                    var next = piles.Where((_, k) => k != i && k != j).Append(piles[i] + piles[j]).ToList();
                    best = Math.Min(best, piles[i] + piles[j] + Brute(next));
                }
            return best;
        }
        var random = new Random(115);
        for (var iteration = 0; iteration < 100; iteration++)
        {
            var sizes = Enumerable.Range(0, random.Next(1, 7)).Select(_ => (long)random.Next(1, 21)).ToList();
            Assert.Equal(Brute(sizes), Heaps.MinMergeCost(sizes));
        }
    }
}
