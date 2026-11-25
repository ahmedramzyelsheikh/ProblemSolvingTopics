#pragma once

#include <cstddef>
#include <stdexcept>
#include <vector>

#include "number_theory/modular.hpp"

namespace ps::math {

class Binomial {
public:
    Binomial(int max_n, long long prime) : p_(prime), factorial_(static_cast<std::size_t>(max_n) + 1), inverse_factorial_(factorial_.size()) {
        if (max_n < 0 || max_n >= prime) throw std::invalid_argument("need 0 <= max_n < p");
        factorial_[0] = 1;
        for (std::size_t i = 1; i < factorial_.size(); ++i) factorial_[i] = factorial_[i - 1] * static_cast<long long>(i) % p_;
        inverse_factorial_.back() = number_theory::mod_inverse_prime(factorial_.back(), p_);
        for (std::size_t i = factorial_.size() - 1; i > 0; --i) inverse_factorial_[i - 1] = inverse_factorial_[i] * static_cast<long long>(i) % p_;
    }

    long long factorial(int n) const { return factorial_.at(static_cast<std::size_t>(n)); }

    long long choose(long long n, long long k) const {
        if (k < 0 || n < 0 || k > n) return 0;
        if (static_cast<std::size_t>(n) >= factorial_.size()) throw std::out_of_range("n exceeds the table");
        return factorial_[static_cast<std::size_t>(n)] * inverse_factorial_[static_cast<std::size_t>(k)] % p_ *
               inverse_factorial_[static_cast<std::size_t>(n - k)] % p_;
    }

    long long arrangements(long long n, long long k) const {
        if (k < 0 || n < 0 || k > n) return 0;
        return factorial_[static_cast<std::size_t>(n)] * inverse_factorial_[static_cast<std::size_t>(n - k)] % p_;
    }

    long long stars_and_bars(long long items, long long boxes) const {
        if (boxes == 0) return items == 0 ? 1 : 0;
        return choose(items + boxes - 1, boxes - 1);
    }

private:
    long long p_;
    std::vector<long long> factorial_;
    std::vector<long long> inverse_factorial_;
};

inline long long binomial_lucas(long long n, long long k, long long p) {
    if (k < 0 || k > n) return 0;
    if (p > 1'000'000) throw std::invalid_argument("Lucas needs a small prime");
    const Binomial small(static_cast<int>(p - 1), p);
    long long result = 1;
    while (n > 0 || k > 0) {
        const long long ni = n % p;
        const long long ki = k % p;
        if (ki > ni) return 0;
        result = result * small.choose(ni, ki) % p;
        n /= p;
        k /= p;
    }
    return result;
}

inline std::vector<std::vector<long long>> pascal_triangle(int rows) {
    if (rows < 0 || rows > 62) throw std::invalid_argument("need 0 <= rows <= 62");
    std::vector<std::vector<long long>> c(static_cast<std::size_t>(rows) + 1);
    for (std::size_t n = 0; n < c.size(); ++n) {
        c[n].assign(n + 1, 1);
        for (std::size_t k = 1; k < n; ++k) c[n][k] = c[n - 1][k - 1] + c[n - 1][k];
    }
    return c;
}

}
