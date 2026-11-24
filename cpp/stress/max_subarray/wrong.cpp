#include <algorithm>
#include <iostream>

int main() {
    int n;
    std::cin >> n;
    long long current = 0;
    long long best = 0;
    for (int i = 0; i < n; ++i) {
        long long x;
        std::cin >> x;
        current = std::max(0LL, current + x);
        best = std::max(best, current);
    }
    std::cout << best << '\n';
    return 0;
}
