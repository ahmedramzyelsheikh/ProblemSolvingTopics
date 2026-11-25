package algorithms.mathematics;

import algorithms.numbertheory.ModularArithmetic;
import java.util.Arrays;

public final class Convolution {

    public static final long NTT_MODULUS = 998_244_353L;
    private static final long NTT_GENERATOR = 3;

    private Convolution() {
    }

    public static long[] multiplyFft(long[] a, long[] b) {
        if (a.length == 0 || b.length == 0) return new long[0];
        int n = paddedSize(a.length + b.length - 1);
        double[] aRe = new double[n];
        double[] aIm = new double[n];
        double[] bRe = new double[n];
        double[] bIm = new double[n];
        for (int i = 0; i < a.length; i++) aRe[i] = a[i];
        for (int i = 0; i < b.length; i++) bRe[i] = b[i];
        fft(aRe, aIm, false);
        fft(bRe, bIm, false);
        for (int i = 0; i < n; i++) {
            double re = aRe[i] * bRe[i] - aIm[i] * bIm[i];
            double im = aRe[i] * bIm[i] + aIm[i] * bRe[i];
            aRe[i] = re;
            aIm[i] = im;
        }
        fft(aRe, aIm, true);
        long[] result = new long[a.length + b.length - 1];
        for (int i = 0; i < result.length; i++) result[i] = Math.round(aRe[i]);
        return result;
    }

    public static long[] multiplyNtt(long[] a, long[] b) {
        if (a.length == 0 || b.length == 0) return new long[0];
        int resultSize = a.length + b.length - 1;
        int n = paddedSize(resultSize);
        if (n > 1 << 23) throw new IllegalArgumentException("too long for NTT modulo 998244353");
        long[] fa = new long[n];
        long[] fb = new long[n];
        for (int i = 0; i < a.length; i++) fa[i] = Math.floorMod(a[i], NTT_MODULUS);
        for (int i = 0; i < b.length; i++) fb[i] = Math.floorMod(b[i], NTT_MODULUS);
        ntt(fa, false);
        ntt(fb, false);
        for (int i = 0; i < n; i++) fa[i] = fa[i] * fb[i] % NTT_MODULUS;
        ntt(fa, true);
        return Arrays.copyOf(fa, resultSize);
    }

    private static int paddedSize(int needed) {
        int n = 1;
        while (n < needed) n <<= 1;
        return n;
    }

    private static void bitReverse(int n, double[] re, double[] im, long[] values) {
        for (int i = 1, j = 0; i < n; i++) {
            int bit = n >> 1;
            for (; (j & bit) != 0; bit >>= 1) j ^= bit;
            j ^= bit;
            if (i >= j) continue;
            if (values != null) {
                long t = values[i];
                values[i] = values[j];
                values[j] = t;
            } else {
                double t = re[i];
                re[i] = re[j];
                re[j] = t;
                t = im[i];
                im[i] = im[j];
                im[j] = t;
            }
        }
    }

    private static void fft(double[] re, double[] im, boolean invert) {
        int n = re.length;
        bitReverse(n, re, im, null);
        for (int length = 2; length <= n; length <<= 1) {
            double angle = 2 * Math.PI / length * (invert ? -1 : 1);
            double rootRe = Math.cos(angle);
            double rootIm = Math.sin(angle);
            for (int i = 0; i < n; i += length) {
                double wRe = 1;
                double wIm = 0;
                for (int j = 0; j < length / 2; j++) {
                    int u = i + j;
                    int v = i + j + length / 2;
                    double vRe = re[v] * wRe - im[v] * wIm;
                    double vIm = re[v] * wIm + im[v] * wRe;
                    re[v] = re[u] - vRe;
                    im[v] = im[u] - vIm;
                    re[u] += vRe;
                    im[u] += vIm;
                    double nextRe = wRe * rootRe - wIm * rootIm;
                    wIm = wRe * rootIm + wIm * rootRe;
                    wRe = nextRe;
                }
            }
        }
        if (invert) {
            for (int i = 0; i < n; i++) {
                re[i] /= n;
                im[i] /= n;
            }
        }
    }

    private static void ntt(long[] a, boolean invert) {
        int n = a.length;
        bitReverse(n, null, null, a);
        for (int length = 2; length <= n; length <<= 1) {
            long root = ModularArithmetic.modPow(NTT_GENERATOR, (NTT_MODULUS - 1) / length, NTT_MODULUS);
            if (invert) root = ModularArithmetic.modInversePrime(root, NTT_MODULUS);
            for (int i = 0; i < n; i += length) {
                long w = 1;
                for (int j = 0; j < length / 2; j++) {
                    long u = a[i + j];
                    long v = a[i + j + length / 2] * w % NTT_MODULUS;
                    a[i + j] = u + v < NTT_MODULUS ? u + v : u + v - NTT_MODULUS;
                    a[i + j + length / 2] = u - v >= 0 ? u - v : u - v + NTT_MODULUS;
                    w = w * root % NTT_MODULUS;
                }
            }
        }
        if (invert) {
            long inverseN = ModularArithmetic.modInversePrime(n, NTT_MODULUS);
            for (int i = 0; i < n; i++) a[i] = a[i] * inverseN % NTT_MODULUS;
        }
    }
}
