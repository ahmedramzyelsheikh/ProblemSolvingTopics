#pragma once

#include <cstdint>
#include <optional>
#include <random>
#include <utility>

namespace ps::foundations {

template <class Generate, class Fast, class Brute>
auto find_counterexample(Generate generate, Fast fast, Brute brute, int iterations, std::uint64_t seed)
    -> std::optional<decltype(generate(std::declval<std::mt19937_64&>(), 0))> {
    std::mt19937_64 rng(seed);
    for (int iteration = 0; iteration < iterations; ++iteration) {
        auto input = generate(rng, iteration);
        if (fast(input) != brute(input)) return input;
    }
    return std::nullopt;
}

}
