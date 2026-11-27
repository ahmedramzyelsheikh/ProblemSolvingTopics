namespace ProblemSolving.Algorithms.DynamicProgramming;

public readonly record struct Line(long Slope, long Intercept)
{
    public long At(long x) => Slope * x + Intercept;
}

public sealed class LiChaoTree
{
    private readonly long _low;
    private readonly long _high;
    private readonly List<Line> _line = [default];
    private readonly List<bool> _hasLine = [false];
    private readonly List<int> _left = [-1];
    private readonly List<int> _right = [-1];

    public LiChaoTree(long low, long high)
    {
        if (low > high) throw new ArgumentException("Empty range.");
        _low = low;
        _high = high;
    }

    public void AddLine(long slope, long intercept)
    {
        var line = new Line(slope, intercept);
        int node = 0;
        long lo = _low, hi = _high;
        while (true)
        {
            if (!_hasLine[node])
            {
                _line[node] = line;
                _hasLine[node] = true;
                return;
            }
            var mid = lo + (hi - lo) / 2;
            var here = _line[node];
            var betterLeft = line.At(lo) < here.At(lo);
            var betterMid = line.At(mid) < here.At(mid);
            if (betterMid)
            {
                _line[node] = line;
                line = here;
            }
            if (lo == hi) return;
            if (betterLeft != betterMid)
            {
                if (_left[node] < 0) _left[node] = Create();
                node = _left[node];
                hi = mid;
            }
            else
            {
                if (_right[node] < 0) _right[node] = Create();
                node = _right[node];
                lo = mid + 1;
            }
        }
    }

    public long Query(long x)
    {
        if (x < _low || x > _high) throw new ArgumentOutOfRangeException(nameof(x));
        var best = long.MaxValue;
        int node = 0;
        long lo = _low, hi = _high;
        while (node >= 0)
        {
            if (_hasLine[node]) best = Math.Min(best, _line[node].At(x));
            var mid = lo + (hi - lo) / 2;
            if (x <= mid)
            {
                node = _left[node];
                hi = mid;
            }
            else
            {
                node = _right[node];
                lo = mid + 1;
            }
        }
        return best;
    }

    private int Create()
    {
        _line.Add(default);
        _hasLine.Add(false);
        _left.Add(-1);
        _right.Add(-1);
        return _line.Count - 1;
    }
}

public sealed class MonotoneCht
{
    private readonly List<Line> _lines = [];
    private int _pointer;
    private long _lastQuery = long.MinValue;

    public void AddLine(long slope, long intercept)
    {
        if (_lines.Count > 0 && slope > _lines[^1].Slope) throw new ArgumentException("Slopes must be non-increasing.");
        var line = new Line(slope, intercept);
        if (_lines.Count > 0 && _lines[^1].Slope == slope)
        {
            if (_lines[^1].Intercept <= intercept) return;
            _lines.RemoveAt(_lines.Count - 1);
        }
        while (_lines.Count >= 2 && Useless(_lines[^2], _lines[^1], line)) _lines.RemoveAt(_lines.Count - 1);
        _lines.Add(line);
        if (_pointer >= _lines.Count) _pointer = _lines.Count - 1;
    }

    public long Query(long x)
    {
        if (_lines.Count == 0) throw new InvalidOperationException("No lines.");
        if (x < _lastQuery) throw new ArgumentException("Queries must be non-decreasing.", nameof(x));
        _lastQuery = x;
        while (_pointer + 1 < _lines.Count && _lines[_pointer + 1].At(x) <= _lines[_pointer].At(x)) _pointer++;
        return _lines[_pointer].At(x);
    }

    private static bool Useless(Line a, Line b, Line c) =>
        (Int128)(c.Intercept - a.Intercept) * (a.Slope - b.Slope) <= (Int128)(b.Intercept - a.Intercept) * (a.Slope - c.Slope);
}

public static class ConvexHullTrick
{
    public static long FrogMinCost(IReadOnlyList<long> heights, long jumpCost)
    {
        if (heights.Count == 0) throw new ArgumentException("No stones.", nameof(heights));
        var tree = new LiChaoTree(heights.Min(), heights.Max());
        long best = 0;
        tree.AddLine(-2 * heights[0], heights[0] * heights[0]);
        for (var j = 1; j < heights.Count; j++)
        {
            best = heights[j] * heights[j] + jumpCost + tree.Query(heights[j]);
            tree.AddLine(-2 * heights[j], best + heights[j] * heights[j]);
        }
        return best;
    }
}
