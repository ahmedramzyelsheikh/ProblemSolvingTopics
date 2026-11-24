package algorithms.foundations;

import java.util.Objects;
import java.util.Optional;
import java.util.Random;
import java.util.function.BiFunction;
import java.util.function.Function;

public final class StressTester {

    private StressTester() {
    }

    public static <I, O> Optional<I> findCounterexample(
            BiFunction<Random, Integer, I> generate,
            Function<I, O> fast,
            Function<I, O> brute,
            int iterations,
            long seed) {
        Random random = new Random(seed);
        for (int iteration = 0; iteration < iterations; iteration++) {
            I input = generate.apply(random, iteration);
            if (!Objects.equals(fast.apply(input), brute.apply(input))) return Optional.of(input);
        }
        return Optional.empty();
    }
}
