package algorithms.foundations;

public final class IntegerArithmetic {

    private IntegerArithmetic() {
    }

    public static long floorDiv(long a, long b) {
        return Math.floorDiv(a, b);
    }

    public static long ceilDiv(long a, long b) {
        return Math.ceilDiv(a, b);
    }

    public static long midpoint(long a, long b) {
        return (a & b) + ((a ^ b) >> 1);
    }

    public static long normalizeMod(long a, long m) {
        return Math.floorMod(a, m);
    }

    public static long addMod(long a, long b, long m) {
        a += b;
        return a >= m ? a - m : a;
    }

    public static long subMod(long a, long b, long m) {
        a -= b;
        return a < 0 ? a + m : a;
    }

    public static long mulMod(long a, long b, long m) {
        long result = 0;
        a %= m;
        while (b > 0) {
            if ((b & 1) == 1) result = addMod(result, a, m);
            a = addMod(a, a, m);
            b >>= 1;
        }
        return result;
    }

    public static boolean addOverflows(long a, long b) {
        long result = a + b;
        return ((a ^ result) & (b ^ result)) < 0;
    }

    public static boolean mulOverflows(long a, long b) {
        long high = Math.multiplyHigh(a, b);
        long low = a * b;
        return high != (low >> 63);
    }
}
