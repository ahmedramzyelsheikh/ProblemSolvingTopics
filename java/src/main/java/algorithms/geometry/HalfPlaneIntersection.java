package algorithms.geometry;

import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.Comparator;
import java.util.Deque;
import java.util.Iterator;
import java.util.List;

public final class HalfPlaneIntersection {

    private static final double EPS = 1e-9;

    /** A floating-point point / vector. */
    public record PointD(double x, double y) {
        PointD add(PointD o) {
            return new PointD(x + o.x, y + o.y);
        }

        PointD subtract(PointD o) {
            return new PointD(x - o.x, y - o.y);
        }

        PointD multiply(double k) {
            return new PointD(x * k, y * k);
        }
    }

    /** The half-plane to the left of the directed line through p with direction d. */
    public record HalfPlane(PointD p, PointD d) {
        boolean out(PointD r) {
            return cross(d, r.subtract(p)) < -EPS;
        }

        double angle() {
            return Math.atan2(d.y(), d.x());
        }
    }

    private HalfPlaneIntersection() {
    }

    public static double cross(PointD a, PointD b) {
        return a.x() * b.y() - a.y() * b.x();
    }

    static double dot(PointD a, PointD b) {
        return a.x() * b.x() + a.y() * b.y();
    }

    public static PointD lineIntersection(HalfPlane a, HalfPlane b) {
        double t = cross(b.p().subtract(a.p()), b.d()) / cross(a.d(), b.d());
        return a.p().add(a.d().multiply(t));
    }

    /** Intersection of half-planes clipped to [−bound, bound]², O(n log n): the region counter-clockwise, or empty. */
    public static List<PointD> solve(List<HalfPlane> input, double bound) {
        PointD[] corners = {new PointD(-bound, -bound), new PointD(bound, -bound), new PointD(bound, bound), new PointD(-bound, bound)};
        List<HalfPlane> planes = new ArrayList<>(input);
        for (int i = 0; i < 4; i++) planes.add(new HalfPlane(corners[i], corners[(i + 1) % 4].subtract(corners[i])));
        planes.sort(Comparator.comparingDouble(HalfPlane::angle));
        Deque<HalfPlane> dq = new ArrayDeque<>();
        for (HalfPlane h : planes) {
            while (dq.size() > 1 && h.out(lineIntersection(dq.peekLast(), secondLast(dq)))) dq.pollLast();
            while (dq.size() > 1 && h.out(lineIntersection(dq.peekFirst(), second(dq)))) dq.pollFirst();
            if (!dq.isEmpty() && Math.abs(cross(h.d(), dq.peekLast().d())) < EPS) {
                if (dot(h.d(), dq.peekLast().d()) < 0) return new ArrayList<>();
                if (h.out(dq.peekLast().p())) dq.pollLast();
                else continue;
            }
            dq.addLast(h);
        }
        while (dq.size() > 2 && dq.peekFirst().out(lineIntersection(dq.peekLast(), secondLast(dq)))) dq.pollLast();
        while (dq.size() > 2 && dq.peekLast().out(lineIntersection(dq.peekFirst(), second(dq)))) dq.pollFirst();
        if (dq.size() < 3) return new ArrayList<>();
        List<HalfPlane> list = new ArrayList<>(dq);
        List<PointD> polygon = new ArrayList<>();
        for (int i = 0; i < list.size(); i++) polygon.add(lineIntersection(list.get(i), list.get((i + 1) % list.size())));
        return area(polygon) < EPS ? new ArrayList<>() : polygon;
    }

    public static double area(List<PointD> polygon) {
        double twice = 0;
        for (int i = 0; i < polygon.size(); i++) twice += cross(polygon.get(i), polygon.get((i + 1) % polygon.size()));
        return Math.abs(twice) / 2;
    }

    private static HalfPlane second(Deque<HalfPlane> dq) {
        Iterator<HalfPlane> it = dq.iterator();
        it.next();
        return it.next();
    }

    private static HalfPlane secondLast(Deque<HalfPlane> dq) {
        Iterator<HalfPlane> it = dq.descendingIterator();
        it.next();
        return it.next();
    }
}
