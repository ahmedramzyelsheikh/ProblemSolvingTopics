namespace ProblemSolving.Algorithms.CoreTechniques;

public sealed class CoordinateCompressor
{
    private readonly long[] _values;

    public CoordinateCompressor(IEnumerable<long> values)
    {
        _values = values.Distinct().Order().ToArray();
    }

    public int Count => _values.Length;

    public int IndexOf(long x)
    {
        var index = CountLess(x);
        if (index == _values.Length || _values[index] != x) throw new KeyNotFoundException("Value was not compressed.");
        return index;
    }

    public int CountLess(long x) => BinarySearch.LowerBound(_values, x);

    public long ValueAt(int index) => _values[index];
}

public readonly record struct Rectangle(long X1, long Y1, long X2, long Y2);

public static class CoordinateCompression
{
    public static int[] Compress(IReadOnlyList<long> a)
    {
        var compressor = new CoordinateCompressor(a);
        return a.Select(compressor.IndexOf).ToArray();
    }

    public static long UnionArea(IReadOnlyList<Rectangle> rectangles)
    {
        foreach (var r in rectangles)
        {
            if (r.X1 >= r.X2 || r.Y1 >= r.Y2) throw new ArgumentException("Empty rectangle.", nameof(rectangles));
        }
        var cx = new CoordinateCompressor(rectangles.SelectMany(r => new[] { r.X1, r.X2 }));
        var cy = new CoordinateCompressor(rectangles.SelectMany(r => new[] { r.Y1, r.Y2 }));
        if (cx.Count == 0) return 0;
        var cover = new int[cx.Count + 1, cy.Count + 1];
        foreach (var r in rectangles)
        {
            int a = cx.IndexOf(r.X1), b = cx.IndexOf(r.X2), c = cy.IndexOf(r.Y1), d = cy.IndexOf(r.Y2);
            cover[a, c]++;
            cover[a, d]--;
            cover[b, c]--;
            cover[b, d]++;
        }
        long area = 0;
        for (var i = 0; i + 1 < cx.Count; i++)
        {
            for (var j = 0; j + 1 < cy.Count; j++)
            {
                if (i > 0) cover[i, j] += cover[i - 1, j];
                if (j > 0) cover[i, j] += cover[i, j - 1];
                if (i > 0 && j > 0) cover[i, j] -= cover[i - 1, j - 1];
                if (cover[i, j] > 0) area += (cx.ValueAt(i + 1) - cx.ValueAt(i)) * (cy.ValueAt(j + 1) - cy.ValueAt(j));
            }
        }
        return area;
    }
}
