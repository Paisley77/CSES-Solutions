/**
 * @file de_bruijn_sequence.cpp
 * @brief CSES - Graph Algorithms - De Bruijn Sequence (https://cses.fi/problemset/task/1692/)
 * De Bruijn sequence; Eulerian circuit; Hierholzer's algorithm
 * @date 2026-12-22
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
    if (n == 1)
    {
        std::cout << "01\n";
        return 0;
    }
    int vertices = 1 << (n - 1);
    int mask = vertices - 1;
    std::vector<int> used(vertices, 0);
    std::string bits;
    bits.reserve(1 << n);
    std::vector<std::pair<int, int>> stk;
    stk.push_back({0, -1});
    while (!stk.empty())
    {
        int u = stk.back().first;
        if (used[u] < 2)
        {
            int bit = used[u]++;
            int next = ((u << 1) & mask) | bit;
            stk.push_back({next, bit});
        }
        else
        {
            int bit = stk.back().second;
            stk.pop_back();
            if (bit != -1)
            {
                bits.push_back(char('0' + bit));
            }
        }
    }
    std::reverse(bits.begin(), bits.end());
    std::string desired(n - 1, '0');
    desired += bits;
    std::cout << desired << '\n';
    return 0;
}