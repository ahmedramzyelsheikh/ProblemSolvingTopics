using ProblemSolving.Algorithms.LinearDataStructures;

namespace ProblemSolving.Algorithms.Tests.LinearDataStructures;

public class DynamicArrayTests
{
    [Fact]
    public void BehavesLikeListUnderRandomOperations()
    {
        var random = new Random(71);
        var mine = new DynamicArray<long>();
        var reference = new List<long>();
        for (var step = 0; step < 20000; step++)
        {
            var op = random.Next(10);
            if (op < 5 || reference.Count == 0)
            {
                long value = random.Next(1000);
                mine.Add(value);
                reference.Add(value);
            }
            else if (op < 7)
            {
                mine.RemoveLast();
                reference.RemoveAt(reference.Count - 1);
            }
            else if (op < 8)
            {
                var index = random.Next(reference.Count + 1);
                mine.Insert(index, -1);
                reference.Insert(index, -1);
            }
            else
            {
                var index = random.Next(reference.Count);
                mine.RemoveAt(index);
                reference.RemoveAt(index);
            }
            Assert.Equal(reference.Count, mine.Count);
        }
        for (var i = 0; i < reference.Count; i++) Assert.Equal(reference[i], mine[i]);
    }

    [Fact]
    public void DoublingMakesAddAmortisedConstant()
    {
        var a = new DynamicArray<int>();
        const int n = 1_000_000;
        for (var i = 0; i < n; i++) a.Add(i);
        Assert.Equal(1 << 20, a.Capacity);
        Assert.True(a.TotalMoves < 2L * n);
        Assert.Equal(n - 1, a[n - 1]);
    }

    [Fact]
    public void BoundsAreChecked()
    {
        var a = new DynamicArray<string>();
        Assert.Throws<InvalidOperationException>(() => a.RemoveLast());
        Assert.Throws<ArgumentOutOfRangeException>(() => a[0]);
        a.Add("x");
        Assert.Equal("x", a.Last);
        Assert.Throws<ArgumentOutOfRangeException>(() => a.Insert(5, "y"));
        Assert.Throws<ArgumentOutOfRangeException>(() => a.RemoveAt(1));
        a.Reserve(100);
        Assert.Equal(100, a.Capacity);
    }

    [Fact]
    public void RotateLeftByReversals()
    {
        long[] a = [1, 2, 3, 4, 5, 6, 7];
        ArrayTechniques.RotateLeft(a, 3);
        Assert.Equal([4L, 5, 6, 7, 1, 2, 3], a);
        ArrayTechniques.RotateLeft(a, 11);
        Assert.Equal([1L, 2, 3, 4, 5, 6, 7], a);
        long[] empty = [];
        ArrayTechniques.RotateLeft(empty, 3);
        Assert.Empty(empty);
    }

    [Fact]
    public void SpiralOrder()
    {
        Assert.Equal([1L, 2, 3, 6, 9, 8, 7, 4, 5], ArrayTechniques.SpiralOrder([[1, 2, 3], [4, 5, 6], [7, 8, 9]]));
        Assert.Equal([1L, 2, 3, 4, 8, 12, 11, 10, 9, 5, 6, 7], ArrayTechniques.SpiralOrder([[1, 2, 3, 4], [5, 6, 7, 8], [9, 10, 11, 12]]));
        Assert.Equal([1L, 2, 3], ArrayTechniques.SpiralOrder([[1], [2], [3]]));
        Assert.Empty(ArrayTechniques.SpiralOrder([]));
        for (var rows = 1; rows <= 6; rows++)
            for (var cols = 1; cols <= 6; cols++)
            {
                var c = cols;
                var m = Enumerable.Range(0, rows).Select(r => Enumerable.Range(0, c).Select(x => (long)(r * c + x)).ToArray()).ToArray();
                Assert.Equal(Enumerable.Range(0, rows * cols).Select(x => (long)x), ArrayTechniques.SpiralOrder(m).Order());
            }
    }
}
