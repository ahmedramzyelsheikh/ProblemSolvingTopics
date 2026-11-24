package algorithms.coretechniques;

import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertThrows;

import java.util.Arrays;
import java.util.LinkedHashMap;
import java.util.Map;
import java.util.Random;
import java.util.function.Consumer;
import org.junit.jupiter.api.Test;

class SortingTest {

    private static Map<String, Consumer<long[]>> allSorts() {
        Map<String, Consumer<long[]>> sorts = new LinkedHashMap<>();
        sorts.put("bubble", Sorting::bubbleSort);
        sorts.put("selection", Sorting::selectionSort);
        sorts.put("insertion", Sorting::insertionSort);
        sorts.put("merge", Sorting::mergeSort);
        sorts.put("quick", Sorting::quickSort);
        sorts.put("heap", Sorting::heapSort);
        sorts.put("counting", Sorting::countingSort);
        sorts.put("radix", Sorting::radixSort);
        return sorts;
    }

    private static long bruteInversions(long[] a) {
        long count = 0;
        for (int i = 0; i < a.length; i++)
            for (int j = i + 1; j < a.length; j++)
                if (a[i] > a[j]) count++;
        return count;
    }

    @Test
    void everySortHandlesTheEdgeCases() {
        long[][] cases = {{}, {42}, {2, 1}, {1, 2, 3, 4, 5}, {5, 4, 3, 2, 1}, {7, 7, 7, 7}, {3, -1, 0, -1, 3, 2}};
        allSorts().forEach((name, sort) -> {
            for (long[] input : cases) {
                long[] actual = input.clone();
                long[] expected = input.clone();
                Arrays.sort(expected);
                sort.accept(actual);
                assertArrayEquals(expected, actual, name);
            }
        });
    }

    @Test
    void everySortMatchesArraysSortOnRandomArrays() {
        Random random = new Random(11);
        for (int iteration = 0; iteration < 300; iteration++) {
            int span = iteration % 2 == 0 ? 10 : 1_000_000;
            long[] input = new long[random.nextInt(60)];
            for (int i = 0; i < input.length; i++) input[i] = random.nextInt(2 * span + 1) - span;
            long[] expected = input.clone();
            Arrays.sort(expected);
            allSorts().forEach((name, sort) -> {
                long[] actual = input.clone();
                sort.accept(actual);
                assertArrayEquals(expected, actual, name);
            });
        }
    }

    @Test
    void radixSortHandlesTheFull64BitRange() {
        long[] a = {Long.MAX_VALUE, -1, 0, Long.MIN_VALUE, 1, Long.MIN_VALUE + 1, Long.MAX_VALUE - 1};
        Sorting.radixSort(a);
        assertArrayEquals(new long[] {Long.MIN_VALUE, Long.MIN_VALUE + 1, -1, 0, 1, Long.MAX_VALUE - 1, Long.MAX_VALUE}, a);
    }

    @Test
    void countingSortRejectsAHugeValueRange() {
        assertThrows(IllegalArgumentException.class, () -> Sorting.countingSort(new long[] {0, 1_000_000_000_000L}));
    }

    @Test
    void fastSortsHandleLargeAndAdversarialInputs() {
        long[] sorted = new long[200_000];
        for (int i = 0; i < sorted.length; i++) sorted[i] = i;
        long[] equal = new long[200_000];
        Arrays.fill(equal, 5);
        for (long[] input : new long[][] {sorted, equal}) {
            for (Consumer<long[]> sort : java.util.List.<Consumer<long[]>>of(Sorting::quickSort, Sorting::heapSort, Sorting::mergeSort)) {
                long[] a = input.clone();
                sort.accept(a);
                assertArrayEquals(input, a);
            }
        }
    }

    @Test
    void mergeSortCountsInversions() {
        assertEquals(3, Sorting.countInversions(new long[] {2, 4, 1, 3, 5}));
        assertEquals(10, Sorting.countInversions(new long[] {5, 4, 3, 2, 1}));
        assertEquals(0, Sorting.countInversions(new long[] {1, 1, 1}));
        long[] descending = new long[100_000];
        for (int i = 0; i < descending.length; i++) descending[i] = descending.length - i;
        assertEquals(100_000L * 99_999 / 2, Sorting.countInversions(descending));
        Random random = new Random(5);
        for (int iteration = 0; iteration < 200; iteration++) {
            long[] a = new long[random.nextInt(40)];
            for (int i = 0; i < a.length; i++) a[i] = random.nextInt(10);
            assertEquals(bruteInversions(a), Sorting.countInversions(a));
        }
    }

    @Test
    void quickSelectReturnsTheKthSmallest() {
        Random random = new Random(9);
        for (int iteration = 0; iteration < 200; iteration++) {
            long[] a = new long[1 + random.nextInt(50)];
            for (int i = 0; i < a.length; i++) a[i] = random.nextInt(20) - 10;
            long[] sorted = a.clone();
            Arrays.sort(sorted);
            int k = random.nextInt(a.length);
            assertEquals(sorted[k], Sorting.quickSelect(a, k));
            assertEquals(sorted[k], a[k]);
        }
        assertThrows(IndexOutOfBoundsException.class, () -> Sorting.quickSelect(new long[] {1, 2}, 2));
    }
}
