#include <iostream>
#include <bitset>
#include <vector>
#include <numeric>

const int MAXN = 1e5;

class DSU
{
public:
    DSU(int n) : parent(n + 1), sz(n + 1, 1) { std::iota(parent.begin(), parent.end(), 0); }

    int find(int u)
    {
        if (u != parent[u])
            return parent[u] = find(parent[u]);
        return u;
    }

    void unite(int u, int v)
    {
        u = find(u);
        v = find(v);
        if (u == v)
            return;
        if (sz[u] < sz[v])
            std::swap(u, v);
        parent[v] = u;
        sz[u] += sz[v];
    }

    int size(int u) { return sz[u]; }

private:
    std::vector<int> parent;
    std::vector<int> sz;
};

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m;
    std::cin >> n >> m;
    DSU dsu(n);
    for (int i = 0; i < m; ++i)
    {
        int a, b;
        std::cin >> a >> b;
        dsu.unite(a, b);
    }
    std::vector<int> cnt(n + 1, 0);
    for (int i = 1; i <= n; ++i)
        if (i == dsu.find(i))
            cnt[dsu.size(i)]++;
    std::bitset<MAXN + 1> dp;
    dp[0] = 1;
    for (int s = 0; s <= n; ++s)
    {
        int c = cnt[s];
        for (int pow2 = 1; c > 0; pow2 *= 2)
        {
            int b = std::min(pow2, c);
            dp |= (dp << (b * s));
            c -= b;
        }
    }
    for (int i = 1; i <= n; ++i)
        std::cout << dp[i];
    return 0;
}