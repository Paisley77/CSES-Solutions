/**
 * @file giant_pizza.cpp
 * @brief CSES - Graph Algotihms - Giant Pizza (https://cses.fi/problemset/task/1684/)
 * Strongly connected component; Kosaraju's algorithm; 2-SAT
 * @version 1.0
 * @date 2026-12-20
 */

#include <iostream>
#include <vector>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    int N = 2 * m;

    std::vector<std::vector<int>> adj(N), rev(N);

    auto literal = [](int x, char sgn) -> int
    { return 2 * (x - 1) + (sgn == '-'); };

    auto negate = [](int l) -> int
    { return l ^ 1; };

    auto add_edge = [&](int u, int v)
    {
        adj[u].push_back(v);
        rev[v].push_back(u);
    };

    // Build implication graph G & its reverse graph G^R
    for (int i = 0; i < n; ++i)
    {
        int x1, x2;
        char s1, s2;
        std::cin >> s1 >> x1 >> s2 >> x2;
        int a = literal(x1, s1);
        int b = literal(x2, s2);
        add_edge(negate(a), b);
        add_edge(negate(b), a);
    }

    /* Kosaraju's algorithm: find SCCs */

    // First pass DFS on G to assign finishing order
    std::vector<char> visited(N, 0);
    std::vector<int> order;
    order.reserve(N);
    for (int start = 0; start < N; ++start)
    {
        if (visited[start])
            continue;
        std::vector<std::pair<int, int>> stk; // {vertex, next child index}
        stk.push_back({start, 0});
        visited[start] = 1;
        while (!stk.empty())
        {
            int u = stk.back().first;
            int &idx = stk.back().second;
            if (idx < (int)adj[u].size())
            {
                int v = adj[u][idx++];
                if (!visited[v])
                {
                    visited[v] = 1;
                    stk.push_back({v, 0});
                }
            }
            else
            {
                order.push_back(u);
                stk.pop_back();
            }
        }
    }

    // Second pass DFS on G^R in reverse finishing order
    std::vector<int> scc(N, -1);
    int cid = 0;
    std::vector<int> stk;
    for (int i = N - 1; i >= 0; --i)
    {
        int start = order[i];
        if (scc[start] != -1)
            continue;
        scc[start] = cid;
        stk.clear();
        stk.push_back(start);
        while (!stk.empty())
        {
            int u = stk.back();
            stk.pop_back();
            for (int v : rev[u])
            {
                if (scc[v] == -1)
                {
                    scc[v] = cid;
                    stk.push_back(v);
                }
            }
        }
        ++cid;
    }

    // Assign truth values
    std::vector<char> sign(m);
    for (int i = 0; i < m; ++i)
    {
        int trueNode = 2 * i;
        int falseNode = 2 * i + 1;
        if (scc[trueNode] == scc[falseNode])
        {
            std::cout << "IMPOSSIBLE\n";
            return 0;
        }
        sign[i] = (scc[trueNode] > scc[falseNode] ? '+' : '-');
    }

    for (int i = 0; i < m; ++i)
        std::cout << sign[i] << " \n"[i == m - 1];
    return 0;
}