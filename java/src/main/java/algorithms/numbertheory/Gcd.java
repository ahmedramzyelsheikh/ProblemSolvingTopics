package algorithms.numbertheory;

import java.math.BigInteger;
import java.util.Optional;

public final class Gcd {

    public record Extended(long g, long x, long y) {
    }

    public record DiophantineSolution(long x, long y, long stepX, long stepY) {
    }

    private Gcd() {
    }

    public static long of(long a, long b) {
        a = Math.abs(a);
        b = Math.abs(b);
        while (b != 0) {
            long r = a % b;
            a = b;
            b = r;
        }
        return a;
    }

    public static long lcm(long a, long b) {
        if (a == 0 || b == 0) return 0;
        try {
            return Math.multiplyExact(Math.abs(a) / of(a, b), Math.abs(b));
        } catch (ArithmeticException e) {
            throw new ArithmeticException("lcm does not fit in 64 bits");
        }
    }

    public static Extended extended(long a, long b) {
        long oldR = a;
        long r = b;
        long oldX = 1;
        long x = 0;
        long oldY = 0;
        long y = 1;
        while (r != 0) {
            long q = oldR / r;
            long t = oldR - q * r;
            oldR = r;
            r = t;
            t = oldX - q * x;
            oldX = x;
            x = t;
            t = oldY - q * y;
            oldY = y;
            y = t;
        }
        return oldR < 0 ? new Extended(-oldR, -oldX, -oldY) : new Extended(oldR, oldX, oldY);
    }

    public static Optional<DiophantineSolution> solveLinearDiophantine(long a, long b, long c) {
        if (a == 0 && b == 0) return c == 0 ? Optional.of(new DiophantineSolution(0, 0, 0, 0)) : Optional.empty();
        Extended e = extended(a, b);
        if (c % e.g() != 0) return Optional.empty();
        BigInteger k = BigInteger.valueOf(c / e.g());
        return Optional.of(new DiophantineSolution(
                BigInteger.valueOf(e.x()).multiply(k).longValueExact(),
                BigInteger.valueOf(e.y()).multiply(k).longValueExact(),
                b / e.g(),
                -(a / e.g())));
    }
}
