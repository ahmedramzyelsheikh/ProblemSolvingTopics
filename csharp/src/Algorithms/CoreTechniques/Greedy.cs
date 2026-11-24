namespace ProblemSolving.Algorithms.CoreTechniques;

public readonly record struct TaskItem(long Duration, long Deadline);

public readonly record struct KnapsackItem(long Weight, long Value);

public static class Greedy
{
    public static int MaxNonOverlapping(IEnumerable<Interval> intervals)
    {
        var count = 0;
        var freeFrom = long.MinValue;
        foreach (var interval in intervals.OrderBy(i => i.End))
        {
            if (interval.Start < freeFrom) continue;
            count++;
            freeFrom = interval.End;
        }
        return count;
    }

    public static long TasksAndDeadlines(IEnumerable<TaskItem> tasks)
    {
        long time = 0, reward = 0;
        foreach (var task in tasks.OrderBy(t => t.Duration))
        {
            time += task.Duration;
            reward += task.Deadline - time;
        }
        return reward;
    }

    public static long SmallestUnreachableSum(IEnumerable<long> coins)
    {
        long reachableBelow = 1;
        foreach (var coin in coins.Order())
        {
            if (coin <= 0) throw new ArgumentException("Coins must be positive.", nameof(coins));
            if (coin > reachableBelow) break;
            reachableBelow += coin;
        }
        return reachableBelow;
    }

    public static int MinJumps(IReadOnlyList<long> maxJump)
    {
        var n = maxJump.Count;
        if (n <= 1) return 0;
        long farthest = 0, currentEnd = 0;
        var jumps = 0;
        for (var i = 0; i + 1 < n; i++)
        {
            if (i > farthest) return -1;
            farthest = Math.Max(farthest, i + maxJump[i]);
            if (i != currentEnd) continue;
            jumps++;
            currentEnd = farthest;
            if (currentEnd >= n - 1) return jumps;
        }
        return -1;
    }

    public static int GasStationStart(IReadOnlyList<long> gas, IReadOnlyList<long> cost)
    {
        if (gas.Count != cost.Count) throw new ArgumentException("Gas and cost differ in size.", nameof(cost));
        long total = 0, tank = 0;
        var start = 0;
        for (var i = 0; i < gas.Count; i++)
        {
            var balance = gas[i] - cost[i];
            total += balance;
            tank += balance;
            if (tank < 0)
            {
                start = i + 1;
                tank = 0;
            }
        }
        return gas.Count == 0 || total < 0 ? -1 : start;
    }

    public static double FractionalKnapsack(IEnumerable<KnapsackItem> items, long capacity)
    {
        var list = items.ToList();
        if (list.Any(i => i.Weight <= 0 || i.Value < 0)) throw new ArgumentException("Invalid item.", nameof(items));
        list.Sort((a, b) => ((Int128)b.Value * a.Weight).CompareTo((Int128)a.Value * b.Weight));
        double total = 0;
        var left = capacity;
        foreach (var item in list)
        {
            if (left <= 0) break;
            var taken = Math.Min(left, item.Weight);
            total += (double)item.Value * taken / item.Weight;
            left -= taken;
        }
        return total;
    }

    public static long GreedyCoinCount(IEnumerable<long> coins, long amount)
    {
        long count = 0;
        foreach (var coin in coins.OrderDescending())
        {
            if (coin <= 0) throw new ArgumentException("Coins must be positive.", nameof(coins));
            count += amount / coin;
            amount %= coin;
        }
        return amount == 0 ? count : -1;
    }
}
