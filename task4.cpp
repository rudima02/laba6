#include <iostream>
#include <bitset>
#include <cstdint>

int countOnes(uint64_t x) {
    return std::bitset<64>(x).count();
}

void task4() {
    uint64_t n;
    std::cout << "¬ведите n" << std::endl;
    std::cin >> n;

    uint64_t bestA = 0, bestB = n;
    int maxBananas = countOnes(0) + countOnes(n);
    uint64_t maxDiff = n;

    for (uint64_t a = 0; a <= n / 2; ++a) {
        uint64_t b = n - a;
        int bananas = countOnes(a) + countOnes(b);
        uint64_t diff = (b > a) ? b - a : a - b;

        if (bananas > maxBananas ||
            (bananas == maxBananas && diff > maxDiff)) {
            bestA = a;
            bestB = b;
            maxBananas = bananas;
            maxDiff = diff;
        }
    }

    if (bestA > bestB) std::swap(bestA, bestB);
    std::cout << bestA << " " << bestB << std::endl;
}
