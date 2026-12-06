package algorithms.geometry;

import java.util.List;

public final class Vectors {

    private Vectors() {
    }

    public static long dot(Point a, Point b) {
        return a.x() * b.x() + a.y() * b.y();
    }

    /** z-component of a × b: positive when b is counter-clockwise from a. */
    public static long cross(Point a, Point b) {
        return a.x() * b.y() - a.y() * b.x();
    }

    /** cross(b − a, c − a): twice the signed area of triangle abc. */
    public static long cross(Point a, Point b, Point c) {
        return cross(b.subtract(a), c.subtract(a));
    }

    public static long norm2(Point a) {
        return dot(a, a);
    }

    /** 1 if a → b → c turns left, −1 if right, 0 if collinear. */
    public static int orientation(Point a, Point b, Point c) {
        return Long.signum(cross(a, b, c));
    }

    /** Sorts by atan2(y, x) in (−π, π], the origin counting as 0, exactly (no floating point). */
    public static void sortByArgument(List<Point> points) {
        points.sort((a, b) -> {
            int ga = group(a);
            int gb = group(b);
            if (ga != gb) return Integer.compare(ga, gb);
            return -Long.signum(cross(a, b));
        });
    }

    private static int group(Point p) {
        if (p.y() < 0) return 0;
        if (p.y() == 0 && p.x() >= 0) return 1;
        if (p.y() > 0) return 2;
        return 3;
    }

    /** Distance from p to the infinite line through a and b (a ≠ b). */
    public static double distanceToLine(Point p, Point a, Point b) {
        return Math.abs((double) cross(a, b, p)) / Math.sqrt((double) norm2(b.subtract(a)));
    }
}
