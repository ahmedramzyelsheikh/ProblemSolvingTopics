using ProblemSolving.Algorithms.GraphAlgorithms;

namespace ProblemSolving.Algorithms.Tests.GraphAlgorithms;

public class TwoSatTests
{
    [Fact]
    public void SolvesExactlyWhenSatisfiable()
    {
        var simple = new TwoSat(2);
        simple.AddClause(0, true, 1, true);
        simple.Force(0, false);
        Assert.Equal([false, true], simple.Solve()!);
        var impossible = new TwoSat(1);
        impossible.Force(0, true);
        impossible.Force(0, false);
        Assert.Null(impossible.Solve());
        var relations = new TwoSat(3);
        relations.AddEqual(0, 1);
        relations.AddDifferent(1, 2);
        relations.Force(2, true);
        Assert.Equal([false, false, true], relations.Solve()!);
        Assert.Throws<ArgumentOutOfRangeException>(() => relations.Force(3, true));
        var random = new Random(612);
        for (var iteration = 0; iteration < 400; iteration++)
        {
            var n = 1 + random.Next(8);
            var clauses = Enumerable.Range(0, random.Next(20))
                .Select(_ => (A: random.Next(n), VA: random.Next(2) == 1, B: random.Next(n), VB: random.Next(2) == 1)).ToList();
            var sat = new TwoSat(n);
            foreach (var c in clauses) sat.AddClause(c.A, c.VA, c.B, c.VB);
            bool Satisfied(bool[] x) => clauses.All(c => x[c.A] == c.VA || x[c.B] == c.VB);
            var exists = Enumerable.Range(0, 1 << n).Any(mask => Satisfied(Enumerable.Range(0, n).Select(i => (mask >> i & 1) == 1).ToArray()));
            var answer = sat.Solve();
            Assert.Equal(exists, answer is not null);
            if (answer is not null) Assert.True(Satisfied(answer));
        }
    }
}
