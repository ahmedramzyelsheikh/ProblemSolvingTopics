using ProblemSolving.Algorithms.DynamicProgramming;

namespace ProblemSolving.Algorithms.Tests.DynamicProgramming;

public class SosDpTests
{
    [Fact]
    public void TransformsMatchDirectSums()
    {
        long[] small = [1, 2, 3, 4];
        SosDp.SumOverSubsets(small);
        Assert.Equal([1L, 3, 4, 10], small);
        SosDp.SubsetMobius(small);
        Assert.Equal([1L, 2, 3, 4], small);
        Assert.Throws<ArgumentException>(() => SosDp.SumOverSubsets([1, 2, 3]));
        var counts = SosDp.BitProblem([3, 7, 2, 9, 2], 4);
        Assert.Equal([3L, 4, 2, 1, 2], counts.Subsets);
        Assert.Equal([2L, 1, 4, 1, 4], counts.Supersets);
        Assert.Equal([5L, 5, 4, 3, 4], counts.Intersecting);
        var random = new Random(1002);
        for (var iteration = 0; iteration < 100; iteration++)
        {
            var bits = random.Next(7);
            var size = 1 << bits;
            var f = Enumerable.Range(0, size).Select(_ => (long)random.Next(100) - 50).ToArray();
            var below = (long[])f.Clone();
            var above = (long[])f.Clone();
            SosDp.SumOverSubsets(below);
            SosDp.SumOverSupersets(above);
            for (var mask = 0; mask < size; mask++)
            {
                Assert.Equal(Enumerable.Range(0, size).Where(o => (o & mask) == o).Sum(o => f[o]), below[mask]);
                Assert.Equal(Enumerable.Range(0, size).Where(o => (o & mask) == mask).Sum(o => f[o]), above[mask]);
            }
            SosDp.SubsetMobius(below);
            Assert.Equal(f, below);
            var values = Enumerable.Range(0, 1 + random.Next(30)).Select(_ => random.Next(size)).ToArray();
            var got = SosDp.BitProblem(values, bits);
            for (var i = 0; i < values.Length; i++)
            {
                var x = values[i];
                Assert.Equal(values.Count(y => (x | y) == x), got.Subsets[i]);
                Assert.Equal(values.Count(y => (x & y) == x), got.Supersets[i]);
                Assert.Equal(values.Count(y => (x & y) != 0), got.Intersecting[i]);
            }
        }
    }
}
