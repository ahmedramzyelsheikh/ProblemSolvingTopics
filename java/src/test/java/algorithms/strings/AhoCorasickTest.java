package algorithms.strings;

import static algorithms.strings.StringHashTest.randomString;
import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;

import java.util.ArrayList;
import java.util.Comparator;
import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class AhoCorasickTest {

    private static List<String> sorted(List<int[]> pairs) {
        List<int[]> copy = new ArrayList<>(pairs);
        copy.sort(Comparator.<int[]>comparingInt(p -> p[0]).thenComparingInt(p -> p[1]));
        List<String> out = new ArrayList<>();
        for (int[] p : copy) out.add(p[0] + ":" + p[1]);
        return out;
    }

    @Test
    void classicExample() {
        AhoCorasick ac = new AhoCorasick();
        for (String p : new String[] {"he", "she", "his", "hers"}) ac.add(p);
        ac.build();
        assertArrayEquals(new long[] {2, 2, 1, 1}, ac.countOccurrences("ushershishe"));
        assertEquals(List.of("1:1", "2:0", "2:3"), sorted(ac.findAll("ushers")));
    }

    @Test
    void countsAndPositionsMatchBruteForce() {
        Random random = new Random(5001);
        for (int iteration = 0; iteration < 300; iteration++) {
            int alphabet = 2 + random.nextInt(2);
            AhoCorasick ac = new AhoCorasick(alphabet, 'a');
            List<String> patterns = new ArrayList<>();
            int count = 1 + random.nextInt(8);
            for (int k = 0; k < count; k++) {
                String p = randomString(random, 1 + random.nextInt(4), alphabet);
                patterns.add(p);
                ac.add(p);
            }
            ac.build();
            String text = randomString(random, random.nextInt(50), alphabet);
            long[] counts = ac.countOccurrences(text);
            List<int[]> expected = new ArrayList<>();
            for (int id = 0; id < patterns.size(); id++) {
                long occurrences = 0;
                for (int i = 0; i + patterns.get(id).length() <= text.length(); i++) {
                    if (!text.startsWith(patterns.get(id), i)) continue;
                    occurrences++;
                    expected.add(new int[] {i, id});
                }
                assertEquals(occurrences, counts[id]);
            }
            assertEquals(sorted(expected), sorted(ac.findAll(text)));
        }
    }

    @Test
    void dpOverTheAutomatonCountsAvoidingStrings() {
        Random random = new Random(5002);
        for (int iteration = 0; iteration < 100; iteration++) {
            AhoCorasick ac = new AhoCorasick(2, 'a');
            List<String> patterns = new ArrayList<>();
            int count = 1 + random.nextInt(3);
            for (int k = 0; k < count; k++) {
                String p = randomString(random, 1 + random.nextInt(4), 2);
                patterns.add(p);
                ac.add(p);
            }
            ac.build();
            int length = random.nextInt(11);
            long[] ways = new long[ac.size()];
            ways[0] = 1;
            for (int step = 0; step < length; step++) {
                long[] next = new long[ac.size()];
                for (int v = 0; v < ac.size(); v++) {
                    for (char c : new char[] {'a', 'b'}) {
                        int u = ac.go(v, c);
                        if (ac.matches(u) == 0) next[u] += ways[v];
                    }
                }
                ways = next;
            }
            long total = 0;
            for (long w : ways) total += w;
            long expected = 0;
            for (int mask = 0; mask < (1 << length); mask++) {
                StringBuilder s = new StringBuilder();
                for (int i = 0; i < length; i++) s.append((mask >> i & 1) == 1 ? 'b' : 'a');
                boolean clean = true;
                for (String p : patterns) clean &= !s.toString().contains(p);
                if (clean) expected++;
            }
            assertEquals(expected, total);
        }
    }
}
