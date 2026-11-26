namespace ProblemSolving.Algorithms.Graphs;

public sealed record BipartiteResult(bool IsBipartite, int[] Colour, List<int> OddCycle);

public static class Bipartite
{
    public static BipartiteResult Check(IReadOnlyList<List<int>> undirected)
    {
        var n = undirected.Count;
        var colour = Enumerable.Repeat(-1, n).ToArray();
        var parent = Enumerable.Repeat(-1, n).ToArray();
        for (var s = 0; s < n; s++)
        {
            if (colour[s] != -1) continue;
            colour[s] = 0;
            var pending = new Queue<int>();
            pending.Enqueue(s);
            while (pending.Count > 0)
            {
                var u = pending.Dequeue();
                foreach (var v in undirected[u])
                {
                    if (colour[v] == -1)
                    {
                        colour[v] = 1 - colour[u];
                        parent[v] = u;
                        pending.Enqueue(v);
                        continue;
                    }
                    if (colour[v] != colour[u]) continue;
                    var left = new List<int> { u };
                    var right = new List<int> { v };
                    int a = u, b = v;
                    while (a != b)
                    {
                        a = parent[a];
                        b = parent[b];
                        left.Add(a);
                        right.Add(b);
                    }
                    right.RemoveAt(right.Count - 1);
                    right.Reverse();
                    left.AddRange(right);
                    left.Reverse();
                    return new BipartiteResult(false, colour, left);
                }
            }
        }
        return new BipartiteResult(true, colour, []);
    }
}
