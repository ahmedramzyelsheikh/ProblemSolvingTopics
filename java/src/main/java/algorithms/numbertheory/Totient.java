package algorithms.numbertheory;

public final class Totient {

    private Totient() {
    }

    public static long phi(long n) {
        if (n < 1) throw new IllegalArgumentException("n must be positive");
        long result = n;
        for (Factorization.PrimePower f : Factorization.factorize(n)) result -= result / f.prime();
        return result;
    }

    public static int[] phiUpTo(int n) {
        int[] phi = new int[Math.max(n, 0) + 1];
        for (int i = 0; i <= n; i++) phi[i] = i;
        for (int p = 2; p <= n; p++) {
            if (phi[p] != p) continue;
            for (int multiple = p; multiple <= n; multiple += p) phi[multiple] -= phi[multiple] / p;
        }
        return phi;
    }

    public static long gcdSum(long n) {
        long total = 0;
        for (long d : Factorization.divisors(n)) total += d * phi(n / d);
        return total;
    }
}
