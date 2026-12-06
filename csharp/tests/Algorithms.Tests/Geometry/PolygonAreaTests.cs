using ProblemSolving.Algorithms.Geometry;

namespace ProblemSolving.Algorithms.Tests.Geometry;

public class PolygonAreaTests
{
    [Fact]
    public void SimpleExamples()
    {
        List<Point> square = [new(0, 0), new(4, 0), new(4, 4), new(0, 4)];
        Assert.Equal(32, PolygonArea.TwiceSignedArea(square));
        Assert.Equal(16.0, PolygonArea.Area(square), 9);
        Assert.Equal(16, PolygonArea.BoundaryLatticePoints(square));
        Assert.Equal(9, PolygonArea.InteriorLatticePoints(square));
        var (cx, cy) = PolygonArea.Centroid(square);
        Assert.Equal(2.0, cx, 9);
        Assert.Equal(2.0, cy, 9);
        Assert.Equal(-32, PolygonArea.TwiceSignedArea([new(0, 0), new(0, 4), new(4, 4), new(4, 0)]));
    }

    [Fact]
    public void PicksTheoremMatchesCounting()
    {
        var random = new Random(12201);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var range = 2 + random.Next(9);
            var polygon = GeometryTestHelpers.RandomStarPolygon(random, range, 3 + random.Next(10));
            long inside = 0, boundary = 0;
            for (var x = -range; x <= range; x++)
            {
                for (var y = -range; y <= range; y++)
                {
                    var where = GeometryTestHelpers.Locate(polygon, new Point(x, y));
                    if (where == 1) inside++;
                    if (where == 0) boundary++;
                }
            }
            Assert.True(PolygonArea.TwiceSignedArea(polygon) > 0);
            Assert.Equal(boundary, PolygonArea.BoundaryLatticePoints(polygon));
            Assert.Equal(inside, PolygonArea.InteriorLatticePoints(polygon));
            Assert.Equal(2 * inside + boundary - 2, PolygonArea.TwiceSignedArea(polygon));
        }
    }
}
