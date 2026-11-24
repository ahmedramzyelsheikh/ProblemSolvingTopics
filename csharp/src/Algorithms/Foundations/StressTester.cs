namespace ProblemSolving.Algorithms.Foundations;

public static class StressTester
{
    public static bool TryFindCounterexample<TInput, TOutput>(
        Func<Random, int, TInput> generate,
        Func<TInput, TOutput> fast,
        Func<TInput, TOutput> brute,
        int iterations,
        int seed,
        out TInput? counterexample)
    {
        var random = new Random(seed);
        var comparer = EqualityComparer<TOutput>.Default;
        for (var iteration = 0; iteration < iterations; iteration++)
        {
            var input = generate(random, iteration);
            if (!comparer.Equals(fast(input), brute(input)))
            {
                counterexample = input;
                return true;
            }
        }
        counterexample = default;
        return false;
    }
}
