using System.Numerics;
using ProblemSolving.Algorithms.DynamicProgramming;
using ProblemSolving.Algorithms.Trees;

namespace ProblemSolving.Algorithms.Tests.DynamicProgramming;

public class TreeDpTests
{
    [Fact]
    public void TreeResultsMatchSubsetSearch()
    {
        var path = TreeTraversal.AdjacencyFromEdges(5, [(0, 1), (1, 2), (2, 3), (3, 4)]);
        Assert.Equal(3, TreeDp.MaxWeightIndependentSet(path, [1, 1, 1, 1, 1]));
        Assert.Equal(2, TreeDp.MaxMatching(path));
        Assert.Equal(2, TreeDp.MinVertexCover(path));
        Assert.Equal(13, TreeDp.CountIndependentSets(path, 1_000_000_007));
        var random = new Random(1004);
        for (var iteration = 0; iteration < 200; iteration++)
        {
            var n = 1 + random.Next(12);
            var label = Enumerable.Range(0, n).ToArray();
            random.Shuffle(label);
            var edges = Enumerable.Range(1, Math.Max(0, n - 1)).Select(v => (label[v], label[random.Next(v)])).ToList();
            var adjacency = TreeTraversal.AdjacencyFromEdges(n, edges);
            var weight = Enumerable.Range(0, n).Select(_ => (long)random.Next(20)).ToArray();
            long bestSet = 0, sets = 0;
            var cover = n;
            for (var mask = 0; mask < 1 << n; mask++)
            {
                var independent = edges.All(e => (mask >> e.Item1 & 1) == 0 || (mask >> e.Item2 & 1) == 0);
                var covers = edges.All(e => (mask >> e.Item1 & 1) == 1 || (mask >> e.Item2 & 1) == 1);
                if (independent)
                {
                    sets++;
                    bestSet = Math.Max(bestSet, Enumerable.Range(0, n).Where(v => (mask >> v & 1) == 1).Sum(v => weight[v]));
                }
                if (covers) cover = Math.Min(cover, BitOperations.PopCount((uint)mask));
            }
            var matching = 0;
            for (var mask = 0; mask < 1 << edges.Count; mask++)
            {
                var used = new bool[n];
                var ok = true;
                for (var e = 0; e < edges.Count && ok; e++)
                {
                    if ((mask >> e & 1) == 0) continue;
                    if (used[edges[e].Item1] || used[edges[e].Item2]) ok = false;
                    used[edges[e].Item1] = used[edges[e].Item2] = true;
                }
                if (ok) matching = Math.Max(matching, BitOperations.PopCount((uint)mask));
            }
            Assert.Equal(bestSet, TreeDp.MaxWeightIndependentSet(adjacency, weight));
            Assert.Equal(sets, TreeDp.CountIndependentSets(adjacency, 1_000_000_007));
            Assert.Equal(cover, TreeDp.MinVertexCover(adjacency));
            Assert.Equal(matching, TreeDp.MaxMatching(adjacency));
        }
    }
}
