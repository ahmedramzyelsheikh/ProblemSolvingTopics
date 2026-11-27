using ProblemSolving.Algorithms.AdvancedTrees;

namespace ProblemSolving.Algorithms.Tests.AdvancedTrees;

public class ImplicitTreapTests
{
    [Fact]
    public void SequenceEditsMatchAList()
    {
        var small = new ImplicitTreap();
        for (var i = 0; i < 5; i++) small.Insert(i, i + 1);
        small.Reverse(1, 4);
        Assert.Equal([1L, 4, 3, 2, 5], small.ToList());
        small.Add(0, 2, 10);
        Assert.Equal(35, small.Sum(0, 5));
        small.RemoveAt(2);
        Assert.Equal([11L, 14, 2, 5], small.ToList());
        Assert.Throws<ArgumentOutOfRangeException>(() => small.Sum(3, 3));
        var random = new Random(814);
        for (var iteration = 0; iteration < 60; iteration++)
        {
            var treap = new ImplicitTreap(random.Next());
            var plain = new List<long>();
            for (var step = 0; step < 300; step++)
            {
                var op = random.Next(6);
                var n = plain.Count;
                if (op == 0 || n == 0)
                {
                    var pos = random.Next(n + 1);
                    long value = random.Next(100) - 50;
                    treap.Insert(pos, value);
                    plain.Insert(pos, value);
                    continue;
                }
                var l = random.Next(n);
                var r = l + 1 + random.Next(n - l);
                switch (op)
                {
                    case 1:
                        treap.RemoveAt(l);
                        plain.RemoveAt(l);
                        break;
                    case 2:
                        treap.Reverse(l, r);
                        plain.Reverse(l, r - l);
                        break;
                    case 3:
                        long d = random.Next(21) - 10;
                        treap.Add(l, r, d);
                        for (var i = l; i < r; i++) plain[i] += d;
                        break;
                    case 4:
                        Assert.Equal(plain.Skip(l).Take(r - l).Sum(), treap.Sum(l, r));
                        break;
                    default:
                        Assert.Equal(plain[l], treap.Get(l));
                        break;
                }
                Assert.Equal(plain.Count, treap.Count);
            }
            Assert.Equal(plain, treap.ToList());
        }
    }
}
