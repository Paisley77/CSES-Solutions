#include <iostream>
#include <vector>
#include <algorithm>

const int MAX = 1e9 + 1;

struct Range
{
    int l;
    int r;
    int id;
    bool operator<(const Range &other) const
    {
        if (l != other.l)
            return l < other.l;
        return r > other.r;
    }
};

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    std::vector<Range> ranges(n);
    for (int i = 0; i < n; ++i)
    {
        std::cin >> ranges[i].l;
        std::cin >> ranges[i].r;
        ranges[i].id = i;
    }
    std::sort(ranges.begin(), ranges.end());
    std::vector<int> contains(n, 0), containedBy(n, 0);
    int maxRight = 0;
    for (auto &range : ranges)
    {
        if (maxRight >= range.r)
            containedBy[range.id] = 1;
        maxRight = std::max(range.r, maxRight);
    }
    int minRight = MAX;
    for (int i = n - 1; i >= 0; --i)
    {
        if (ranges[i].r >= minRight)
            contains[ranges[i].id] = 1;
        minRight = std::min(ranges[i].r, minRight);
    }
    for (int i = 0; i < n; ++i)
        std::cout << contains[i] << " \n"[i == n - 1];
    for (int i = 0; i < n; ++i)
        std::cout << containedBy[i] << " \n"[i == n - 1];
    return 0;
}