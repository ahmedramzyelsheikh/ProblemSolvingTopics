package algorithms.lineards;

import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.Deque;
import java.util.List;

public final class QueuesAndDeques {

    private QueuesAndDeques() {
    }

    public static final class RingDeque<T> {
        private Object[] data = new Object[0];
        private int head;
        private int size;

        public int size() {
            return size;
        }

        public boolean isEmpty() {
            return size == 0;
        }

        public void pushBack(T value) {
            growIfFull();
            data[(head + size) % data.length] = value;
            size++;
        }

        public void pushFront(T value) {
            growIfFull();
            head = (head + data.length - 1) % data.length;
            data[head] = value;
            size++;
        }

        public T popFront() {
            if (size == 0) throw new IllegalStateException("empty deque");
            T value = at(head);
            data[head] = null;
            head = (head + 1) % data.length;
            size--;
            return value;
        }

        public T popBack() {
            if (size == 0) throw new IllegalStateException("empty deque");
            size--;
            int index = (head + size) % data.length;
            T value = at(index);
            data[index] = null;
            return value;
        }

        public T front() {
            if (size == 0) throw new IllegalStateException("empty deque");
            return at(head);
        }

        public T back() {
            if (size == 0) throw new IllegalStateException("empty deque");
            return at((head + size - 1) % data.length);
        }

        public T get(int index) {
            if (index < 0 || index >= size) throw new IndexOutOfBoundsException(index);
            return at((head + index) % data.length);
        }

        @SuppressWarnings("unchecked")
        private T at(int physical) {
            return (T) data[physical];
        }

        private void growIfFull() {
            if (size < data.length) return;
            Object[] bigger = new Object[data.length == 0 ? 4 : data.length * 2];
            for (int i = 0; i < size; i++) bigger[i] = data[(head + i) % data.length];
            data = bigger;
            head = 0;
        }
    }

    public static final class QueueFromStacks<T> {
        private final Deque<T> in = new ArrayDeque<>();
        private final Deque<T> out = new ArrayDeque<>();
        private long transfers;

        public void enqueue(T value) {
            in.push(value);
        }

        public T dequeue() {
            refill();
            return out.pop();
        }

        public T peek() {
            refill();
            return out.peek();
        }

        public int size() {
            return in.size() + out.size();
        }

        public long transfers() {
            return transfers;
        }

        private void refill() {
            if (!out.isEmpty()) return;
            if (in.isEmpty()) throw new IllegalStateException("empty queue");
            while (!in.isEmpty()) {
                out.push(in.pop());
                transfers++;
            }
        }
    }

    public static final class MinQueue {
        private final Deque<long[]> in = new ArrayDeque<>();
        private final Deque<long[]> out = new ArrayDeque<>();

        public void enqueue(long value) {
            in.push(new long[] {value, in.isEmpty() ? value : Math.min(value, in.peek()[1])});
        }

        public long dequeue() {
            if (out.isEmpty()) {
                if (in.isEmpty()) throw new IllegalStateException("empty queue");
                while (!in.isEmpty()) {
                    long value = in.pop()[0];
                    out.push(new long[] {value, out.isEmpty() ? value : Math.min(value, out.peek()[1])});
                }
            }
            return out.pop()[0];
        }

        public long min() {
            if (in.isEmpty() && out.isEmpty()) throw new IllegalStateException("empty queue");
            if (in.isEmpty()) return out.peek()[1];
            if (out.isEmpty()) return in.peek()[1];
            return Math.min(in.peek()[1], out.peek()[1]);
        }

        public int size() {
            return in.size() + out.size();
        }
    }

    public static List<Integer> josephusOrder(int n, int k) {
        if (n < 0 || k <= 0) throw new IllegalArgumentException("need n >= 0 and k > 0");
        RingDeque<Integer> circle = new RingDeque<>();
        for (int i = 1; i <= n; i++) circle.pushBack(i);
        List<Integer> order = new ArrayList<>(n);
        while (!circle.isEmpty()) {
            int skips = (k - 1) % circle.size();
            for (int s = 0; s < skips; s++) circle.pushBack(circle.popFront());
            order.add(circle.popFront());
        }
        return order;
    }
}
