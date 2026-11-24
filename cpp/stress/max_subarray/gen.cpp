#include <cstdlib>
#include <iostream>
#include <random>

int main(int argc, char** argv) {
    const unsigned long long seed = argc > 1 ? std::strtoull(argv[1], nullptr, 10) : 1;
    std::mt19937_64 rng(seed);
    const int n = 1 + static_cast<int>(rng() % 8);
    std::cout << n << '\n';
    for (int i = 0; i < n; ++i) {
        std::cout << static_cast<long long>(rng() % 21) - 10 << (i + 1 < n ? ' ' : '\n');
    }
    return 0;
}
