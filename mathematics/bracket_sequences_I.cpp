/**
 * @file bracket_sequences_I.cpp
 * @brief Catalan numbers; combinatorics + reflection principle (https://cses.fi/problemset/task/2064/)
 * @version 1.0
 * @date 2027-01-01
 */
#include <iostream>
#include <vector>

using ll = long long;

const ll MOD = 1e9 + 7;

ll mod_pow(ll b, ll e)
{
    ll result = 1;
    while (e > 0)
    {
        if (e & 1)
            result = result * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return result;
}

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    if (n % 2 == 1)
    {
        std::cout << "0\n";
        return 0;
    }
    // n >= 2 in this case
    int m = n / 2;
    std::vector<ll> fact(n + 1);
    fact[0] = 1;
    for (int i = 1; i <= n; ++i)
        fact[i] = fact[i - 1] * i % MOD;
    ll invFact_m_1 = mod_pow(fact[m + 1], MOD - 2);
    ll invFact_m = (m + 1) * invFact_m_1 % MOD;
    std::cout << ((fact[n] * invFact_m_1 % MOD) * invFact_m) % MOD << '\n';
    return 0;
}