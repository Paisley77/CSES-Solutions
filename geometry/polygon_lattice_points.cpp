#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>

typedef long long int64;

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    std::vector<int64> x(n), y(n);
    for (int i = 0; i < n; ++i)
        std::cin >> x[i] >> y[i];
    int64 boundary = 0;
    __int128 area2 = 0;
    for (int i = 0; i < n; ++i)
    {
        int j = (i + 1) % n;
        area2 += (__int128)x[i] * y[j] - (__int128)x[j] * y[i];
        int64 dx = std::llabs(x[j] - x[i]);
        int64 dy = std::llabs(y[j] - y[i]);
        boundary += std::gcd(dx, dy);
    }
    if (area2 < 0)
        area2 = -area2;
    int64 interior = (area2 + 2 - boundary) / 2;
    std::cout << interior << " " << boundary << '\n';
    return 0;
}