package algorithms.dp;

public final class AliensTrick {

    public record Penalised(long value, int count) {
        boolean betterThan(Penalised other) {
            return value > other.value || (value == other.value && count < other.count);
        }
    }

    private AliensTrick() {
    }

    public static Penalised bestSubarraysWithPenalty(long[] a, long penalty) {
        Penalised outside = new Penalised(0, 0);
        Penalised inside = new Penalised(0, 0);
        boolean hasInside = false;
        for (long x : a) {
            Penalised extend = new Penalised(inside.value() + x, inside.count());
            Penalised start = new Penalised(outside.value() + x - penalty, outside.count() + 1);
            Penalised nextInside = hasInside && extend.betterThan(start) ? extend : start;
            Penalised nextOutside = hasInside && inside.betterThan(outside) ? inside : outside;
            inside = nextInside;
            outside = nextOutside;
            hasInside = true;
        }
        return hasInside && inside.betterThan(outside) ? inside : outside;
    }

    public static long maxSumAtMostKSubarrays(long[] a, int k) {
        if (k < 0) throw new IllegalArgumentException("negative k");
        if (k == 0 || a.length == 0) return 0;
        Penalised free = bestSubarraysWithPenalty(a, 0);
        if (free.count() <= k) return free.value();
        long total = 0;
        for (long x : a) total += Math.abs(x);
        long lo = 0;
        long hi = total + 1;
        while (lo < hi) {
            long mid = lo + (hi - lo) / 2;
            if (bestSubarraysWithPenalty(a, mid).count() <= k) hi = mid;
            else lo = mid + 1;
        }
        return bestSubarraysWithPenalty(a, lo).value() + lo * k;
    }
}
