package algorithms.geometry;

import java.util.List;

public final class PointInPolygon {

    /** Where a point lies relative to a polygon. */
    public enum Location { OUTSIDE, BOUNDARY, INSIDE }

    private PointInPolygon() {
    }

    /** Crossing number (ray to the right), exact for integers, O(n), any simple polygon. */
    public static Location locate(List<Point> polygon, Point p) {
        boolean inside = false;
        int n = polygon.size();
        for (int i = 0; i < n; i++) {
            Point a = polygon.get(i);
            Point b = polygon.get((i + 1) % n);
            if (Segments.onSegment(p, a, b)) return Location.BOUNDARY;
            if ((a.y() > p.y()) != (b.y() > p.y()) && (Vectors.cross(a, b, p) > 0) == (b.y() > a.y())) inside = !inside;
        }
        return inside ? Location.INSIDE : Location.OUTSIDE;
    }

    /** How many times the closed polyline winds counter-clockwise around p (p not on it). */
    public static int windingNumber(List<Point> polygon, Point p) {
        int winding = 0;
        int n = polygon.size();
        for (int i = 0; i < n; i++) {
            Point a = polygon.get(i);
            Point b = polygon.get((i + 1) % n);
            if (a.y() <= p.y()) {
                if (b.y() > p.y() && Vectors.cross(a, b, p) > 0) winding++;
            } else if (b.y() <= p.y() && Vectors.cross(a, b, p) < 0) {
                winding--;
            }
        }
        return winding;
    }

    /** O(log n) location in a strictly convex counter-clockwise polygon: binary search the fan around vertex 0. */
    public static Location locateConvex(List<Point> p, Point q) {
        int n = p.size();
        if (n == 1) return q.equals(p.get(0)) ? Location.BOUNDARY : Location.OUTSIDE;
        if (n == 2) return Segments.onSegment(q, p.get(0), p.get(1)) ? Location.BOUNDARY : Location.OUTSIDE;
        long first = Vectors.cross(p.get(0), p.get(1), q);
        long last = Vectors.cross(p.get(0), p.get(n - 1), q);
        if (first == 0) return Segments.onSegment(q, p.get(0), p.get(1)) ? Location.BOUNDARY : Location.OUTSIDE;
        if (last == 0) return Segments.onSegment(q, p.get(0), p.get(n - 1)) ? Location.BOUNDARY : Location.OUTSIDE;
        if (first < 0 || last > 0) return Location.OUTSIDE;
        int low = 1;
        int high = n - 1;
        while (high - low > 1) {
            int mid = (low + high) / 2;
            if (Vectors.cross(p.get(0), p.get(mid), q) > 0) low = mid;
            else high = mid;
        }
        long side = Vectors.cross(p.get(low), p.get(low + 1), q);
        if (side > 0) return Location.INSIDE;
        return side == 0 ? Location.BOUNDARY : Location.OUTSIDE;
    }
}
