using static ProblemSolving.Algorithms.Foundations.IntegerArithmetic;

namespace ProblemSolving.Algorithms.Tests.Foundations;

public class IntegerArithmeticTests
{
    [Theory]
    [InlineData(7, 2, 3, 4)]
    [InlineData(-7, 2, -4, -3)]
    [InlineData(7, -2, -4, -3)]
    [InlineData(-7, -2, 3, 4)]
    [InlineData(-6, 2, -3, -3)]
    [InlineData(6, 3, 2, 2)]
    public void FloorAndCeilDivision(long a, long b, long floor, long ceil)
    {
        Assert.Equal(floor, FloorDiv(a, b));
        Assert.Equal(ceil, CeilDiv(a, b));
    }

    [Fact]
    public void TheatreSquareNeeds64Bits()
    {
        Assert.Equal(1_000_000_000_000_000_000L, CeilDiv(1_000_000_000, 1) * CeilDiv(1_000_000_000, 1));
    }

    [Fact]
    public void MidpointNeverOverflows()
    {
        Assert.Equal(5, Midpoint(2, 9));
        Assert.Equal(-6, Midpoint(-9, -2));
        Assert.Equal(long.MaxValue - 1, Midpoint(long.MaxValue, long.MaxValue - 2));
        Assert.Equal(-1, Midpoint(long.MinValue, long.MaxValue));
        Assert.Equal(long.MinValue, Midpoint(long.MinValue, long.MinValue));
    }

    [Fact]
    public void ModularHelpersStayInRange()
    {
        const long mod = 1_000_000_007;
        Assert.Equal(mod - 1, NormalizeMod(-1, mod));
        Assert.Equal(0, NormalizeMod(-mod, mod));
        Assert.Equal(5, NormalizeMod(3 * mod + 5, mod));
        Assert.Equal(mod - 2, AddMod(mod - 1, mod - 1, mod));
        Assert.Equal(mod - 2, SubMod(3, 5, mod));
        Assert.Equal(1, MulMod(mod - 1, mod - 1, mod));
        const long big = 1_000_000_000_000_000_003L;
        Assert.Equal(1, MulMod(big - 1, big - 1, big));
    }

    [Fact]
    public void OverflowDetection()
    {
        Assert.True(AddOverflows(long.MaxValue, 1));
        Assert.True(AddOverflows(long.MinValue, -1));
        Assert.False(AddOverflows(long.MaxValue, -1));
        Assert.True(MulOverflows(3_037_000_500L, 3_037_000_500L));
        Assert.False(MulOverflows(3_037_000_499L, 3_037_000_499L));
        Assert.True(MulOverflows(long.MinValue, -1));
    }
}
