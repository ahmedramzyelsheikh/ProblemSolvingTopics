namespace ProblemSolving.Algorithms.DynamicProgramming;

public static class DigitDp
{
    public static long CountNoAdjacentEqual(long lo, long hi) => lo > hi ? 0 : CountNoAdjacentEqualUpTo(hi) - CountNoAdjacentEqualUpTo(lo - 1);

    public static long CountNoAdjacentEqualUpTo(long x)
    {
        if (x < 0) return 0;
        var digits = Digits(x);
        var memo = new long[digits.Length + 1, 11];
        for (var i = 0; i <= digits.Length; i++)
            for (var j = 0; j < 11; j++) memo[i, j] = -1;
        long Go(int pos, int last, bool tight, bool started)
        {
            if (pos == digits.Length) return 1;
            var key = started ? last : 10;
            if (!tight && memo[pos, key] >= 0) return memo[pos, key];
            long total = 0;
            var limit = tight ? digits[pos] : 9;
            for (var d = 0; d <= limit; d++)
            {
                if (started && d == last) continue;
                var nowStarted = started || d != 0;
                total += Go(pos + 1, nowStarted ? d : -1, tight && d == limit, nowStarted);
            }
            if (!tight) memo[pos, key] = total;
            return total;
        }
        return Go(0, -1, true, false);
    }

    public static long CountDigitSum(long n, int target)
    {
        if (n < 0 || target < 0) return 0;
        var digits = Digits(n);
        if (target > 9 * digits.Length) return 0;
        var memo = new long[digits.Length + 1, target + 1];
        for (var i = 0; i <= digits.Length; i++)
            for (var j = 0; j <= target; j++) memo[i, j] = -1;
        long Go(int pos, int left, bool tight)
        {
            if (left < 0) return 0;
            if (pos == digits.Length) return left == 0 ? 1 : 0;
            if (!tight && memo[pos, left] >= 0) return memo[pos, left];
            long total = 0;
            var limit = tight ? digits[pos] : 9;
            for (var d = 0; d <= limit; d++) total += Go(pos + 1, left - d, tight && d == limit);
            if (!tight) memo[pos, left] = total;
            return total;
        }
        return Go(0, target, true);
    }

    public static long TotalDigitSum(long n)
    {
        if (n < 0) return 0;
        long total = 0;
        var length = Digits(n).Length;
        for (var s = 1; s <= 9 * length; s++) total += s * CountDigitSum(n, s);
        return total;
    }

    private static int[] Digits(long x) => x.ToString().Select(ch => ch - '0').ToArray();
}
