using ProblemSolving.Algorithms.CoreTechniques;

namespace ProblemSolving.Algorithms.Tests.CoreTechniques;

public class CoordinateCompressionTests
{
    [Fact]
    public void CompressionKeepsTheRelativeOrder()
    {
        long[] a = [1_000_000_000, -5, 42, -5, 7, 1_000_000_000];
        Assert.Equal([3, 0, 2, 0, 1, 3], CoordinateCompression.Compress(a));
        var c = new CoordinateCompressor(a);
        Assert.Equal(4, c.Count);
        Assert.Equal(2, c.IndexOf(42));
        Assert.Equal(42, c.ValueAt(2));
        Assert.Equal(2, c.CountLess(8));
        Assert.Equal(0, c.CountLess(-100));
        Assert.Throws<KeyNotFoundException>(() => c.IndexOf(8));
        var random = new Random(15);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var b = new long[random.Next(20)];
            for (var i = 0; i < b.Length; i++) b[i] = random.Next(-1_000_000, 1_000_001);
            var ranks = CoordinateCompression.Compress(b);
            for (var i = 0; i < b.Length; i++)
                for (var j = 0; j < b.Length; j++)
                {
                    Assert.Equal(b[i] < b[j], ranks[i] < ranks[j]);
                    Assert.Equal(b[i] == b[j], ranks[i] == ranks[j]);
                }
        }
    }

    [Fact]
    public void AreaOfAUnionOfRectangles()
    {
        Assert.Equal(0, CoordinateCompression.UnionArea([]));
        Assert.Equal(7, CoordinateCompression.UnionArea([new(0, 0, 2, 2), new(1, 1, 3, 3)]));
        Assert.Equal(1_000_000_000_000_000_000L,
            CoordinateCompression.UnionArea([new(0, 0, 1_000_000_000, 1_000_000_000), new(0, 0, 1, 1)]));
        Assert.Throws<ArgumentException>(() => CoordinateCompression.UnionArea([new(0, 0, 0, 5)]));
        var random = new Random(16);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var rectangles = new List<Rectangle>();
            var covered = new bool[12, 12];
            for (var k = random.Next(6); k > 0; k--)
            {
                var x1 = random.Next(11);
                var x2 = random.Next(x1 + 1, 13);
                var y1 = random.Next(11);
                var y2 = random.Next(y1 + 1, 13);
                rectangles.Add(new Rectangle(x1, y1, x2, y2));
                for (var x = x1; x < x2; x++)
                    for (var y = y1; y < y2; y++)
                        covered[x, y] = true;
            }
            var expected = covered.Cast<bool>().Count(cell => cell);
            Assert.Equal(expected, CoordinateCompression.UnionArea(rectangles));
        }
    }
}
