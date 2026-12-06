using ProblemSolving.Algorithms.Flows;

namespace ProblemSolving.Algorithms.Tests.Flows;

public class FlowWithDemandsTests
{
    private sealed record BruteResult(bool Feasible, long Minimum, long Maximum);

    private static BruteResult Brute(int n, List<(int From, int To, long Low, long High)> edges, int source, int sink)
    {
        var feasible = false;
        long minimum = long.MaxValue, maximum = long.MinValue;
        var value = new long[edges.Count];
        void Search(int i)
        {
            if (i == edges.Count)
            {
                var balance = new long[n];
                for (var k = 0; k < edges.Count; k++)
                {
                    balance[edges[k].From] -= value[k];
                    balance[edges[k].To] += value[k];
                }
                for (var v = 0; v < n; v++)
                {
                    if (v != source && v != sink && balance[v] != 0) return;
                }
                var flow = sink >= 0 ? balance[sink] : 0;
                if (source >= 0 && (balance[source] != -flow || flow < 0)) return;
                feasible = true;
                minimum = Math.Min(minimum, flow);
                maximum = Math.Max(maximum, flow);
                return;
            }
            for (var x = edges[i].Low; x <= edges[i].High; x++)
            {
                value[i] = x;
                Search(i + 1);
            }
        }
        Search(0);
        return new BruteResult(feasible, minimum, maximum);
    }

    private static void CheckFlows(FlowWithDemands f, int n, List<(int From, int To, long Low, long High)> edges, int source, int sink, long value)
    {
        var balance = new long[n];
        for (var k = 0; k < edges.Count; k++)
        {
            var x = f.Flow(k);
            Assert.InRange(x, edges[k].Low, edges[k].High);
            balance[edges[k].From] -= x;
            balance[edges[k].To] += x;
        }
        for (var v = 0; v < n; v++)
        {
            var expected = v == sink ? value : v == source ? -value : 0;
            Assert.Equal(expected, balance[v]);
        }
    }

    [Fact]
    public void MatchesBruteForce()
    {
        var random = new Random(11601);
        var feasibleSeen = 0;
        for (var iteration = 0; iteration < 400; iteration++)
        {
            var n = 2 + random.Next(3);
            var edges = Enumerable.Range(0, random.Next(6)).Select(_ =>
            {
                long low = random.Next(3);
                return (random.Next(n), random.Next(n), low, low + random.Next(3));
            }).ToList();
            FlowWithDemands Make()
            {
                var f = new FlowWithDemands(n);
                foreach (var (from, to, low, high) in edges) f.AddEdge(from, to, low, high);
                return f;
            }

            var circulation = Make();
            var c = Brute(n, edges, -1, -1);
            Assert.Equal(c.Feasible, circulation.FeasibleCirculation());
            if (c.Feasible) CheckFlows(circulation, n, edges, -1, -1, 0);

            var st = Brute(n, edges, 0, n - 1);
            var maximum = Make();
            var best = maximum.MaxFlow(0, n - 1);
            var minimum = Make();
            var least = minimum.MinFlow(0, n - 1);
            Assert.Equal(st.Feasible, best.HasValue);
            Assert.Equal(st.Feasible, least.HasValue);
            if (!st.Feasible) continue;
            feasibleSeen++;
            Assert.Equal(st.Maximum, best);
            Assert.Equal(st.Minimum, least);
            CheckFlows(maximum, n, edges, 0, n - 1, best!.Value);
            CheckFlows(minimum, n, edges, 0, n - 1, least!.Value);
        }
        Assert.True(feasibleSeen > 50);
    }
}
