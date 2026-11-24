using System.Numerics;
using ProblemSolving.Algorithms.CoreTechniques;

namespace ProblemSolving.Algorithms.Tests.CoreTechniques;

public class BitManipulationTests
{
    [Fact]
    public void SingleBitTricks()
    {
        Assert.Equal(0, BitManipulation.PopCount(0));
        Assert.Equal(5, BitManipulation.PopCount(0b1011_0110));
        Assert.Equal(64, BitManipulation.PopCount(ulong.MaxValue));
        Assert.Equal(0b100UL, BitManipulation.LowestSetBit(0b1011_0100));
        Assert.Equal(0UL, BitManipulation.LowestSetBit(0));
        Assert.True(BitManipulation.IsPowerOfTwo(1));
        Assert.True(BitManipulation.IsPowerOfTwo(1UL << 63));
        Assert.False(BitManipulation.IsPowerOfTwo(0));
        Assert.False(BitManipulation.IsPowerOfTwo(12));
        Assert.Equal(-1, BitManipulation.HighestBitIndex(0));
        Assert.Equal(7, BitManipulation.HighestBitIndex(0b1011_0100));
        var random = new Random(41);
        for (var iteration = 0; iteration < 1000; iteration++)
        {
            var x = (ulong)random.NextInt64() >> random.Next(64);
            Assert.Equal(BitOperations.PopCount(x), BitManipulation.PopCount(x));
            var highest = -1;
            for (var b = 0; b < 64; b++)
                if ((x >> b & 1) == 1) highest = b;
            Assert.Equal(highest, BitManipulation.HighestBitIndex(x));
        }
    }

    [Fact]
    public void SubmasksAreEnumeratedOnceInDecreasingOrder()
    {
        Assert.Equal([0b1011u, 0b1010, 0b1001, 0b1000, 0b0011, 0b0010, 0b0001, 0], BitManipulation.Submasks(0b1011));
        Assert.Equal([0u], BitManipulation.Submasks(0));
        long total = 0;
        for (uint mask = 0; mask < 1 << 10; mask++)
        {
            var subs = BitManipulation.Submasks(mask);
            Assert.Equal(1 << BitOperations.PopCount(mask), subs.Count);
            Assert.All(subs, s => Assert.Equal(0u, s & ~mask));
            Assert.Equal(subs.OrderDescending(), subs);
            total += subs.Count;
        }
        Assert.Equal(59049, total);
    }

    [Fact]
    public void GospersHackListsEveryMaskWithKBits()
    {
        for (var n = 0; n <= 10; n++)
            for (var k = 0; k <= n; k++)
            {
                var expected = Enumerable.Range(0, 1 << n).Select(m => (uint)m).Where(m => BitOperations.PopCount(m) == k).ToList();
                Assert.Equal(expected, BitManipulation.MasksWithKBits(n, k));
            }
        Assert.Throws<ArgumentOutOfRangeException>(() => BitManipulation.MasksWithKBits(3, 4));
    }

    [Fact]
    public void GrayCodeChangesOneBitPerStep()
    {
        Assert.Equal([0u, 1, 3, 2, 6, 7, 5, 4], BitManipulation.GrayCode(3));
        for (var n = 0; n <= 12; n++)
        {
            var code = BitManipulation.GrayCode(n);
            Assert.Equal(code.Length, code.Distinct().Count());
            for (var i = 1; i < code.Length; i++) Assert.Equal(1, BitOperations.PopCount(code[i] ^ code[i - 1]));
        }
    }

    [Fact]
    public void XorOfZeroToN()
    {
        ulong running = 0;
        for (ulong n = 0; n < 1000; n++)
        {
            running ^= n;
            Assert.Equal(running, BitManipulation.XorUpTo(n));
        }
    }

    [Fact]
    public void AppleDivisionInGrayCodeOrder()
    {
        Assert.Equal(1, BitManipulation.MinSubsetDifference([3, 2, 7, 4, 1]));
        Assert.Equal(0, BitManipulation.MinSubsetDifference([]));
        Assert.Equal(1_000_000_000, BitManipulation.MinSubsetDifference([1_000_000_000]));
        var random = new Random(42);
        for (var iteration = 0; iteration < 200; iteration++)
        {
            var w = Enumerable.Range(0, random.Next(12)).Select(_ => (long)random.Next(1, 101)).ToArray();
            var total = w.Sum();
            var best = total;
            for (var mask = 0; mask < 1 << w.Length; mask++)
            {
                var subset = w.Where((_, k) => (mask >> k & 1) == 1).Sum();
                best = Math.Min(best, Math.Abs(total - 2 * subset));
            }
            Assert.Equal(best, BitManipulation.MinSubsetDifference(w));
        }
    }
}
