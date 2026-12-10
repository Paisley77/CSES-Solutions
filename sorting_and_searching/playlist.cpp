#include <iostream>
#include <unordered_map>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    std::unordered_map<int, int> last;
    last.reserve(n);
    int l = 0, ans = 0;
    for (int r = 0; r < n; ++r)
    {
        int x;
        std::cin >> x;
        if (last.count(x))
            l = std::max(l, last[x] + 1);
        ans = std::max(ans, r - l + 1);
        last[x] = r;
    }
    std::cout << ans;
    return 0;
}