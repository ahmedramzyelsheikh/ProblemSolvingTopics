using ProblemSolving.Algorithms.CoreTechniques;

namespace ProblemSolving.Algorithms.Tests.CoreTechniques;

public class GreedyTests
{
    private static IEnumerable<int[]> Permutations(int n)
    {
        var order = Enumerable.Range(0, n).ToArray();
        while (true)
        {
            yield return (int[])order.Clone();
            var i = n - 2;
            while (i >= 0 && order[i] >= order[i + 1]) i--;
            if (i < 0) yield break;
            var j = n - 1;
            while (order[j] <= order[i]) j--;
            (order[i], order[j]) = (order[j], order[i]);
            Array.Reverse(order, i + 1, n - i - 1);
        }
    }

    [Fact]
    public void ActivitySelectionPicksTheMostNonOverlappingIntervals()
    {
        Assert.Equal(2, Greedy.MaxNonOverlapping([new(3, 5), new(4, 9), new(5, 8)]));
        Assert.Equal(0, Greedy.MaxNonOverlapping([]));
        var random = new Random(31);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var intervals = Enumerable.Range(0, random.Next(9)).Select(_ =>
            {
                long start = random.Next(15);
                return new Interval(start, start + random.Next(1, 6));
            }).ToList();
            var best = 0;
            for (var mask = 0; mask < 1 << intervals.Count; mask++)
            {
                var chosen = intervals.Where((_, k) => (mask >> k & 1) == 1).OrderBy(i => i.Start).ToList();
                if (chosen.Zip(chosen.Skip(1)).All(p => p.First.End <= p.Second.Start)) best = Math.Max(best, chosen.Count);
            }
            Assert.Equal(best, Greedy.MaxNonOverlapping(intervals));
        }
    }

    [Fact]
    public void TasksAndDeadlinesShortestFirst()
    {
        Assert.Equal(2, Greedy.TasksAndDeadlines([new(6, 10), new(8, 15), new(5, 12)]));
        var random = new Random(32);
        for (var iteration = 0; iteration < 200; iteration++)
        {
            var tasks = Enumerable.Range(0, random.Next(1, 7)).Select(_ => new TaskItem(random.Next(1, 11), random.Next(30))).ToArray();
            var best = long.MinValue;
            foreach (var order in Permutations(tasks.Length))
            {
                long time = 0, reward = 0;
                foreach (var k in order)
                {
                    time += tasks[k].Duration;
                    reward += tasks[k].Deadline - time;
                }
                best = Math.Max(best, reward);
            }
            Assert.Equal(best, Greedy.TasksAndDeadlines(tasks));
        }
    }

    [Fact]
    public void SmallestUnreachableSum()
    {
        Assert.Equal(6, Greedy.SmallestUnreachableSum([2, 9, 1, 2, 7]));
        Assert.Equal(1, Greedy.SmallestUnreachableSum([]));
        var random = new Random(33);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var coins = Enumerable.Range(0, random.Next(9)).Select(_ => (long)random.Next(1, 13)).ToArray();
            var possible = new bool[200];
            for (var mask = 0; mask < 1 << coins.Length; mask++)
                possible[coins.Where((_, k) => (mask >> k & 1) == 1).Sum()] = true;
            var expected = 1;
            while (possible[expected]) expected++;
            Assert.Equal(expected, Greedy.SmallestUnreachableSum(coins));
        }
    }

    [Fact]
    public void MinimumJumpsToTheLastIndex()
    {
        Assert.Equal(2, Greedy.MinJumps([2, 3, 1, 1, 4]));
        Assert.Equal(-1, Greedy.MinJumps([3, 2, 1, 0, 4]));
        Assert.Equal(0, Greedy.MinJumps([0]));
        var random = new Random(34);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var a = Enumerable.Range(0, random.Next(1, 13)).Select(_ => (long)random.Next(4)).ToArray();
            var distance = Enumerable.Repeat(-1, a.Length).ToArray();
            var queue = new Queue<int>();
            distance[0] = 0;
            queue.Enqueue(0);
            while (queue.Count > 0)
            {
                var i = queue.Dequeue();
                for (var j = i + 1; j <= Math.Min(a.Length - 1, i + a[i]); j++)
                {
                    if (distance[j] >= 0) continue;
                    distance[j] = distance[i] + 1;
                    queue.Enqueue(j);
                }
            }
            Assert.Equal(distance[^1], Greedy.MinJumps(a));
        }
    }

    [Fact]
    public void GasStationStart()
    {
        Assert.Equal(3, Greedy.GasStationStart([1, 2, 3, 4, 5], [3, 4, 5, 1, 2]));
        Assert.Equal(-1, Greedy.GasStationStart([2, 3, 4], [3, 4, 3]));
        var random = new Random(35);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var n = random.Next(1, 9);
            var gas = Enumerable.Range(0, n).Select(_ => (long)random.Next(6)).ToArray();
            var cost = Enumerable.Range(0, n).Select(_ => (long)random.Next(6)).ToArray();
            bool Works(int start)
            {
                long tank = 0;
                for (var step = 0; step < n; step++)
                {
                    var k = (start + step) % n;
                    tank += gas[k] - cost[k];
                    if (tank < 0) return false;
                }
                return true;
            }
            var exists = Enumerable.Range(0, n).Any(Works);
            var actual = Greedy.GasStationStart(gas, cost);
            Assert.Equal(exists, actual >= 0);
            if (actual >= 0) Assert.True(Works(actual));
        }
    }

    [Fact]
    public void FractionalKnapsackTakesItemsByValueDensity()
    {
        Assert.Equal(240.0, Greedy.FractionalKnapsack([new(10, 60), new(20, 100), new(30, 120)], 50), 1e-9);
        Assert.Equal(0.0, Greedy.FractionalKnapsack([new(5, 10)], 0), 1e-9);
        var random = new Random(36);
        for (var iteration = 0; iteration < 200; iteration++)
        {
            var items = Enumerable.Range(0, random.Next(1, 7)).Select(_ => new KnapsackItem(random.Next(1, 11), random.Next(50))).ToArray();
            long capacity = random.Next(40);
            var best = 0.0;
            foreach (var order in Permutations(items.Length))
            {
                var total = 0.0;
                var left = capacity;
                foreach (var k in order)
                {
                    var taken = Math.Min(left, items[k].Weight);
                    total += (double)items[k].Value * taken / items[k].Weight;
                    left -= taken;
                }
                best = Math.Max(best, total);
            }
            Assert.Equal(best, Greedy.FractionalKnapsack(items, capacity), 1e-9);
        }
    }

    [Fact]
    public void GreedyCoinChangeIsOptimalOnlyForCanonicalSystems()
    {
        static long Fewest(long[] coins, long amount)
        {
            var best = Enumerable.Repeat(-1L, (int)amount + 1).ToArray();
            best[0] = 0;
            for (var v = 1; v <= amount; v++)
                foreach (var c in coins)
                    if (c <= v && best[v - c] >= 0 && (best[v] < 0 || best[v - c] + 1 < best[v]))
                        best[v] = best[v - c] + 1;
            return best[amount];
        }
        long[] canonical = [1, 5, 10, 25];
        for (long amount = 0; amount <= 300; amount++)
            Assert.Equal(Fewest(canonical, amount), Greedy.GreedyCoinCount(canonical, amount));
        Assert.Equal(3, Greedy.GreedyCoinCount([1, 3, 4], 6));
        Assert.Equal(2, Fewest([1, 3, 4], 6));
        Assert.Equal(-1, Greedy.GreedyCoinCount([4, 7], 10));
    }
}
