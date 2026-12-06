using ProblemSolving.Algorithms.Flows;

namespace ProblemSolving.Algorithms.Tests.Flows;

internal static class FlowTestHelpers
{
    public static List<(int U, int V, long C)> RandomEdges(Random random, int n, int m, int maxCapacity = 5) =>
        Enumerable.Range(0, m).Select(_ => (random.Next(n), random.Next(n), (long)random.Next(maxCapacity + 1))).ToList();

    /// <summary>Max-flow min-cut: the cheapest set S with source ∈ S and sink ∉ S.</summary>
    public static long BruteMinCut(int n, List<(int U, int V, long C)> edges, int source, int sink)
    {
        var best = long.MaxValue;
        for (var mask = 0; mask < 1 << n; mask++)
        {
            if ((mask >> source & 1) == 0 || (mask >> sink & 1) == 1) continue;
            long cut = 0;
            foreach (var (u, v, c) in edges)
            {
                if ((mask >> u & 1) == 1 && (mask >> v & 1) == 0) cut += c;
            }
            best = Math.Min(best, cut);
        }
        return best;
    }

    public static void CheckValidFlow(FlowNetwork g, int source, int sink, long value)
    {
        var balance = new long[g.Size];
        for (var id = 0; id < g.EdgeCount; id += 2)
        {
            Assert.InRange(g.Flow(id), 0, g.Capacity(id));
            balance[g.From(id)] -= g.Flow(id);
            balance[g.To(id)] += g.Flow(id);
        }
        for (var v = 0; v < g.Size; v++)
        {
            var expected = v == source ? -value : v == sink ? value : 0;
            Assert.Equal(expected, balance[v]);
        }
    }
}
