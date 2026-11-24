package algorithms.coretechniques;

import java.util.Arrays;
import java.util.List;
import java.util.NoSuchElementException;

public final class CoordinateCompression {

    public record Rectangle(long x1, long y1, long x2, long y2) {
    }

    public static final class Compressor {
        private final long[] values;

        public Compressor(long[] input) {
            values = Arrays.stream(input).sorted().distinct().toArray();
        }

        public int size() {
            return values.length;
        }

        public int indexOf(long x) {
            int index = countLess(x);
            if (index == values.length || values[index] != x) throw new NoSuchElementException("value was not compressed");
            return index;
        }

        public int countLess(long x) {
            return BinarySearch.lowerBound(values, x);
        }

        public long valueAt(int index) {
            return values[index];
        }
    }

    private CoordinateCompression() {
    }

    public static int[] compress(long[] a) {
        Compressor compressor = new Compressor(a);
        int[] ranks = new int[a.length];
        for (int i = 0; i < a.length; i++) ranks[i] = compressor.indexOf(a[i]);
        return ranks;
    }

    public static long unionArea(List<Rectangle> rectangles) {
        long[] xs = new long[2 * rectangles.size()];
        long[] ys = new long[2 * rectangles.size()];
        for (int i = 0; i < rectangles.size(); i++) {
            Rectangle r = rectangles.get(i);
            if (r.x1() >= r.x2() || r.y1() >= r.y2()) throw new IllegalArgumentException("empty rectangle");
            xs[2 * i] = r.x1();
            xs[2 * i + 1] = r.x2();
            ys[2 * i] = r.y1();
            ys[2 * i + 1] = r.y2();
        }
        Compressor cx = new Compressor(xs);
        Compressor cy = new Compressor(ys);
        if (cx.size() == 0) return 0;
        int[][] cover = new int[cx.size() + 1][cy.size() + 1];
        for (Rectangle r : rectangles) {
            int a = cx.indexOf(r.x1());
            int b = cx.indexOf(r.x2());
            int c = cy.indexOf(r.y1());
            int d = cy.indexOf(r.y2());
            cover[a][c]++;
            cover[a][d]--;
            cover[b][c]--;
            cover[b][d]++;
        }
        long area = 0;
        for (int i = 0; i + 1 < cx.size(); i++) {
            for (int j = 0; j + 1 < cy.size(); j++) {
                if (i > 0) cover[i][j] += cover[i - 1][j];
                if (j > 0) cover[i][j] += cover[i][j - 1];
                if (i > 0 && j > 0) cover[i][j] -= cover[i - 1][j - 1];
                if (cover[i][j] > 0) area += (cx.valueAt(i + 1) - cx.valueAt(i)) * (cy.valueAt(j + 1) - cy.valueAt(j));
            }
        }
        return area;
    }
}
