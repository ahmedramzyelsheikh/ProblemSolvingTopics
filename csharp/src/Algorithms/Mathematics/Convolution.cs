using System.Numerics;
using ProblemSolving.Algorithms.NumberTheory;

namespace ProblemSolving.Algorithms.Mathematics;

public static class Convolution
{
    public const long NttModulus = 998_244_353;
    private const long NttGenerator = 3;

    public static long[] MultiplyFft(long[] a, long[] b)
    {
        if (a.Length == 0 || b.Length == 0) return [];
        var n = PaddedSize(a.Length + b.Length - 1);
        var fa = new Complex[n];
        var fb = new Complex[n];
        for (var i = 0; i < a.Length; i++) fa[i] = a[i];
        for (var i = 0; i < b.Length; i++) fb[i] = b[i];
        Fft(fa, false);
        Fft(fb, false);
        for (var i = 0; i < n; i++) fa[i] *= fb[i];
        Fft(fa, true);
        var result = new long[a.Length + b.Length - 1];
        for (var i = 0; i < result.Length; i++) result[i] = (long)Math.Round(fa[i].Real);
        return result;
    }

    public static long[] MultiplyNtt(long[] a, long[] b)
    {
        if (a.Length == 0 || b.Length == 0) return [];
        var resultSize = a.Length + b.Length - 1;
        var n = PaddedSize(resultSize);
        if (n > 1 << 23) throw new ArgumentException("Too long for NTT modulo 998244353.");
        var fa = new long[n];
        var fb = new long[n];
        for (var i = 0; i < a.Length; i++) fa[i] = (a[i] % NttModulus + NttModulus) % NttModulus;
        for (var i = 0; i < b.Length; i++) fb[i] = (b[i] % NttModulus + NttModulus) % NttModulus;
        Ntt(fa, false);
        Ntt(fb, false);
        for (var i = 0; i < n; i++) fa[i] = fa[i] * fb[i] % NttModulus;
        Ntt(fa, true);
        return fa[..resultSize];
    }

    private static int PaddedSize(int needed)
    {
        var n = 1;
        while (n < needed) n <<= 1;
        return n;
    }

    private static void BitReverse<T>(T[] a)
    {
        var n = a.Length;
        for (int i = 1, j = 0; i < n; i++)
        {
            var bit = n >> 1;
            for (; (j & bit) != 0; bit >>= 1) j ^= bit;
            j ^= bit;
            if (i < j) (a[i], a[j]) = (a[j], a[i]);
        }
    }

    private static void Fft(Complex[] a, bool invert)
    {
        var n = a.Length;
        BitReverse(a);
        for (var length = 2; length <= n; length <<= 1)
        {
            var angle = 2 * Math.PI / length * (invert ? -1 : 1);
            var root = new Complex(Math.Cos(angle), Math.Sin(angle));
            for (var i = 0; i < n; i += length)
            {
                Complex w = 1;
                for (var j = 0; j < length / 2; j++)
                {
                    var u = a[i + j];
                    var v = a[i + j + length / 2] * w;
                    a[i + j] = u + v;
                    a[i + j + length / 2] = u - v;
                    w *= root;
                }
            }
        }
        if (invert)
            for (var i = 0; i < n; i++) a[i] /= n;
    }

    private static void Ntt(long[] a, bool invert)
    {
        var n = a.Length;
        BitReverse(a);
        for (var length = 2; length <= n; length <<= 1)
        {
            var root = ModularArithmetic.ModPow(NttGenerator, (NttModulus - 1) / length, NttModulus);
            if (invert) root = ModularArithmetic.ModInversePrime(root, NttModulus);
            for (var i = 0; i < n; i += length)
            {
                long w = 1;
                for (var j = 0; j < length / 2; j++)
                {
                    var u = a[i + j];
                    var v = a[i + j + length / 2] * w % NttModulus;
                    a[i + j] = u + v < NttModulus ? u + v : u + v - NttModulus;
                    a[i + j + length / 2] = u - v >= 0 ? u - v : u - v + NttModulus;
                    w = w * root % NttModulus;
                }
            }
        }
        if (invert)
        {
            var inverseN = ModularArithmetic.ModInversePrime(n, NttModulus);
            for (var i = 0; i < n; i++) a[i] = a[i] * inverseN % NttModulus;
        }
    }
}
