namespace ProblemSolving.Algorithms.AdvancedTechniques;

public static class Interactive
{
    /// <summary>Guess a hidden number in [1, n]; ask(x) is −1 if it is smaller than x, 0 if x, 1 if larger.</summary>
    public static long GuessNumber(long n, Func<long, int> ask)
    {
        long low = 1, high = n;
        while (true)
        {
            var mid = low + (high - low) / 2;
            var answer = ask(mid);
            if (answer == 0) return mid;
            if (answer < 0) high = mid - 1;
            else low = mid + 1;
        }
    }

    /// <summary>A local minimum (1-based) of a hidden permutation with a[0] = a[n + 1] = ∞, about 2·log₂ n questions.</summary>
    public static int FindLocalMinimum(int n, Func<int, int> value)
    {
        int low = 1, high = n;
        while (low < high)
        {
            var mid = (low + high) / 2;
            if (value(mid) < value(mid + 1)) high = mid;
            else low = mid + 1;
        }
        return low;
    }

    /// <summary>Indices of the minimum and maximum with ⌈3n/2⌉ − 2 comparisons less(i, j) = "a[i] &lt; a[j]".</summary>
    public static (int Min, int Max) MinAndMax(int n, Func<int, int, bool> less)
    {
        if (n == 1) return (0, 0);
        int lowest, highest, start;
        if (n % 2 == 0)
        {
            (lowest, highest) = less(0, 1) ? (0, 1) : (1, 0);
            start = 2;
        }
        else
        {
            lowest = highest = 0;
            start = 1;
        }
        for (var i = start; i + 1 < n; i += 2)
        {
            int small = i, large = i + 1;
            if (less(large, small)) (small, large) = (large, small);
            if (less(small, lowest)) lowest = small;
            if (less(highest, large)) highest = large;
        }
        return (lowest, highest);
    }
}
