package algorithms.gametheory;

import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;

import algorithms.gametheory.GameStates.Outcome;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class GameStatesTest {

    private static boolean bruteSubtraction(int n, int[] moves) {
        for (int m : moves) {
            if (m <= n && !bruteSubtraction(n - m, moves)) return true;
        }
        return false;
    }

    private static Outcome[] fixedPoint(List<List<Integer>> moves) {
        Outcome[] value = new Outcome[moves.size()];
        Arrays.fill(value, Outcome.DRAW);
        boolean changed = true;
        while (changed) {
            changed = false;
            for (int v = 0; v < moves.size(); v++) {
                if (value[v] != Outcome.DRAW) continue;
                boolean anyLose = false;
                boolean allWin = true;
                for (int u : moves.get(v)) {
                    anyLose |= value[u] == Outcome.LOSE;
                    allWin &= value[u] == Outcome.WIN;
                }
                if (anyLose) value[v] = Outcome.WIN;
                else if (allWin) value[v] = Outcome.LOSE;
                changed |= value[v] != Outcome.DRAW;
            }
        }
        return value;
    }

    @Test
    void subtractionGames() {
        boolean[] take123 = GameStates.subtractionGame(12, new int[] {1, 2, 3});
        for (int i = 0; i <= 12; i++) assertEquals(i % 4 != 0, take123[i]);
        Random random = new Random(13001);
        for (int iteration = 0; iteration < 100; iteration++) {
            int[] moves = java.util.stream.IntStream.rangeClosed(1, 6).filter(m -> random.nextBoolean()).toArray();
            boolean[] win = GameStates.subtractionGame(20, moves);
            for (int i = 0; i <= 20; i++) assertEquals(bruteSubtraction(i, moves), win[i]);
        }
    }

    @Test
    void retrogradeMatchesFixedPoint() {
        List<List<Integer>> example = List.of(List.of(1), List.of(2), List.of(0, 3), List.of(), List.of(4));
        assertArrayEquals(new Outcome[] {Outcome.WIN, Outcome.LOSE, Outcome.WIN, Outcome.LOSE, Outcome.DRAW}, GameStates.retrogradeAnalysis(example));
        Random random = new Random(13002);
        for (int iteration = 0; iteration < 500; iteration++) {
            int n = 1 + random.nextInt(12);
            List<List<Integer>> moves = new ArrayList<>();
            for (int v = 0; v < n; v++) moves.add(new ArrayList<>());
            int m = random.nextInt(25);
            for (int i = 0; i < m; i++) moves.get(random.nextInt(n)).add(random.nextInt(n));
            assertArrayEquals(fixedPoint(moves), GameStates.retrogradeAnalysis(moves));
        }
    }
}
