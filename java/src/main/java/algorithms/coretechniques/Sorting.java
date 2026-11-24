package algorithms.coretechniques;

import java.util.ArrayDeque;
import java.util.Deque;
import java.util.SplittableRandom;

public final class Sorting {

    public static final long MAX_COUNTING_RANGE = 50_000_000L;
    private static final long DEFAULT_SEED = 0x9E3779B97F4A7C15L;

    private Sorting() {
    }

    public static void bubbleSort(long[] a) {
        for (int pass = 0; pass + 1 < a.length; pass++) {
            boolean swapped = false;
            for (int i = 0; i + 1 < a.length - pass; i++) {
                if (a[i] > a[i + 1]) {
                    swap(a, i, i + 1);
                    swapped = true;
                }
            }
            if (!swapped) return;
        }
    }

    public static void selectionSort(long[] a) {
        for (int i = 0; i + 1 < a.length; i++) {
            int smallest = i;
            for (int j = i + 1; j < a.length; j++) {
                if (a[j] < a[smallest]) smallest = j;
            }
            swap(a, i, smallest);
        }
    }

    public static void insertionSort(long[] a) {
        for (int i = 1; i < a.length; i++) {
            long key = a[i];
            int j = i;
            while (j > 0 && a[j - 1] > key) {
                a[j] = a[j - 1];
                j--;
            }
            a[j] = key;
        }
    }

    public static long mergeSort(long[] a) {
        return mergeSort(a, new long[a.length], 0, a.length);
    }

    public static long countInversions(long[] a) {
        return mergeSort(a.clone());
    }

    public static void quickSort(long[] a) {
        quickSort(a, DEFAULT_SEED);
    }

    public static void quickSort(long[] a, long seed) {
        SplittableRandom random = new SplittableRandom(seed);
        Deque<int[]> stack = new ArrayDeque<>();
        stack.push(new int[] {0, a.length});
        while (!stack.isEmpty()) {
            int[] range = stack.pop();
            int lo = range[0];
            int hi = range[1];
            if (hi - lo <= 1) continue;
            long pivot = a[random.nextInt(lo, hi)];
            int[] bounds = threeWayPartition(a, lo, hi, pivot);
            int lt = bounds[0];
            int gt = bounds[1];
            if (lt - lo > hi - gt) {
                stack.push(new int[] {lo, lt});
                stack.push(new int[] {gt, hi});
            } else {
                stack.push(new int[] {gt, hi});
                stack.push(new int[] {lo, lt});
            }
        }
    }

    public static long quickSelect(long[] a, int k) {
        return quickSelect(a, k, DEFAULT_SEED);
    }

    public static long quickSelect(long[] a, int k, long seed) {
        if (k < 0 || k >= a.length) throw new IndexOutOfBoundsException("k is outside the array");
        SplittableRandom random = new SplittableRandom(seed);
        int lo = 0;
        int hi = a.length;
        while (true) {
            long pivot = a[random.nextInt(lo, hi)];
            int[] bounds = threeWayPartition(a, lo, hi, pivot);
            if (k < bounds[0]) {
                hi = bounds[0];
            } else if (k >= bounds[1]) {
                lo = bounds[1];
            } else {
                return pivot;
            }
        }
    }

    public static void heapSort(long[] a) {
        int n = a.length;
        for (int i = n / 2 - 1; i >= 0; i--) siftDown(a, i, n);
        for (int end = n; end > 1; end--) {
            swap(a, 0, end - 1);
            siftDown(a, 0, end - 1);
        }
    }

    public static void countingSort(long[] a) {
        if (a.length == 0) return;
        long low = Long.MAX_VALUE;
        long high = Long.MIN_VALUE;
        for (long x : a) {
            low = Math.min(low, x);
            high = Math.max(high, x);
        }
        long span = high - low;
        if (Long.compareUnsigned(span, MAX_COUNTING_RANGE) >= 0) {
            throw new IllegalArgumentException("value range too large for counting sort");
        }
        int[] count = new int[(int) span + 1];
        for (long x : a) count[(int) (x - low)]++;
        int k = 0;
        for (int v = 0; v < count.length; v++) {
            while (count[v]-- > 0) a[k++] = low + v;
        }
    }

    public static void radixSort(long[] a) {
        long[] keys = new long[a.length];
        long[] buffer = new long[a.length];
        for (int i = 0; i < a.length; i++) keys[i] = a[i] ^ Long.MIN_VALUE;
        for (int shift = 0; shift < 64; shift += 8) {
            int[] count = new int[257];
            for (long key : keys) count[(int) ((key >>> shift) & 0xFF) + 1]++;
            for (int d = 0; d < 256; d++) count[d + 1] += count[d];
            for (long key : keys) buffer[count[(int) ((key >>> shift) & 0xFF)]++] = key;
            long[] swap = keys;
            keys = buffer;
            buffer = swap;
        }
        for (int i = 0; i < a.length; i++) a[i] = keys[i] ^ Long.MIN_VALUE;
    }

    private static long mergeSort(long[] a, long[] buffer, int lo, int hi) {
        if (hi - lo <= 1) return 0;
        int mid = lo + (hi - lo) / 2;
        long inversions = mergeSort(a, buffer, lo, mid) + mergeSort(a, buffer, mid, hi);
        int i = lo;
        int j = mid;
        int k = lo;
        while (i < mid && j < hi) {
            if (a[j] < a[i]) {
                inversions += mid - i;
                buffer[k++] = a[j++];
            } else {
                buffer[k++] = a[i++];
            }
        }
        while (i < mid) buffer[k++] = a[i++];
        while (j < hi) buffer[k++] = a[j++];
        System.arraycopy(buffer, lo, a, lo, hi - lo);
        return inversions;
    }

    private static int[] threeWayPartition(long[] a, int lo, int hi, long pivot) {
        int lt = lo;
        int i = lo;
        int gt = hi;
        while (i < gt) {
            if (a[i] < pivot) {
                swap(a, lt++, i++);
            } else if (a[i] > pivot) {
                swap(a, i, --gt);
            } else {
                i++;
            }
        }
        return new int[] {lt, gt};
    }

    private static void siftDown(long[] a, int root, int size) {
        while (true) {
            int largest = root;
            int left = 2 * root + 1;
            int right = left + 1;
            if (left < size && a[left] > a[largest]) largest = left;
            if (right < size && a[right] > a[largest]) largest = right;
            if (largest == root) return;
            swap(a, root, largest);
            root = largest;
        }
    }

    private static void swap(long[] a, int i, int j) {
        long t = a[i];
        a[i] = a[j];
        a[j] = t;
    }
}
