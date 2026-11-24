using ProblemSolving.Algorithms.CoreTechniques;

namespace ProblemSolving.Algorithms.Tests.CoreTechniques;

public class MeetInTheMiddleTests
{
    private static List<long> BruteSums(long[] a)
    {
        var sums = new List<long>();
        for (var mask = 0; mask < 1 << a.Length; mask++)
            sums.Add(a.Where((_, k) => (mask >> k & 1) == 1).Sum());
        return sums;
    }

    [Fact]
    public void SubsetSumsAreIndexedByMask()
    {
        Assert.Equal([0L], MeetInTheMiddle.SubsetSums([]));
        Assert.Equal([0L, 1, 2, 3, 4, 5, 6, 7], MeetInTheMiddle.SubsetSums([1, 2, 4]));
        Assert.Equal([0L, 5, -3, 2], MeetInTheMiddle.SubsetSums([5, -3]));
    }

    [Fact]
    public void CountSubsetsWithAGivenSum()
    {
        Assert.Equal(3, MeetInTheMiddle.CountSubsetsWithSum([1, 2, 3, 2], 5));
        Assert.Equal(1, MeetInTheMiddle.CountSubsetsWithSum([], 0));
        Assert.Equal(137846528820L, MeetInTheMiddle.CountSubsetsWithSum(Enumerable.Repeat(1L, 40).ToArray(), 20));
        var random = new Random(61);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var a = Enumerable.Range(0, random.Next(13)).Select(_ => (long)random.Next(-3, 8)).ToArray();
            long target = random.Next(-5, 16);
            Assert.Equal(BruteSums(a).Count(s => s == target), MeetInTheMiddle.CountSubsetsWithSum(a, target));
        }
    }

    [Fact]
    public void ClosestSubsetSum()
    {
        Assert.Equal(0, MeetInTheMiddle.ClosestSubsetSum([5, -7, 3, 5], 6));
        Assert.Equal(1, MeetInTheMiddle.ClosestSubsetSum([7, -9, 15, -2], -5));
        Assert.Equal(7, MeetInTheMiddle.ClosestSubsetSum([1, 2, 3], -7));
        var random = new Random(62);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var a = Enumerable.Range(0, random.Next(13)).Select(_ => (long)random.Next(-20, 21)).ToArray();
            long goal = random.Next(-50, 51);
            Assert.Equal(BruteSums(a).Min(s => Math.Abs(s - goal)), MeetInTheMiddle.ClosestSubsetSum(a, goal));
        }
    }

    [Fact]
    public void MaximumSubsetSumModulo()
    {
        Assert.Equal(3, MeetInTheMiddle.MaxSubsetSumMod([5, 2, 4, 1], 4));
        Assert.Equal(19, MeetInTheMiddle.MaxSubsetSumMod([199, 41, 299], 20));
        var random = new Random(63);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var a = Enumerable.Range(0, random.Next(13)).Select(_ => (long)random.Next(1000)).ToArray();
            long m = random.Next(1, 98);
            Assert.Equal(BruteSums(a).Max(s => s % m), MeetInTheMiddle.MaxSubsetSumMod(a, m));
        }
    }
}
