using ProblemSolving.Algorithms.RangeQueries;
using ProblemSolving.Algorithms.Trees;

namespace ProblemSolving.Algorithms.Tests.RangeQueries;

public class MergeableSegmentTreesTests
{
    [Fact]
    public void MergedCountsAndModes()
    {
        var forest = new MergeableSegmentTrees(10);
        var a = forest.Insert(forest.Make(3), 7, 2);
        var b = forest.Insert(forest.Make(7), 1);
        var merged = forest.Merge(a, b);
        Assert.Equal(5, forest.Total(merged));
        Assert.Equal(2, forest.Count(merged, 0, 5));
        Assert.Equal((7, 3L), forest.Mode(merged));
        var random = new Random(726);
        for (var iteration = 0; iteration < 100; iteration++)
        {
            var universe = 1 + random.Next(30);
            var f = new MergeableSegmentTrees(universe);
            var roots = new List<int>();
            var sets = new List<Dictionary<int, long>>();
            for (var s = 0; s < 8; s++)
            {
                var root = 0;
                var m = new Dictionary<int, long>();
                for (var k = 0; k < 6; k++)
                {
                    var v = random.Next(universe);
                    root = f.Insert(root, v);
                    m[v] = m.GetValueOrDefault(v) + 1;
                }
                roots.Add(root);
                sets.Add(m);
            }
            while (roots.Count > 1)
            {
                var i = random.Next(roots.Count);
                var j = random.Next(roots.Count);
                if (i == j) continue;
                roots[i] = f.Merge(roots[i], roots[j]);
                foreach (var (v, c) in sets[j]) sets[i][v] = sets[i].GetValueOrDefault(v) + c;
                roots.RemoveAt(j);
                sets.RemoveAt(j);
                for (var k = 0; k < roots.Count; k++)
                {
                    var best = sets[k].OrderByDescending(e => e.Value).ThenBy(e => e.Key).First();
                    Assert.Equal(sets[k].Values.Sum(), f.Total(roots[k]));
                    Assert.Equal((best.Key, best.Value), f.Mode(roots[k]));
                    var lo = random.Next(universe + 1);
                    var hi = lo + random.Next(universe - lo + 1);
                    Assert.Equal(sets[k].Where(e => lo <= e.Key && e.Key < hi).Sum(e => e.Value), f.Count(roots[k], lo, hi));
                }
            }
        }
    }

    [Fact]
    public void MostFrequentColourInEverySubtree()
    {
        var adjacency = TreeTraversal.AdjacencyFromEdges(6, [(0, 1), (0, 2), (1, 3), (1, 4), (2, 5)]);
        var modes = MergeableSegmentTrees.SubtreeModes(adjacency, [2, 1, 3, 1, 2, 3], 0);
        Assert.Equal((1, 2L), modes[0]);
        Assert.Equal((1, 2L), modes[1]);
        Assert.Equal((3, 2L), modes[2]);
        Assert.Equal((2, 1L), modes[4]);
        var random = new Random(727);
        for (var iteration = 0; iteration < 100; iteration++)
        {
            var n = 1 + random.Next(40);
            var edges = Enumerable.Range(1, n - 1).Select(v => (random.Next(v), v)).ToList();
            var colours = Enumerable.Range(0, n).Select(_ => random.Next(5)).ToArray();
            var adj = TreeTraversal.AdjacencyFromEdges(n, edges);
            var got = MergeableSegmentTrees.SubtreeModes(adj, colours, 0);
            var tree = TreeTraversal.RootTree(adj, 0);
            for (var v = 0; v < n; v++)
            {
                var count = new Dictionary<int, long>();
                for (var u = 0; u < n; u++)
                {
                    var x = u;
                    while (x != -1 && x != v) x = tree.Parent[x];
                    if (x == v) count[colours[u]] = count.GetValueOrDefault(colours[u]) + 1;
                }
                var best = count.OrderByDescending(e => e.Value).ThenBy(e => e.Key).First();
                Assert.Equal((best.Key, best.Value), got[v]);
            }
        }
    }
}
