package algorithms.numbertheory;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public final class Sieves {

    public record LinearSieve(int[] smallestPrimeFactor, List<Integer> primes) {
    }

    private Sieves() {
    }

    public static boolean isPrimeTrial(long n) {
        if (n < 2) return false;
        if (n % 2 == 0) return n == 2;
        for (long d = 3; d <= n / d; d += 2) {
            if (n % d == 0) return false;
        }
        return true;
    }

    public static boolean[] eratosthenes(int n) {
        if (n < 0) throw new IllegalArgumentException("n must be non-negative");
        boolean[] isPrime = new boolean[n + 1];
        Arrays.fill(isPrime, true);
        isPrime[0] = false;
        if (n >= 1) isPrime[1] = false;
        for (long p = 2; p * p <= n; p++) {
            if (!isPrime[(int) p]) continue;
            for (long multiple = p * p; multiple <= n; multiple += p) isPrime[(int) multiple] = false;
        }
        return isPrime;
    }

    public static List<Integer> primesUpTo(int n) {
        boolean[] isPrime = eratosthenes(n);
        List<Integer> primes = new ArrayList<>();
        for (int i = 2; i <= n; i++) if (isPrime[i]) primes.add(i);
        return primes;
    }

    public static LinearSieve linear(int n) {
        if (n < 0) throw new IllegalArgumentException("n must be non-negative");
        int[] spf = new int[n + 1];
        List<Integer> primes = new ArrayList<>();
        for (int i = 2; i <= n; i++) {
            if (spf[i] == 0) {
                spf[i] = i;
                primes.add(i);
            }
            for (int p : primes) {
                if (p > spf[i] || (long) p * i > n) break;
                spf[p * i] = p;
            }
        }
        return new LinearSieve(spf, primes);
    }

    public static List<Long> segmented(long low, long high) {
        low = Math.max(low, 2);
        List<Long> primes = new ArrayList<>();
        if (low > high) return primes;
        long root = (long) Math.sqrt((double) high);
        while ((root + 1) * (root + 1) <= high) root++;
        while (root * root > high) root--;
        boolean[] composite = new boolean[(int) (high - low + 1)];
        for (int p : primesUpTo((int) root)) {
            long start = Math.max((long) p * p, (low + p - 1) / p * p);
            for (long multiple = start; multiple <= high; multiple += p) composite[(int) (multiple - low)] = true;
        }
        for (long x = low; x <= high; x++) if (!composite[(int) (x - low)]) primes.add(x);
        return primes;
    }
}
