using ProblemSolving.Algorithms.AdvancedTrees;

namespace ProblemSolving.Algorithms.Tests.AdvancedTrees;

public class LinkCutTreeTests
{
    private static List<int> BrutePath(HashSet<int>[] adjacency, int u, int v)
    {
        var parent = Enumerable.Repeat(-2, adjacency.Length).ToArray();
        var queue = new List<int> { u };
        parent[u] = -1;
        for (var i = 0; i < queue.Count; i++)
            foreach (var w in adjacency[queue[i]])
                if (parent[w] == -2)
                {
                    parent[w] = queue[i];
                    queue.Add(w);
                }
        if (parent[v] == -2) return [];
        var path = new List<int>();
        for (var x = v; x != -1; x = parent[x]) path.Add(x);
        path.Reverse();
        return path;
    }

    [Fact]
    public void MaintainsADynamicForest()
    {
        var small = new LinkCutTree([1, 2, 3, 4]);
        Assert.True(small.Link(0, 1));
        Assert.True(small.Link(1, 2));
        Assert.True(small.Link(1, 3));
        Assert.False(small.Link(2, 3));
        Assert.Equal(9, small.PathSum(2, 3));
        Assert.Equal(1, small.Lca(0, 2, 3));
        Assert.True(small.Cut(1, 2));
        Assert.False(small.Cut(0, 2));
        Assert.False(small.Connected(0, 2));
        var random = new Random(816);
        for (var iteration = 0; iteration < 60; iteration++)
        {
            var n = 1 + random.Next(30);
            var value = Enumerable.Range(0, n).Select(_ => (long)random.Next(21) - 10).ToArray();
            var tree = new LinkCutTree(value);
            var adjacency = Enumerable.Range(0, n).Select(_ => new HashSet<int>()).ToArray();
            for (var step = 0; step < 400; step++)
            {
                int u = random.Next(n), v = random.Next(n);
                var path = BrutePath(adjacency, u, v);
                Assert.Equal(path.Count > 0, tree.Connected(u, v));
                switch (random.Next(5))
                {
                    case 0:
                        Assert.Equal(path.Count == 0, tree.Link(u, v));
                        if (path.Count == 0)
                        {
                            adjacency[u].Add(v);
                            adjacency[v].Add(u);
                        }
                        break;
                    case 1:
                        var edge = adjacency[u].Contains(v);
                        Assert.Equal(edge, tree.Cut(u, v));
                        if (edge)
                        {
                            adjacency[u].Remove(v);
                            adjacency[v].Remove(u);
                        }
                        break;
                    case 2:
                        value[u] = random.Next(21) - 10;
                        tree.Set(u, value[u]);
                        break;
                    case 3:
                        if (path.Count > 0) Assert.Equal(path.Sum(x => value[x]), tree.PathSum(u, v));
                        break;
                    default:
                        if (path.Count > 0)
                        {
                            var r = path[random.Next(path.Count)];
                            var toU = BrutePath(adjacency, r, u);
                            var toV = BrutePath(adjacency, r, v);
                            var common = 0;
                            while (common < toU.Count && common < toV.Count && toU[common] == toV[common]) common++;
                            Assert.Equal(toU[common - 1], tree.Lca(r, u, v));
                        }
                        break;
                }
            }
        }
    }
}
