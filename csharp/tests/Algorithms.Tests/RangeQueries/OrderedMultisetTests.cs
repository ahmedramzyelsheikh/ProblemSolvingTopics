using ProblemSolving.Algorithms.RangeQueries;

namespace ProblemSolving.Algorithms.Tests.RangeQueries;

public class OrderedMultisetTests
{
    [Fact]
    public void RanksAndOrderStatistics()
    {
        var set = new OrderedMultiset(10);
        foreach (var x in new[] { 5, 1, 5, 9 }) set.Insert(x);
        Assert.Equal(4, set.Count);
        Assert.Equal(2, set.CountOf(5));
        Assert.Equal(1, set.CountLess(5));
        Assert.Equal(3, set.CountIn(2, 10));
        Assert.Equal(1, set.Kth(0));
        Assert.Equal(5, set.Kth(2));
        Assert.Equal(9, set.Kth(3));
        Assert.True(set.Remove(5));
        Assert.False(set.Remove(4));
        Assert.Throws<ArgumentOutOfRangeException>(() => set.Kth(3));
        var random = new Random(709);
        var randomSet = new OrderedMultiset(200);
        var reference = new List<int>();
        for (var step = 0; step < 20000; step++)
        {
            var x = random.Next(200);
            switch (random.Next(4))
            {
                case 0:
                case 1:
                    randomSet.Insert(x);
                    var position = reference.BinarySearch(x);
                    reference.Insert(position < 0 ? ~position : position, x);
                    break;
                case 2:
                    Assert.Equal(reference.Remove(x), randomSet.Remove(x));
                    break;
                default:
                    Assert.Equal(reference.Count(y => y < x), randomSet.CountLess(x));
                    Assert.Equal(reference.Count(y => y == x), randomSet.CountOf(x));
                    if (reference.Count > 0)
                    {
                        var k = random.Next(reference.Count);
                        Assert.Equal(reference[k], randomSet.Kth(k));
                    }
                    break;
            }
            Assert.Equal(reference.Count, randomSet.Count);
        }
    }
}
