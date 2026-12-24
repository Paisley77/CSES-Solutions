/**
 * @file palindrome_queries.cpp
 * @brief CSES - String Algorithms - Palindrome Queries (https://cses.fi/problemset/task/2420)
 * Polynomial Rolling Hash / Fenwick Tree / Double Hashing
 * @version 1.0
 * @date 2026-12-24
 */

#include <iostream>
#include <vector>

using ll = long long;

const ll BASE = 37;
const ll MOD1 = 1e9 + 7;
const ll MOD2 = 1e9 + 9;

ll char_val(char c)
{
    return c - 'a' + 1;
}

class Fenwick
{
public:
    Fenwick(int n, int p) : n(n), mod(p), bit(n + 1, 0) {}

    void add(int i, ll delta)
    {
        delta = (delta % mod + mod) % mod;
        for (; i <= n; i += (i & (-i)))
            bit[i] = (bit[i] + delta) % mod;
    }

    ll prefix(int i)
    {
        ll sum = 0;
        for (; i > 0; i -= (i & (-i)))
            sum = (sum + bit[i]) % mod;
        return sum;
    }

    ll query(int l, int r)
    {
        return (prefix(r) - prefix(l - 1) + mod) % mod;
    }

private:
    int n;
    int mod;
    std::vector<ll> bit;
};

class HashData
{
public:
    HashData(std::string s, ll p) : n((int)s.size()), mod(p), pow(n + 1), forward(n, mod), backward(n, mod)
    {
        pow[0] = 1;
        for (int i = 1; i <= n; ++i)
            pow[i] = (pow[i - 1] * BASE) % mod;
        for (int i = 1; i <= n; ++i)
        {
            ll val = char_val(s[i - 1]);
            forward.add(i, val * pow[i - 1] % mod);
            backward.add(i, val * pow[n - i] % mod);
        }
    }

    void update(int k, ll delta)
    {
        forward.add(k, delta * pow[k - 1] % mod);
        backward.add(k, delta * pow[n - k] % mod);
    }

    bool is_palindrome(int l, int r)
    {
        ll forwardHash = forward.query(l, r);
        ll backwardHash = backward.query(l, r);
        ll forwardHashPow = forwardHash * pow[n - l] % mod;
        ll backwardHashPow = backwardHash * pow[r - 1] % mod;
        return forwardHashPow == backwardHashPow;
    }

private:
    int n;
    int mod;
    std::vector<ll> pow;
    Fenwick forward, backward;
};

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m;
    std::cin >> n >> m;
    std::string s;
    std::cin >> s;
    HashData hash1(s, MOD1);
    HashData hash2(s, MOD2);
    for (int i = 0; i < m; ++i)
    {
        int type;
        std::cin >> type;
        if (type == 1)
        {
            int k;
            char x;
            std::cin >> k >> x;
            ll delta = char_val(x) - char_val(s[k - 1]);
            hash1.update(k, delta);
            hash2.update(k, delta);
            s[k - 1] = x;
        }
        else
        {
            int l, r;
            std::cin >> l >> r;
            if (hash1.is_palindrome(l, r) && hash2.is_palindrome(l, r))
                std::cout << "YES\n";
            else
                std::cout << "NO\n";
        }
    }
    return 0;
}