package algorithms.geometry;

/** Integer point / vector; with coordinates up to 1e9 cross and dot products fit in 64 bits. */
public record Point(long x, long y) implements Comparable<Point> {

    public Point add(Point o) {
        return new Point(x + o.x, y + o.y);
    }

    public Point subtract(Point o) {
        return new Point(x - o.x, y - o.y);
    }

    public Point multiply(long k) {
        return new Point(x * k, y * k);
    }

    @Override
    public int compareTo(Point o) {
        return x != o.x ? Long.compare(x, o.x) : Long.compare(y, o.y);
    }
}
