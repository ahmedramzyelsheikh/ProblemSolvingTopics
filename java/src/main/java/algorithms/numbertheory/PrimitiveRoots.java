package algorithms.numbertheory;

import algorithms.numbertheory.Factorization.PrimePower;
import java.util.List;
import java.util.OptionalLong;

public final class PrimitiveRoots {

    private PrimitiveRoots() {
    }

    public static long multiplicativeOrder(long a, long m) {
        if (m < 1) throw new IllegalArgumentException("modulus must be positive");
        a = Math.floorMod(a, m);
        if (Gcd.of(a, m) != 1) throw new IllegalArgumentException("a must be coprime to m");
        long order = Totient.phi(m);
        for (PrimePower f : Factorization.factorize(order)) {
            for (int i = 0; i < f.exponent() && order % f.prime() == 0
                    && ModularArithmetic.modPow(a, order / f.prime(), m) == 1 % m; i++) {
                order /= f.prime();
            }
        }
        return order;
    }

    public static boolean hasPrimitiveRoot(long m) {
        if (m < 1) return false;
        if (m <= 4) return true;
        if (m % 4 == 0) return false;
        if (m % 2 == 0) m /= 2;
        List<PrimePower> factors = Factorization.factorize(m);
        return factors.size() == 1 && factors.getFirst().prime() != 2;
    }

    public static OptionalLong find(long m) {
        if (!hasPrimitiveRoot(m)) return OptionalLong.empty();
        if (m <= 2) return OptionalLong.of(m - 1);
        if (m == 4) return OptionalLong.of(3);
        long phi = Totient.phi(m);
        List<PrimePower> primes = Factorization.factorize(phi);
        for (long g = 2; g < m; g++) {
            if (Gcd.of(g, m) != 1) continue;
            boolean generator = true;
            for (PrimePower f : primes) {
                if (ModularArithmetic.modPow(g, phi / f.prime(), m) == 1) {
                    generator = false;
                    break;
                }
            }
            if (generator) return OptionalLong.of(g);
        }
        return OptionalLong.empty();
    }
}
