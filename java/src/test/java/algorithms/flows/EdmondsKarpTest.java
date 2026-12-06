package algorithms.flows;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class EdmondsKarpTest {

    @Test
    void textbookNetwork() {
        FlowNetwork g = new FlowNetwork(6);
        g.addEdge(0, 1, 16);
        g.addEdge(0, 2, 13);
        g.addEdge(1, 2, 10);
        g.addEdge(2, 1, 4);
        g.addEdge(1, 3, 12);
        g.addEdge(3, 2, 9);
        g.addEdge(2, 4, 14);
        g.addEdge(4, 3, 7);
        g.addEdge(3, 5, 20);
        g.addEdge(4, 5, 4);
        assertEquals(23, EdmondsKarp.maxFlow(g, 0, 5));
        assertEquals(0, EdmondsKarp.maxFlow(g, 0, 5));
    }

    @Test
    void equalsMinimumCutAndDecomposes() {
        Random random = new Random(11001);
        for (int iteration = 0; iteration < 300; iteration++) {
            int n = 2 + random.nextInt(6);
            List<FlowTestHelpers.Edge> edges = FlowTestHelpers.randomEdges(random, n, random.nextInt(14), 5);
            FlowNetwork g = new FlowNetwork(n);
            for (FlowTestHelpers.Edge e : edges) g.addEdge(e.u(), e.v(), e.c());
            long value = EdmondsKarp.maxFlow(g, 0, n - 1);
            assertEquals(FlowTestHelpers.bruteMinCut(n, edges, 0, n - 1), value);
            FlowTestHelpers.checkValidFlow(g, 0, n - 1, value);
            long decomposed = 0;
            for (EdmondsKarp.PathFlow p : EdmondsKarp.decompose(g, 0, n - 1)) {
                assertTrue(p.amount() > 0);
                assertEquals(0, p.path().get(0));
                assertEquals(n - 1, p.path().get(p.path().size() - 1));
                decomposed += p.amount();
            }
            assertEquals(value, decomposed);
        }
    }
}
