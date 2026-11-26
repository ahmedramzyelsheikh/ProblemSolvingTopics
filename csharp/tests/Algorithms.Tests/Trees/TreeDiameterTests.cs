using ProblemSolving.Algorithms.Trees;

namespace ProblemSolving.Algorithms.Tests.Trees;

public class TreeDiameterTests
{
    [Fact]
    public void SmallTrees()
    {
        var adjacency = TreeTraversal.AdjacencyFromEdges(7, [(0, 1), (1, 2), (2, 3), (1, 4), (4, 5), (5, 6)]);
        var diameter = TreeDiameter.Find(TreeDiameter.UnitWeights(adjacency));
        Assert.Equal(5, diameter.Length);
        Assert.Equal(6, diameter.Path.Count);
        Assert.Equal([1, 4], TreeDiameter.Centers(adjacency));
        Assert.Equal([0], TreeDiameter.Centers(TreeTraversal.AdjacencyFromEdges(1, [])));
        Assert.Equal([0, 1], TreeDiameter.Centers(TreeTraversal.AdjacencyFromEdges(2, [(0, 1)])));
        var weighted = new List<(int To, long Weight)>[4];
        for (var i = 0; i < 4; i++) weighted[i] = [];
        void Add(int u, int v, long w)
        {
            weighted[u].Add((v, w));
            weighted[v].Add((u, w));
        }
        Add(0, 1, 5);
        Add(1, 2, 1);
        Add(1, 3, 7);
        Assert.Equal(12, TreeDiameter.Find(weighted).Length);
        Assert.Equal([12L, 7, 8, 12], TreeDiameter.Eccentricities(weighted));
        weighted[0][0] = (1, -1);
        Assert.Throws<ArgumentException>(() => TreeDiameter.Find(weighted));
    }

    [Fact]
    public void MatchesAllPairsDistances()
    {
        var random = new Random(421);
        for (var iteration = 0; iteration < 200; iteration++)
        {
            var n = 1 + random.Next(40);
            var adjacency = TreeTraversal.AdjacencyFromEdges(n, TreeTestSupport.RandomTreeEdges(n, random));
            var d = TreeTestSupport.AllPairsDistances(adjacency);
            var eccentricity = Enumerable.Range(0, n).Select(u => (long)Enumerable.Range(0, n).Max(v => d[u, v])).ToArray();
            var diameter = TreeDiameter.Find(TreeDiameter.UnitWeights(adjacency));
            Assert.Equal(eccentricity.Max(), diameter.Length);
            Assert.Equal(diameter.Length + 1, diameter.Path.Count);
            for (var i = 1; i < diameter.Path.Count; i++) Assert.Equal(1, d[diameter.Path[i - 1], diameter.Path[i]]);
            Assert.Equal(eccentricity, TreeDiameter.Eccentricities(TreeDiameter.UnitWeights(adjacency)));
            var radius = eccentricity.Min();
            Assert.Equal(Enumerable.Range(0, n).Where(v => eccentricity[v] == radius).ToList(), TreeDiameter.Centers(adjacency));
        }
    }
}
