package algorithms.coretechniques;

import algorithms.coretechniques.SweepLine.Interval;
import java.math.BigInteger;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Comparator;
import java.util.List;

public final class Greedy {

    public record Task(long duration, long deadline) {
    }

    public record Item(long weight, long value) {
    }

    private Greedy() {
    }

    public static int maxNonOverlapping(List<Interval> intervals) {
        List<Interval> sorted = new ArrayList<>(intervals);
        sorted.sort(Comparator.comparingLong(Interval::end));
        int count = 0;
        long freeFrom = Long.MIN_VALUE;
        for (Interval interval : sorted) {
            if (interval.start() < freeFrom) continue;
            count++;
            freeFrom = interval.end();
        }
        return count;
    }

    public static long tasksAndDeadlines(List<Task> tasks) {
        List<Task> sorted = new ArrayList<>(tasks);
        sorted.sort(Comparator.comparingLong(Task::duration));
        long time = 0;
        long reward = 0;
        for (Task task : sorted) {
            time += task.duration();
            reward += task.deadline() - time;
        }
        return reward;
    }

    public static long smallestUnreachableSum(long[] coins) {
        long[] sorted = coins.clone();
        Arrays.sort(sorted);
        long reachableBelow = 1;
        for (long coin : sorted) {
            if (coin <= 0) throw new IllegalArgumentException("coins must be positive");
            if (coin > reachableBelow) break;
            reachableBelow += coin;
        }
        return reachableBelow;
    }

    public static int minJumps(long[] maxJump) {
        int n = maxJump.length;
        if (n <= 1) return 0;
        long farthest = 0;
        long currentEnd = 0;
        int jumps = 0;
        for (int i = 0; i + 1 < n; i++) {
            if (i > farthest) return -1;
            farthest = Math.max(farthest, i + maxJump[i]);
            if (i != currentEnd) continue;
            jumps++;
            currentEnd = farthest;
            if (currentEnd >= n - 1) return jumps;
        }
        return -1;
    }

    public static int gasStationStart(long[] gas, long[] cost) {
        if (gas.length != cost.length) throw new IllegalArgumentException("gas and cost differ in size");
        long total = 0;
        long tank = 0;
        int start = 0;
        for (int i = 0; i < gas.length; i++) {
            long balance = gas[i] - cost[i];
            total += balance;
            tank += balance;
            if (tank < 0) {
                start = i + 1;
                tank = 0;
            }
        }
        return gas.length == 0 || total < 0 ? -1 : start;
    }

    public static double fractionalKnapsack(List<Item> items, long capacity) {
        for (Item item : items) {
            if (item.weight() <= 0 || item.value() < 0) throw new IllegalArgumentException("invalid item");
        }
        List<Item> sorted = new ArrayList<>(items);
        sorted.sort((a, b) -> BigInteger.valueOf(b.value()).multiply(BigInteger.valueOf(a.weight()))
                .compareTo(BigInteger.valueOf(a.value()).multiply(BigInteger.valueOf(b.weight()))));
        double total = 0;
        long left = capacity;
        for (Item item : sorted) {
            if (left <= 0) break;
            long taken = Math.min(left, item.weight());
            total += (double) item.value() * taken / item.weight();
            left -= taken;
        }
        return total;
    }

    public static long greedyCoinCount(long[] coins, long amount) {
        long[] sorted = coins.clone();
        Arrays.sort(sorted);
        long count = 0;
        for (int i = sorted.length - 1; i >= 0; i--) {
            if (sorted[i] <= 0) throw new IllegalArgumentException("coins must be positive");
            count += amount / sorted[i];
            amount %= sorted[i];
        }
        return amount == 0 ? count : -1;
    }
}
