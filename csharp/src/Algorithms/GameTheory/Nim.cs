namespace ProblemSolving.Algorithms.GameTheory;

public static class Nim
{
    /// <summary>XOR of the heap sizes; the player to move wins exactly when it is non-zero (Bouton).</summary>
    public static long NimSum(IEnumerable<long> heaps) => heaps.Aggregate(0L, (x, h) => x ^ h);

    public static bool FirstPlayerWins(IEnumerable<long> heaps) => NimSum(heaps) != 0;

    /// <summary>A winning move (heap index, new size) that makes the XOR zero, or null in a losing position.</summary>
    public static (int Heap, long NewSize)? WinningMove(IReadOnlyList<long> heaps)
    {
        var x = NimSum(heaps);
        if (x == 0) return null;
        for (var i = 0; i < heaps.Count; i++)
        {
            var target = heaps[i] ^ x;
            if (target < heaps[i]) return (i, target);
        }
        return null;
    }

    /// <summary>Staircase Nim (stair 1 is out of play): Nim on the even stairs, 1-based.</summary>
    public static bool StaircaseFirstPlayerWins(IReadOnlyList<long> stairs)
    {
        long x = 0;
        for (var i = 1; i < stairs.Count; i += 2) x ^= stairs[i];
        return x != 0;
    }
}
