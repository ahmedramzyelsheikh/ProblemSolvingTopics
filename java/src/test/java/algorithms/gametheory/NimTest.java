package algorithms.gametheory;

import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.Arrays;
import java.util.HashMap;
import java.util.Map;
import java.util.Random;
import org.junit.jupiter.api.Test;

class NimTest {

    private final Map<String, Boolean> nimMemo = new HashMap<>();
    private final Map<String, Boolean> stairMemo = new HashMap<>();

    private boolean bruteNim(long[] heaps) {
        String key = Arrays.toString(heaps);
        Boolean known = nimMemo.get(key);
        if (known != null) return known;
        boolean win = false;
        for (int i = 0; i < heaps.length && !win; i++) {
            for (long take = 1; take <= heaps[i] && !win; take++) {
                long[] next = heaps.clone();
                next[i] -= take;
                win = !bruteNim(next);
            }
        }
        nimMemo.put(key, win);
        return win;
    }

    private boolean bruteStaircase(long[] stairs) {
        String key = Arrays.toString(stairs);
        Boolean known = stairMemo.get(key);
        if (known != null) return known;
        boolean win = false;
        for (int k = 1; k < stairs.length && !win; k++) {
            for (long take = 1; take <= stairs[k] && !win; take++) {
                long[] next = stairs.clone();
                next[k] -= take;
                next[k - 1] += take;
                win = !bruteStaircase(next);
            }
        }
        stairMemo.put(key, win);
        return win;
    }

    @Test
    void boutonAndWinningMoves() {
        assertEquals(2, Nim.nimSum(new long[] {3, 4, 5}));
        assertFalse(Nim.firstPlayerWins(new long[] {1, 2, 3}));
        assertArrayEquals(new long[] {0, 1}, Nim.winningMove(new long[] {3, 4, 5}));
        Random random = new Random(13101);
        for (int iteration = 0; iteration < 500; iteration++) {
            long[] heaps = new long[1 + random.nextInt(4)];
            for (int i = 0; i < heaps.length; i++) heaps[i] = random.nextInt(6);
            boolean expected = bruteNim(heaps);
            assertEquals(expected, Nim.firstPlayerWins(heaps));
            long[] move = Nim.winningMove(heaps);
            assertEquals(expected, move != null);
            if (move == null) continue;
            long[] next = heaps.clone();
            assertTrue(move[1] < next[(int) move[0]]);
            next[(int) move[0]] = move[1];
            assertFalse(bruteNim(next));
        }
    }

    @Test
    void staircaseIsNimOnEvenStairs() {
        Random random = new Random(13102);
        for (int iteration = 0; iteration < 300; iteration++) {
            long[] stairs = new long[1 + random.nextInt(4)];
            for (int i = 0; i < stairs.length; i++) stairs[i] = random.nextInt(4);
            assertEquals(bruteStaircase(stairs), Nim.staircaseFirstPlayerWins(stairs));
        }
    }
}
