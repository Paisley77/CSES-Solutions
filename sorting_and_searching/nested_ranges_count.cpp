#include <iostream>
#include <vector>
#include <algorithm>

class Fenwick
{
public:
    Fenwick(int n) : bit(n + 1, 0) {}

    void add(int i, int val)
    {
        for (; i < (int)bit.size(); i += (i & (-i)))
            bit[i] += val;
    }

    int query(int i)
    {
        int sum = 0;
        for (; i > 0; i -= (i & (-i)))
            sum += bit[i];
        return sum;
    }

private:
    std::vector<int> bit;
};

struct Range
{
    int l;
    int r;
    int id;
    int ridx;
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
    std::vector<int> coords;
    for (int i = 0; i < n; ++i)
    {
        std::cin >> ranges[i].l >> ranges[i].r;
        ranges[i].id = i;
        coords.push_back(ranges[i].r);
    }
    std::sort(coords.begin(), coords.end());
    coords.erase(std::unique(coords.begin(), coords.end()), coords.end());
    for (auto &range : ranges)
    {
        range.ridx = std::lower_bound(coords.begin(), coords.end(), range.r) - coords.begin() + 1;
    }
    std::sort(ranges.begin(), ranges.end());
    std::vector<int> contains(n, 0), containedBy(n, 0);
    int size = coords.size();
    Fenwick fw1(size);
    for (int i = 0; i < n; ++i)
    {
        int ridx = ranges[i].ridx;
        containedBy[ranges[i].id] += (i - fw1.query(ridx - 1));
        fw1.add(ridx, 1);
    }
    Fenwick fw2(size);
    for (int i = n - 1; i >= 0; --i)
    {
        int ridx = ranges[i].ridx;
        contains[ranges[i].id] += fw2.query(ridx);
        fw2.add(ridx, 1);
    }
    for (int i = 0; i < n; ++i)
        std::cout << contains[i] << " \n"[i == n - 1];
    for (int i = 0; i < n; ++i)
        std::cout << containedBy[i] << " \n"[i == n - 1];
    return 0;
}