namespace ProblemSolving.Algorithms.GraphAlgorithms;

public sealed class TwoSat
{
    private readonly int _n;
    private readonly List<int>[] _implications;

    public TwoSat(int variables)
    {
        _n = variables;
        _implications = new List<int>[2 * variables];
        for (var i = 0; i < _implications.Length; i++) _implications[i] = [];
    }

    public void AddClause(int a, bool aValue, int b, bool bValue)
    {
        Check(a);
        Check(b);
        _implications[Literal(a, !aValue)].Add(Literal(b, bValue));
        _implications[Literal(b, !bValue)].Add(Literal(a, aValue));
    }

    public void Force(int a, bool value) => AddClause(a, value, a, value);

    public void AddImplication(int a, bool aValue, int b, bool bValue) => AddClause(a, !aValue, b, bValue);

    public void AddEqual(int a, int b)
    {
        AddImplication(a, true, b, true);
        AddImplication(b, true, a, true);
    }

    public void AddDifferent(int a, int b)
    {
        AddClause(a, true, b, true);
        AddClause(a, false, b, false);
    }

    public bool[]? Solve()
    {
        var scc = StronglyConnectedComponents.Tarjan(_implications);
        var value = new bool[_n];
        for (var a = 0; a < _n; a++)
        {
            var t = scc.Component[Literal(a, true)];
            var f = scc.Component[Literal(a, false)];
            if (t == f) return null;
            value[a] = t > f;
        }
        return value;
    }

    private static int Literal(int a, bool value) => 2 * a + (value ? 0 : 1);

    private void Check(int a)
    {
        if (a < 0 || a >= _n) throw new ArgumentOutOfRangeException(nameof(a), "Variable out of range.");
    }
}
