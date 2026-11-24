namespace ProblemSolving.Algorithms.CoreTechniques;

public static class Sorting
{
    public const ulong MaxCountingRange = 50_000_000;
    private const ulong DefaultSeed = 0x9E3779B97F4A7C15UL;

    public static void BubbleSort(long[] a)
    {
        for (var pass = 0; pass + 1 < a.Length; pass++)
        {
            var swapped = false;
            for (var i = 0; i + 1 < a.Length - pass; i++)
            {
                if (a[i] > a[i + 1])
                {
                    (a[i], a[i + 1]) = (a[i + 1], a[i]);
                    swapped = true;
                }
            }
            if (!swapped) return;
        }
    }

    public static void SelectionSort(long[] a)
    {
        for (var i = 0; i + 1 < a.Length; i++)
        {
            var smallest = i;
            for (var j = i + 1; j < a.Length; j++)
            {
                if (a[j] < a[smallest]) smallest = j;
            }
            (a[i], a[smallest]) = (a[smallest], a[i]);
        }
    }

    public static void InsertionSort(long[] a)
    {
        for (var i = 1; i < a.Length; i++)
        {
            var key = a[i];
            var j = i;
            while (j > 0 && a[j - 1] > key)
            {
                a[j] = a[j - 1];
                j--;
            }
            a[j] = key;
        }
    }

    public static long MergeSort(long[] a) => MergeSort(a, new long[a.Length], 0, a.Length);

    public static long CountInversions(long[] a) => MergeSort((long[])a.Clone());

    public static void QuickSort(long[] a, ulong seed = DefaultSeed)
    {
        var random = new Random(unchecked((int)seed));
        var stack = new Stack<(int Lo, int Hi)>();
        stack.Push((0, a.Length));
        while (stack.Count > 0)
        {
            var (lo, hi) = stack.Pop();
            if (hi - lo <= 1) continue;
            var pivot = a[random.Next(lo, hi)];
            var (lt, gt) = ThreeWayPartition(a, lo, hi, pivot);
            if (lt - lo > hi - gt)
            {
                stack.Push((lo, lt));
                stack.Push((gt, hi));
            }
            else
            {
                stack.Push((gt, hi));
                stack.Push((lo, lt));
            }
        }
    }

    public static long QuickSelect(long[] a, int k, ulong seed = DefaultSeed)
    {
        ArgumentOutOfRangeException.ThrowIfNegative(k);
        ArgumentOutOfRangeException.ThrowIfGreaterThanOrEqual(k, a.Length);
        var random = new Random(unchecked((int)seed));
        int lo = 0, hi = a.Length;
        while (true)
        {
            var pivot = a[random.Next(lo, hi)];
            var (lt, gt) = ThreeWayPartition(a, lo, hi, pivot);
            if (k < lt) hi = lt;
            else if (k >= gt) lo = gt;
            else return pivot;
        }
    }

    public static void HeapSort(long[] a)
    {
        var n = a.Length;
        for (var i = n / 2 - 1; i >= 0; i--) SiftDown(a, i, n);
        for (var end = n; end > 1; end--)
        {
            (a[0], a[end - 1]) = (a[end - 1], a[0]);
            SiftDown(a, 0, end - 1);
        }
    }

    public static void CountingSort(long[] a)
    {
        if (a.Length == 0) return;
        var low = a.Min();
        var span = unchecked((ulong)a.Max() - (ulong)low);
        if (span >= MaxCountingRange) throw new ArgumentException("Value range too large for counting sort.", nameof(a));
        var count = new int[span + 1];
        foreach (var x in a) count[x - low]++;
        var k = 0;
        for (var v = 0; v < count.Length; v++)
        {
            while (count[v]-- > 0) a[k++] = low + v;
        }
    }

    public static void RadixSort(long[] a)
    {
        var keys = new ulong[a.Length];
        var buffer = new ulong[a.Length];
        for (var i = 0; i < a.Length; i++) keys[i] = unchecked((ulong)a[i]) ^ (1UL << 63);
        for (var shift = 0; shift < 64; shift += 8)
        {
            var count = new int[257];
            foreach (var key in keys) count[(int)((key >> shift) & 0xFF) + 1]++;
            for (var d = 0; d < 256; d++) count[d + 1] += count[d];
            foreach (var key in keys) buffer[count[(int)((key >> shift) & 0xFF)]++] = key;
            (keys, buffer) = (buffer, keys);
        }
        for (var i = 0; i < a.Length; i++) a[i] = unchecked((long)(keys[i] ^ (1UL << 63)));
    }

    private static long MergeSort(long[] a, long[] buffer, int lo, int hi)
    {
        if (hi - lo <= 1) return 0;
        var mid = lo + (hi - lo) / 2;
        var inversions = MergeSort(a, buffer, lo, mid) + MergeSort(a, buffer, mid, hi);
        int i = lo, j = mid, k = lo;
        while (i < mid && j < hi)
        {
            if (a[j] < a[i])
            {
                inversions += mid - i;
                buffer[k++] = a[j++];
            }
            else
            {
                buffer[k++] = a[i++];
            }
        }
        while (i < mid) buffer[k++] = a[i++];
        while (j < hi) buffer[k++] = a[j++];
        Array.Copy(buffer, lo, a, lo, hi - lo);
        return inversions;
    }

    private static (int Lt, int Gt) ThreeWayPartition(long[] a, int lo, int hi, long pivot)
    {
        int lt = lo, i = lo, gt = hi;
        while (i < gt)
        {
            if (a[i] < pivot)
            {
                (a[lt], a[i]) = (a[i], a[lt]);
                lt++;
                i++;
            }
            else if (a[i] > pivot)
            {
                gt--;
                (a[i], a[gt]) = (a[gt], a[i]);
            }
            else
            {
                i++;
            }
        }
        return (lt, gt);
    }

    private static void SiftDown(long[] a, int root, int size)
    {
        while (true)
        {
            var largest = root;
            var left = 2 * root + 1;
            var right = left + 1;
            if (left < size && a[left] > a[largest]) largest = left;
            if (right < size && a[right] > a[largest]) largest = right;
            if (largest == root) return;
            (a[root], a[largest]) = (a[largest], a[root]);
            root = largest;
        }
    }
}
