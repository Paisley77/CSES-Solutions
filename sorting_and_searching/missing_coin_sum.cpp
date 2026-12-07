#include <iostream>
#include <vector>
#include <algorithm>

typedef long long int64;

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    std::vector<int64> coins(n);
    for (auto &x : coins)
        std::cin >> x;
    std::sort(coins.begin(), coins.end());
    int64 r = 1;
    for (int64 coin : coins)
    {
        if (coin <= r)
            r += coin;
        else
            break;
    }
    std::cout << r << "\n";
    return 0;
}