#include <vector>
#include <iostream>

typedef long long int64;

const int MOD = 1e9 + 7;

int64 modpow(int64 b, int64 e)
{
    int64 result = 1;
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
    int n, m;
    std::cin >> n >> m;
    std::vector<int> primes;
    int x = n;
    for (int p = 2; 1LL * p * p <= x; ++p)
    {
        if (x % p != 0)
            continue;
        primes.push_back(p);
        while (x % p == 0)
            x /= p;
    }
    if (x > 1)
        primes.push_back(x);
    /*
    Returns the Euler totient of x;
    */
    auto phi = [&](int x) -> int64
    {
        int64 tot = x;
        for (int p : primes)
            if (x % p == 0)
                tot = tot * (p - 1) / p;
        return tot;
    };
    int64 count = 0;
    for (int d = 1; 1LL * d * d <= n; ++d)
    {
        if (n % d != 0)
            continue;
        int other = n / d;
        int64 term1 = phi(other) * modpow(m, d) % MOD;
        int64 term2 = (other == d) ? 0 : phi(d) * modpow(m, other) % MOD;
        count = ((count + term1) % MOD + term2) % MOD;
    }
    int64 ans = count * modpow(n, MOD - 2) % MOD;
    std::cout << ans << '\n';
    return 0;
}