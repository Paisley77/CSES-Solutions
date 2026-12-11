#include <iostream>
#include <vector>
#include <algorithm>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m;
    std::cin >> n >> m;
    std::vector<int> vec(n + 1), pos(n + 1);
    for (int i = 1; i <= n; ++i)
    {
        std::cin >> vec[i];
        pos[vec[i]] = i;
    }
    auto ooo = [&](int v) -> int
    {
        return (v >= 2) && (v <= n) && pos[v] < pos[v - 1] ? 1 : 0;
    };
    int rounds = 1;
    for (int v : vec)
        rounds += ooo(v);
    while (m--)
    {
        int a, b;
        std::cin >> a >> b;
        int x = vec[a], y = vec[b];
        std::vector<int> affected = {x, x + 1, y, y + 1};
        std::sort(affected.begin(), affected.end());
        affected.erase(std::unique(affected.begin(), affected.end()), affected.end());
        for (int v : affected)
            rounds -= ooo(v);
        std::swap(vec[a], vec[b]);
        std::swap(pos[x], pos[y]);
        for (int v : affected)
            rounds += ooo(v);
        std::cout << rounds << '\n';
    }
    return 0;
}