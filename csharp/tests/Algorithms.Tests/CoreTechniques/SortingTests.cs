using ProblemSolving.Algorithms.CoreTechniques;

namespace ProblemSolving.Algorithms.Tests.CoreTechniques;

public class SortingTests
{
    private static readonly (string Name, Action<long[]> Sort)[] AllSorts =
    [
        ("bubble", Sorting.BubbleSort),
        ("selection", Sorting.SelectionSort),
        ("insertion", Sorting.InsertionSort),
        ("merge", a => Sorting.MergeSort(a)),
        ("quick", a => Sorting.QuickSort(a)),
        ("heap", Sorting.HeapSort),
        ("counting", Sorting.CountingSort),
        ("radix", Sorting.RadixSort),
    ];

    private static long BruteInversions(long[] a)
    {
        long count = 0;
        for (var i = 0; i < a.Length; i++)
            for (var j = i + 1; j < a.Length; j++)
                if (a[i] > a[j]) count++;
        return count;
    }

    [Fact]
    public void EverySortHandlesTheEdgeCases()
    {
        long[][] cases = [[], [42], [2, 1], [1, 2, 3, 4, 5], [5, 4, 3, 2, 1], [7, 7, 7, 7], [3, -1, 0, -1, 3, 2]];
        foreach (var (name, sort) in AllSorts)
        {
            foreach (var input in cases)
            {
                var actual = (long[])input.Clone();
                sort(actual);
                Assert.True(input.Order().SequenceEqual(actual), name);
            }
        }
    }

    [Fact]
    public void EverySortMatchesArraySortOnRandomArrays()
    {
        var random = new Random(11);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var span = iteration % 2 == 0 ? 10 : 1_000_000;
            var input = new long[random.Next(60)];
            for (var i = 0; i < input.Length; i++) input[i] = random.Next(-span, span + 1);
            var expected = (long[])input.Clone();
            Array.Sort(expected);
            foreach (var (name, sort) in AllSorts)
            {
                var actual = (long[])input.Clone();
                sort(actual);
                Assert.True(expected.SequenceEqual(actual), name);
            }
        }
    }

    [Fact]
    public void RadixSortHandlesTheFull64BitRange()
    {
        long[] a = [long.MaxValue, -1, 0, long.MinValue, 1, long.MinValue + 1, long.MaxValue - 1];
        Sorting.RadixSort(a);
        Assert.Equal([long.MinValue, long.MinValue + 1, -1, 0, 1, long.MaxValue - 1, long.MaxValue], a);
    }

    [Fact]
    public void CountingSortRejectsAHugeValueRange()
    {
        Assert.Throws<ArgumentException>(() => Sorting.CountingSort([0, 1_000_000_000_000L]));
    }

    [Fact]
    public void FastSortsHandleLargeAndAdversarialInputs()
    {
        var sorted = Enumerable.Range(0, 200_000).Select(i => (long)i).ToArray();
        var equal = Enumerable.Repeat(5L, 200_000).ToArray();
        foreach (var input in new[] { sorted, equal })
        {
            Action<long[]>[] fastSorts = [a => Sorting.QuickSort(a), Sorting.HeapSort, a => Sorting.MergeSort(a)];
            foreach (var sort in fastSorts)
            {
                var a = (long[])input.Clone();
                sort(a);
                Assert.True(input.SequenceEqual(a));
            }
        }
    }

    [Fact]
    public void MergeSortCountsInversions()
    {
        Assert.Equal(3, Sorting.CountInversions([2, 4, 1, 3, 5]));
        Assert.Equal(10, Sorting.CountInversions([5, 4, 3, 2, 1]));
        Assert.Equal(0, Sorting.CountInversions([1, 1, 1]));
        var descending = Enumerable.Range(0, 100_000).Select(i => (long)(100_000 - i)).ToArray();
        Assert.Equal(100_000L * 99_999 / 2, Sorting.CountInversions(descending));
        var random = new Random(5);
        for (var iteration = 0; iteration < 200; iteration++)
        {
            var a = new long[random.Next(40)];
            for (var i = 0; i < a.Length; i++) a[i] = random.Next(10);
            Assert.Equal(BruteInversions(a), Sorting.CountInversions(a));
        }
    }

    [Fact]
    public void QuickSelectReturnsTheKthSmallest()
    {
        var random = new Random(9);
        for (var iteration = 0; iteration < 200; iteration++)
        {
            var a = new long[random.Next(1, 51)];
            for (var i = 0; i < a.Length; i++) a[i] = random.Next(-10, 10);
            var sorted = a.Order().ToArray();
            var k = random.Next(a.Length);
            Assert.Equal(sorted[k], Sorting.QuickSelect(a, k));
            Assert.Equal(sorted[k], a[k]);
        }
        Assert.Throws<ArgumentOutOfRangeException>(() => Sorting.QuickSelect([1, 2], 2));
    }
}
