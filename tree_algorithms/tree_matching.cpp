/**
 * @file tree_matching.cpp
 * @brief CSES - Tree Algorithms - Tree Matching (https://cses.fi/problemset/task/1130/)
 * Dynamic Progamming on Trees
 * @version 1.0
 * @date 2026-12-27
 */

#include <iostream>
#include <vector>
#include <algorithm>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    std::vector<std::vector<int>> adj(n);
    for (int i = 0; i < n - 1; ++i)
    {
        int u, v;
        std::cin >> u >> v;
        adj[--u].push_back(--v);
        adj[v].push_back(u);
    }
    std::vector<int> parent(n, -1);
    std::vector<int> order;
    order.reserve(n);
    order.push_back(0);
    for (int i = 0; i < (int)order.size(); ++i)
    {
        int u = order[i];
        for (int v : adj[u])
        {
            if (v == parent[u])
                continue;
            parent[v] = u;
            order.push_back(v);
        }
    }
    std::vector<int> dp0(n, 0), dp1(n, 0);
    for (int i = n - 1; i >= 0; --i)
    {
        int u = order[i];
        for (int v : adj[u])
        {
            if (v == parent[u])
                continue;
            dp0[u] += std::max(dp0[v], dp1[v]);
        }
        for (int v : adj[u])
        {
            if (v == parent[u])
                continue;
            int bestChild = std::max(dp0[v], dp1[v]);
            dp1[u] = std::max(dp1[u], dp0[u] - bestChild + 1 + dp0[v]);
        }
    }
    std::cout << std::max(dp0[0], dp1[0]) << '\n';
    return 0;
}