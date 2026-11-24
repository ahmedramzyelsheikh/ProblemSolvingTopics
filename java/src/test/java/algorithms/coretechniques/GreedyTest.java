package algorithms.coretechniques;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertTrue;

import algorithms.coretechniques.Greedy.Item;
import algorithms.coretechniques.Greedy.Task;
import algorithms.coretechniques.SweepLine.Interval;
import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Comparator;
import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class GreedyTest {

    private static List<int[]> permutations(int n) {
        List<int[]> result = new ArrayList<>();
        int[] order = new int[n];
        for (int i = 0; i < n; i++) order[i] = i;
        while (true) {
            result.add(order.clone());
            int i = n - 2;
            while (i >= 0 && order[i] >= order[i + 1]) i--;
            if (i < 0) return result;
            int j = n - 1;
            while (order[j] <= order[i]) j--;
            int t = order[i];
            order[i] = order[j];
            order[j] = t;
            for (int l = i + 1, r = n - 1; l < r; l++, r--) {
                t = order[l];
                order[l] = order[r];
                order[r] = t;
            }
        }
    }

    @Test
    void activitySelectionPicksTheMostNonOverlappingIntervals() {
        assertEquals(2, Greedy.maxNonOverlapping(List.of(new Interval(3, 5), new Interval(4, 9), new Interval(5, 8))));
        assertEquals(0, Greedy.maxNonOverlapping(List.of()));
        Random random = new Random(31);
        for (int iteration = 0; iteration < 300; iteration++) {
            List<Interval> intervals = new ArrayList<>();
            for (int k = random.nextInt(9); k > 0; k--) {
                long start = random.nextInt(15);
                intervals.add(new Interval(start, start + 1 + random.nextInt(5)));
            }
            int best = 0;
            for (int mask = 0; mask < 1 << intervals.size(); mask++) {
                List<Interval> chosen = new ArrayList<>();
                for (int k = 0; k < intervals.size(); k++) if ((mask >> k & 1) == 1) chosen.add(intervals.get(k));
                chosen.sort(Comparator.comparingLong(Interval::start));
                boolean ok = true;
                for (int k = 1; k < chosen.size(); k++) ok &= chosen.get(k - 1).end() <= chosen.get(k).start();
                if (ok) best = Math.max(best, chosen.size());
            }
            assertEquals(best, Greedy.maxNonOverlapping(intervals));
        }
    }

    @Test
    void tasksAndDeadlinesShortestFirst() {
        assertEquals(2, Greedy.tasksAndDeadlines(List.of(new Task(6, 10), new Task(8, 15), new Task(5, 12))));
        Random random = new Random(32);
        for (int iteration = 0; iteration < 200; iteration++) {
            List<Task> tasks = new ArrayList<>();
            for (int k = 1 + random.nextInt(6); k > 0; k--) tasks.add(new Task(1 + random.nextInt(10), random.nextInt(30)));
            long best = Long.MIN_VALUE;
            for (int[] order : permutations(tasks.size())) {
                long time = 0;
                long reward = 0;
                for (int k : order) {
                    time += tasks.get(k).duration();
                    reward += tasks.get(k).deadline() - time;
                }
                best = Math.max(best, reward);
            }
            assertEquals(best, Greedy.tasksAndDeadlines(tasks));
        }
    }

    @Test
    void smallestUnreachableSum() {
        assertEquals(6, Greedy.smallestUnreachableSum(new long[] {2, 9, 1, 2, 7}));
        assertEquals(1, Greedy.smallestUnreachableSum(new long[0]));
        Random random = new Random(33);
        for (int iteration = 0; iteration < 300; iteration++) {
            long[] coins = new long[random.nextInt(9)];
            for (int i = 0; i < coins.length; i++) coins[i] = 1 + random.nextInt(12);
            boolean[] possible = new boolean[200];
            for (int mask = 0; mask < 1 << coins.length; mask++) {
                int sum = 0;
                for (int k = 0; k < coins.length; k++) if ((mask >> k & 1) == 1) sum += (int) coins[k];
                possible[sum] = true;
            }
            int expected = 1;
            while (possible[expected]) expected++;
            assertEquals(expected, Greedy.smallestUnreachableSum(coins));
        }
    }

    @Test
    void minimumJumpsToTheLastIndex() {
        assertEquals(2, Greedy.minJumps(new long[] {2, 3, 1, 1, 4}));
        assertEquals(-1, Greedy.minJumps(new long[] {3, 2, 1, 0, 4}));
        assertEquals(0, Greedy.minJumps(new long[] {0}));
        Random random = new Random(34);
        for (int iteration = 0; iteration < 300; iteration++) {
            long[] a = new long[1 + random.nextInt(12)];
            for (int i = 0; i < a.length; i++) a[i] = random.nextInt(4);
            int[] distance = new int[a.length];
            Arrays.fill(distance, -1);
            ArrayDeque<Integer> queue = new ArrayDeque<>();
            distance[0] = 0;
            queue.add(0);
            while (!queue.isEmpty()) {
                int i = queue.poll();
                for (int j = i + 1; j <= Math.min(a.length - 1, i + a[i]); j++) {
                    if (distance[j] >= 0) continue;
                    distance[j] = distance[i] + 1;
                    queue.add(j);
                }
            }
            assertEquals(distance[a.length - 1], Greedy.minJumps(a));
        }
    }

    private static boolean works(long[] gas, long[] cost, int start) {
        long tank = 0;
        for (int step = 0; step < gas.length; step++) {
            int k = (start + step) % gas.length;
            tank += gas[k] - cost[k];
            if (tank < 0) return false;
        }
        return true;
    }

    @Test
    void gasStationStart() {
        assertEquals(3, Greedy.gasStationStart(new long[] {1, 2, 3, 4, 5}, new long[] {3, 4, 5, 1, 2}));
        assertEquals(-1, Greedy.gasStationStart(new long[] {2, 3, 4}, new long[] {3, 4, 3}));
        Random random = new Random(35);
        for (int iteration = 0; iteration < 300; iteration++) {
            int n = 1 + random.nextInt(8);
            long[] gas = new long[n];
            long[] cost = new long[n];
            for (int k = 0; k < n; k++) {
                gas[k] = random.nextInt(6);
                cost[k] = random.nextInt(6);
            }
            boolean exists = false;
            for (int s = 0; s < n; s++) exists |= works(gas, cost, s);
            int actual = Greedy.gasStationStart(gas, cost);
            assertEquals(exists, actual >= 0);
            if (actual >= 0) assertTrue(works(gas, cost, actual));
        }
    }

    @Test
    void fractionalKnapsackTakesItemsByValueDensity() {
        assertEquals(240.0, Greedy.fractionalKnapsack(List.of(new Item(10, 60), new Item(20, 100), new Item(30, 120)), 50), 1e-9);
        assertEquals(0.0, Greedy.fractionalKnapsack(List.of(new Item(5, 10)), 0), 1e-9);
        Random random = new Random(36);
        for (int iteration = 0; iteration < 200; iteration++) {
            List<Item> items = new ArrayList<>();
            for (int k = 1 + random.nextInt(6); k > 0; k--) items.add(new Item(1 + random.nextInt(10), random.nextInt(50)));
            long capacity = random.nextInt(40);
            double best = 0;
            for (int[] order : permutations(items.size())) {
                double total = 0;
                long left = capacity;
                for (int k : order) {
                    long taken = Math.min(left, items.get(k).weight());
                    total += (double) items.get(k).value() * taken / items.get(k).weight();
                    left -= taken;
                }
                best = Math.max(best, total);
            }
            assertEquals(best, Greedy.fractionalKnapsack(items, capacity), 1e-9);
        }
    }

    private static long fewest(long[] coins, int amount) {
        long[] best = new long[amount + 1];
        Arrays.fill(best, -1);
        best[0] = 0;
        for (int v = 1; v <= amount; v++)
            for (long c : coins)
                if (c <= v && best[v - (int) c] >= 0 && (best[v] < 0 || best[v - (int) c] + 1 < best[v])) best[v] = best[v - (int) c] + 1;
        return best[amount];
    }

    @Test
    void greedyCoinChangeIsOptimalOnlyForCanonicalSystems() {
        long[] canonical = {1, 5, 10, 25};
        for (int amount = 0; amount <= 300; amount++) assertEquals(fewest(canonical, amount), Greedy.greedyCoinCount(canonical, amount));
        assertEquals(3, Greedy.greedyCoinCount(new long[] {1, 3, 4}, 6));
        assertEquals(2, fewest(new long[] {1, 3, 4}, 6));
        assertEquals(-1, Greedy.greedyCoinCount(new long[] {4, 7}, 10));
    }
}
