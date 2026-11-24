namespace ProblemSolving.Algorithms.CoreTechniques;

public static class TwoPointers
{
    public static (int I, int J)? PairWithSum(IReadOnlyList<long> sorted, long target)
    {
        int i = 0, j = sorted.Count - 1;
        while (i < j)
        {
            var sum = sorted[i] + sorted[j];
            if (sum == target) return (i, j);
            if (sum < target) i++;
            else j--;
        }
        return null;
    }

    public static long CountPairsWithSumAtMost(IReadOnlyList<long> sorted, long limit)
    {
        long count = 0;
        int i = 0, j = sorted.Count - 1;
        while (i < j)
        {
            if (sorted[i] + sorted[j] <= limit)
            {
                count += j - i;
                i++;
            }
            else
            {
                j--;
            }
        }
        return count;
    }

    public static long CountSubarraysWithSumPositive(IReadOnlyList<long> positive, long target)
    {
        long count = 0, sum = 0;
        var left = 0;
        for (var right = 0; right < positive.Count; right++)
        {
            sum += positive[right];
            while (sum > target && left <= right) sum -= positive[left++];
            if (sum == target && left <= right) count++;
        }
        return count;
    }

    public static List<(long A, long B, long C)> ThreeSum(IEnumerable<long> values, long target)
    {
        var a = values.Order().ToArray();
        var result = new List<(long, long, long)>();
        for (var i = 0; i + 2 < a.Length; i++)
        {
            if (i > 0 && a[i] == a[i - 1]) continue;
            int j = i + 1, k = a.Length - 1;
            while (j < k)
            {
                var sum = a[i] + a[j] + a[k];
                if (sum < target)
                {
                    j++;
                }
                else if (sum > target)
                {
                    k--;
                }
                else
                {
                    result.Add((a[i], a[j], a[k]));
                    var leftValue = a[j];
                    var rightValue = a[k];
                    while (j < k && a[j] == leftValue) j++;
                    while (j < k && a[k] == rightValue) k--;
                }
            }
        }
        return result;
    }

    public static int DedupeSorted(long[] sorted)
    {
        if (sorted.Length == 0) return 0;
        var slow = 1;
        for (var fast = 1; fast < sorted.Length; fast++)
        {
            if (sorted[fast] != sorted[slow - 1]) sorted[slow++] = sorted[fast];
        }
        return slow;
    }
}
