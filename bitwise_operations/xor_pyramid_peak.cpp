/**
 * @file xor_pyramid_peak.cpp
 * @brief CSES - Bitwise Operations - XOR Pyramid Peak (https://cses.fi/problemset/task/2419)
 * XOR pyramid; Lucas' Theorem; Pascal's Identity
 * @version 1.0
 * @date 2026-12-31
 */

#include <iostream>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    int peak = 0;
    int mask = n - 1;
    for (int i = 0; i < n; ++i)
    {
        int a;
        std::cin >> a;
        if ((i & mask) == i)
            peak ^= a;
    }
    std::cout << peak;
    return 0;
}