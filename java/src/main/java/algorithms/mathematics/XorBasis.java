package algorithms.mathematics;

public final class XorBasis {

    private final long[] basis = new long[64];
    private int size;

    public boolean insert(long x) {
        for (int bit = 63; bit >= 0; bit--) {
            if ((x >>> bit & 1) == 0) continue;
            if (basis[bit] == 0) {
                basis[bit] = x;
                size++;
                return true;
            }
            x ^= basis[bit];
        }
        return false;
    }

    public boolean contains(long x) {
        for (int bit = 63; bit >= 0; bit--) {
            if ((x >>> bit & 1) == 1) x ^= basis[bit];
        }
        return x == 0;
    }

    public long maxXor(long start) {
        for (int bit = 63; bit >= 0; bit--) {
            if (Long.compareUnsigned(start ^ basis[bit], start) > 0) start ^= basis[bit];
        }
        return start;
    }

    public long maxXor() {
        return maxXor(0);
    }

    public int size() {
        return size;
    }
}
