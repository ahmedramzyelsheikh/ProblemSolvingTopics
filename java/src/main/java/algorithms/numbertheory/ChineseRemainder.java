package algorithms.numbertheory;

import java.math.BigInteger;
import java.util.List;
import java.util.Optional;

public final class ChineseRemainder {

    public record Congruence(long remainder, long modulus) {
    }

    private static final BigInteger LIMIT = BigInteger.valueOf(4_000_000_000_000_000_000L);

    private ChineseRemainder() {
    }

    public static Optional<Congruence> solve(List<Congruence> system) {
        long r = 0;
        long m = 1;
        for (Congruence c : system) {
            if (c.modulus() < 1) throw new IllegalArgumentException("moduli must be positive");
            long b = Math.floorMod(c.remainder(), c.modulus());
            Gcd.Extended e = Gcd.extended(m, c.modulus());
            long diff = b - r;
            if (diff % e.g() != 0) return Optional.empty();
            BigInteger step = BigInteger.valueOf(c.modulus() / e.g());
            BigInteger k = BigInteger.valueOf(diff / e.g()).multiply(BigInteger.valueOf(e.x())).mod(step);
            BigInteger nextM = BigInteger.valueOf(m).multiply(step);
            if (nextM.compareTo(LIMIT) > 0) throw new ArithmeticException("combined modulus too large");
            BigInteger nextR = BigInteger.valueOf(r).add(BigInteger.valueOf(m).multiply(k)).mod(nextM);
            r = nextR.longValueExact();
            m = nextM.longValueExact();
        }
        return Optional.of(new Congruence(r, m));
    }
}
