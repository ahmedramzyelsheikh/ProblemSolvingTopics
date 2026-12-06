package algorithms.strings;

import static algorithms.strings.StringHashTest.randomString;
import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;

import java.util.ArrayList;
import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class ZFunctionTest {

    private static int commonPrefix(String a, String b) {
        int k = 0;
        while (k < a.length() && k < b.length() && a.charAt(k) == b.charAt(k)) k++;
        return k;
    }

    @Test
    void zFunctionMatchesTheDefinition() {
        assertArrayEquals(new int[] {7, 2, 1, 0, 2, 1, 0}, ZFunction.compute("aaabaab"));
        assertEquals(0, ZFunction.compute("").length);
        Random random = new Random(3001);
        for (int iteration = 0; iteration < 300; iteration++) {
            String s = randomString(random, 1 + random.nextInt(40), 2);
            int[] z = ZFunction.compute(s);
            for (int i = 0; i < s.length(); i++) assertEquals(commonPrefix(s, s.substring(i)), z[i]);
        }
    }

    @Test
    void searchMatchLengthsAndFullPeriods() {
        assertEquals(List.of(0, 2, 4), ZFunction.search("abababa", "aba"));
        assertEquals(3, ZFunction.smallestFullPeriod("abcabcabc"));
        assertEquals(7, ZFunction.smallestFullPeriod("abcabca"));
        Random random = new Random(3002);
        for (int iteration = 0; iteration < 300; iteration++) {
            String text = randomString(random, random.nextInt(40), 2);
            String pattern = randomString(random, 1 + random.nextInt(4), 2);
            List<Integer> expected = new ArrayList<>();
            for (int i = 0; i + pattern.length() <= text.length(); i++) {
                if (text.startsWith(pattern, i)) expected.add(i);
            }
            assertEquals(expected, ZFunction.search(text, pattern));
            int[] lengths = ZFunction.matchLengths(text, pattern);
            assertEquals(text.length(), lengths.length);
            for (int i = 0; i < text.length(); i++) assertEquals(commonPrefix(pattern, text.substring(i)), lengths[i]);

            String block = randomString(random, 1 + random.nextInt(4), 2);
            String s = block.repeat(1 + random.nextInt(4));
            int expectedPeriod = s.length();
            for (int p = s.length(); p >= 1; p--) {
                if (s.length() % p != 0) continue;
                boolean ok = true;
                for (int i = p; i < s.length(); i++) ok &= s.charAt(i) == s.charAt(i - p);
                if (ok) expectedPeriod = p;
            }
            assertEquals(expectedPeriod, ZFunction.smallestFullPeriod(s));
        }
    }
}
