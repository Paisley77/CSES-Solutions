/**
 * @file grundy's_game.cpp
 * @brief CSES - Mathematics - Grundy's Game (https://cses.fi/problemset/task/2207/)
 * Sprague-Grundy theorem; Grundy number; combinatorial game theory
 * @version 1.0
 * @date 2026-12-25
 */

#include <iostream>
#include <vector>

const int LIMIT = 2000;

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int t;
    std::cin >> t;
    std::vector<int> grundy(LIMIT, 0);
    for (int n = 3; n < LIMIT; ++n)
    {
        int k = (n - 1) / 2; // Grundy number of n <= k
        std::vector<char> seen(k + 1, 0);
        for (int a = 1; a < n - a; ++a)
        {
            int b = n - a;
            int value = grundy[a] ^ grundy[b]; // g(a + b) = g(a) ^ g(b)
            if (value < k)
                seen[value] = 1;
        }
        int mex = 0;
        while (seen[mex])
            mex++;
        grundy[n] = mex;
    }
    while (t--)
    {
        int n;
        std::cin >> n;
        if (n >= LIMIT || grundy[n] != 0)
            std::cout << "first\n";
        else
            std::cout << "second\n";
    }
    return 0;
}