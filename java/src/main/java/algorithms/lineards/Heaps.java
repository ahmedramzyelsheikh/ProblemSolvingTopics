package algorithms.lineards;

import java.util.ArrayList;
import java.util.Collections;
import java.util.Comparator;
import java.util.List;

public final class Heaps {

    private Heaps() {
    }

    public static final class BinaryHeap<T> {
        private final List<T> data;
        private final Comparator<? super T> comparator;

        public BinaryHeap(Comparator<? super T> comparator) {
            this.data = new ArrayList<>();
            this.comparator = comparator;
        }

        public BinaryHeap(List<T> values, Comparator<? super T> comparator) {
            this.data = new ArrayList<>(values);
            this.comparator = comparator;
            for (int i = data.size() / 2 - 1; i >= 0; i--) siftDown(i);
        }

        public int size() {
            return data.size();
        }

        public boolean isEmpty() {
            return data.isEmpty();
        }

        public List<T> raw() {
            return Collections.unmodifiableList(data);
        }

        public T top() {
            if (data.isEmpty()) throw new IllegalStateException("empty heap");
            return data.getFirst();
        }

        public void push(T value) {
            data.add(value);
            siftUp(data.size() - 1);
        }

        public T pop() {
            if (data.isEmpty()) throw new IllegalStateException("empty heap");
            T top = data.getFirst();
            T last = data.removeLast();
            if (!data.isEmpty()) {
                data.set(0, last);
                siftDown(0);
            }
            return top;
        }

        private boolean before(int a, int b) {
            return comparator.compare(data.get(a), data.get(b)) < 0;
        }

        private void swap(int a, int b) {
            T t = data.get(a);
            data.set(a, data.get(b));
            data.set(b, t);
        }

        private void siftUp(int i) {
            while (i > 0) {
                int parent = (i - 1) / 2;
                if (!before(i, parent)) return;
                swap(i, parent);
                i = parent;
            }
        }

        private void siftDown(int i) {
            while (true) {
                int best = i;
                int left = 2 * i + 1;
                int right = left + 1;
                if (left < data.size() && before(left, best)) best = left;
                if (right < data.size() && before(right, best)) best = right;
                if (best == i) return;
                swap(i, best);
                i = best;
            }
        }
    }

    public static final class RunningMedian {
        private final BinaryHeap<Long> lower = new BinaryHeap<>(Comparator.reverseOrder());
        private final BinaryHeap<Long> upper = new BinaryHeap<>(Comparator.naturalOrder());

        public void add(long x) {
            if (lower.isEmpty() || x <= lower.top()) {
                lower.push(x);
            } else {
                upper.push(x);
            }
            if (lower.size() > upper.size() + 1) upper.push(lower.pop());
            if (upper.size() > lower.size()) lower.push(upper.pop());
        }

        public long lowerMedian() {
            if (lower.isEmpty()) throw new IllegalStateException("no values");
            return lower.top();
        }

        public double median() {
            if (lower.isEmpty()) throw new IllegalStateException("no values");
            if (lower.size() > upper.size()) return lower.top();
            return (lower.top() + (double) upper.top()) / 2;
        }

        public int size() {
            return lower.size() + upper.size();
        }
    }

    private record Entry(long value, int list, int index) {
    }

    public static List<Long> kLargest(long[] a, int k) {
        BinaryHeap<Long> heap = new BinaryHeap<>(Comparator.naturalOrder());
        for (long x : a) {
            if (heap.size() < k) {
                heap.push(x);
            } else if (k > 0 && x > heap.top()) {
                heap.pop();
                heap.push(x);
            }
        }
        List<Long> result = new ArrayList<>();
        while (!heap.isEmpty()) result.add(heap.pop());
        Collections.reverse(result);
        return result;
    }

    public static List<Long> mergeKSorted(List<long[]> lists) {
        BinaryHeap<Entry> heap = new BinaryHeap<>(Comparator.comparingLong(Entry::value).thenComparingInt(Entry::list));
        for (int i = 0; i < lists.size(); i++) {
            if (lists.get(i).length > 0) heap.push(new Entry(lists.get(i)[0], i, 0));
        }
        List<Long> merged = new ArrayList<>();
        while (!heap.isEmpty()) {
            Entry e = heap.pop();
            merged.add(e.value());
            long[] list = lists.get(e.list());
            if (e.index() + 1 < list.length) heap.push(new Entry(list[e.index() + 1], e.list(), e.index() + 1));
        }
        return merged;
    }

    public static long minMergeCost(long[] sizes) {
        List<Long> values = new ArrayList<>();
        for (long s : sizes) values.add(s);
        BinaryHeap<Long> heap = new BinaryHeap<>(values, Comparator.naturalOrder());
        long total = 0;
        while (heap.size() > 1) {
            long merged = heap.pop() + heap.pop();
            total += merged;
            heap.push(merged);
        }
        return total;
    }
}
