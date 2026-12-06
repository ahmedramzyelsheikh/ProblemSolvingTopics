package algorithms.gametheory;

import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;

import algorithms.gametheory.GameStates.Outcome;
import java.util.ArrayList;
import java.util.Collections;
import java.util.HashMap;
import java.util.List;
import java.util.Map;
import java.util.Random;
import java.util.stream.IntStream;
import org.junit.jupiter.api.Test;

class SpragueGrundyTest {

    private static boolean brutePair(int a, int b, int[] moves, Map<Long, Boolean> memo) {
        long key = a * 1000L + b;
        Boolean known = memo.get(key);
        if (known != null) return known;
        boolean win = false;
        for (int m : moves) {
            if (m <= a && !brutePair(a - m, b, moves, memo)) win = true;
            if (m <= b && !brutePair(a, b - m, moves, memo)) win = true;
        }
        memo.put(key, win);
        return win;
    }

    private static boolean bruteSplit(List<Integer> heaps, Map<List<Integer>, Boolean> memo) {
        List<Integer> sorted = new ArrayList<>(heaps);
        Collections.sort(sorted);
        Boolean known = memo.get(sorted);
        if (known != null) return known;
        boolean win = false;
        for (int i = 0; i < sorted.size() && !win; i++) {
            for (int a = 1; 2 * a < sorted.get(i) && !win; a++) {
                List<Integer> next = new ArrayList<>(sorted);
                next.set(i, a);
                next.add(sorted.get(i) - a);
                win = !bruteSplit(next, memo);
            }
        }
        memo.put(sorted, win);
        return win;
    }

    @Test
    void mexAndSimpleGames() {
        assertEquals(0, SpragueGrundy.mex(List.of()));
        assertEquals(2, SpragueGrundy.mex(List.of(0, 1, 3)));
        assertArrayEquals(new int[] {0, 1, 2, 3, 0, 1, 2, 3, 0}, SpragueGrundy.subtraction(8, new int[] {1, 2, 3}));
        assertArrayEquals(new int[] {0, 0, 0, 1, 0, 2, 1, 0, 2}, SpragueGrundy.splitGame(8));
    }

    @Test
    void zeroMeansLosingAndSumsFollowXor() {
        Random random = new Random(13201);
        for (int iteration = 0; iteration < 60; iteration++) {
            int[] moves = IntStream.rangeClosed(1, 5).filter(m -> random.nextBoolean()).toArray();
            int[] g = SpragueGrundy.subtraction(15, moves);
            boolean[] win = GameStates.subtractionGame(15, moves);
            for (int i = 0; i <= 15; i++) assertEquals(win[i], g[i] != 0);
            Map<Long, Boolean> memo = new HashMap<>();
            for (int a = 0; a <= 15; a++) {
                for (int b = 0; b <= 15; b++) assertEquals(brutePair(a, b, moves, memo), SpragueGrundy.sumFirstPlayerWins(g[a], g[b]));
            }
        }
    }

    @Test
    void randomDagsAndGrundysGame() {
        Random random = new Random(13202);
        for (int iteration = 0; iteration < 300; iteration++) {
            int n = 1 + random.nextInt(15);
            List<List<Integer>> moves = new ArrayList<>();
            for (int v = 0; v < n; v++) {
                List<Integer> list = new ArrayList<>();
                for (int u = 0; u < v; u++) {
                    if (random.nextInt(3) == 0) list.add(u);
                }
                moves.add(list);
            }
            int[] g = SpragueGrundy.ofDag(moves);
            for (int v = 0; v < n; v++) {
                List<Integer> options = new ArrayList<>();
                for (int u : moves.get(v)) options.add(g[u]);
                assertEquals(SpragueGrundy.mex(options), g[v]);
            }
            Outcome[] outcome = GameStates.retrogradeAnalysis(moves);
            for (int v = 0; v < n; v++) assertEquals(outcome[v] == Outcome.WIN, g[v] != 0);
        }
        int[] split = SpragueGrundy.splitGame(14);
        Map<List<Integer>, Boolean> memo = new HashMap<>();
        for (int a = 1; a <= 14; a++) {
            assertEquals(bruteSplit(List.of(a), memo), split[a] != 0);
            for (int b = 1; b <= 9; b++) assertEquals(bruteSplit(List.of(a, b), memo), SpragueGrundy.sumFirstPlayerWins(split[a], split[b]));
        }
    }
}
