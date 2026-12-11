#include <iostream>
#include <vector>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    std::vector<int> x(n + 1), pos(n + 1);
    for (int i = 1; i <= n; ++i)
    {
        std::cin >> x[i];
        pos[x[i]] = i;
    }
    int rounds = 1;
    for (int v = 2; v <= n; ++v)
        rounds += (pos[v] < pos[v - 1]);
    std::cout << rounds;
    return 0;
}