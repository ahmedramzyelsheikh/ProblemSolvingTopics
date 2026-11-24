#include <iostream>
#include <vector>

#include "foundations/max_subarray.hpp"

int main() {
    int n;
    std::cin >> n;
    std::vector<long long> a(n);
    for (auto& x : a) std::cin >> x;
    std::cout << ps::foundations::max_subarray_kadane(a) << '\n';
    return 0;
}
