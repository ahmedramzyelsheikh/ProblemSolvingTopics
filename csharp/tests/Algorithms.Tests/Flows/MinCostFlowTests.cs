using ProblemSolving.Algorithms.Flows;

namespace ProblemSolving.Algorithms.Tests.Flows;

public class MinCostFlowTests
{
    private static MinCostFlow Example()
    {
        var f = new MinCostFlow(4);
        f.AddEdge(0, 1, 2, 1);
        f.AddEdge(0, 2, 1, 2);
        f.AddEdge(1, 2, 1, 1);
        f.AddEdge(1, 3, 1, 3);
        f.AddEdge(2, 3, 2, 1);
        return f;
    }

    [Fact]
    public void SmallExampleAndLimit()
    {
        Assert.Equal((3L, 10L), Example().Solve(0, 3));
        Assert.Equal((1L, 3L), Example().Solve(0, 3, 1));
    }

    [Fact]
    public void MaximumFlowWithNoNegativeResidualCycle()
    {
        var random = new Random(11301);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var n = 2 + random.Next(9);
            var arcs = new List<(int U, int V, long Capacity, long Cost)>();
            for (var i = random.Next(25); i > 0; i--)
            {
                int u = random.Next(n), v = random.Next(n);
                long arcCost = u < v ? random.Next(16) - 5 : 5L * n + random.Next(11);
                arcs.Add((u, v, random.Next(5), arcCost));
            }
            var f = new MinCostFlow(n);
            var g = new FlowNetwork(n);
            var ids = arcs.Select(a =>
            {
                g.AddEdge(a.U, a.V, a.Capacity);
                return f.AddEdge(a.U, a.V, a.Capacity, a.Cost);
            }).ToList();
            var (flow, cost) = f.Solve(0, n - 1);
            Assert.Equal(Dinic.Run(g, 0, n - 1), flow);
            long recomputed = 0;
            var residual = new List<(int, int, long)>();
            for (var i = 0; i < arcs.Count; i++)
            {
                var used = f.Flow(ids[i]);
                Assert.InRange(used, 0, arcs[i].Capacity);
                recomputed += used * arcs[i].Cost;
                if (used < arcs[i].Capacity) residual.Add((arcs[i].U, arcs[i].V, arcs[i].Cost));
                if (used > 0) residual.Add((arcs[i].V, arcs[i].U, -arcs[i].Cost));
            }
            Assert.Equal(cost, recomputed);
            var distance = new long[n];
            var stable = false;
            for (var round = 0; round < n && !stable; round++)
            {
                stable = true;
                foreach (var (u, v, c) in residual)
                {
                    if (distance[u] + c >= distance[v]) continue;
                    distance[v] = distance[u] + c;
                    stable = false;
                }
            }
            Assert.True(stable, "the residual network has a negative cycle");
        }
    }

    [Fact]
    public void AssignmentMatchesEveryPermutation()
    {
        var random = new Random(11302);
        for (var iteration = 0; iteration < 200; iteration++)
        {
            var n = 1 + random.Next(6);
            var cost = Enumerable.Range(0, n).Select(_ => Enumerable.Range(0, n).Select(_ => (long)random.Next(41) - 20).ToArray()).ToArray();
            Assert.Equal(BruteAssignment(cost), MinCostFlow.Assignment(cost));
        }
    }

    internal static long BruteAssignment(long[][] cost)
    {
        var n = cost.Length;
        var best = long.MaxValue;
        void Search(int row, int used, long total)
        {
            if (row == n)
            {
                best = Math.Min(best, total);
                return;
            }
            for (var j = 0; j < cost[row].Length; j++)
            {
                if ((used >> j & 1) == 0) Search(row + 1, used | 1 << j, total + cost[row][j]);
            }
        }
        Search(0, 0, 0);
        return best;
    }
}
