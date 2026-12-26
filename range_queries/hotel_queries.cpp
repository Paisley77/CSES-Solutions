/**
 * @file hotel_queries.cpp
 * @brief CSES - Range Queries - Hotel Queries (https://cses.fi/problemset/task/1143/)
 * Segment Tree
 * @version 1.0
 * @date 2026-12-26
 */

#include <iostream>
#include <vector>
#include <algorithm>

class SegmentTree
{
public:
    SegmentTree(const std::vector<int> &h)
    {
        n = (int)h.size();
        tree.resize(4 * n);
        build(1, 0, n - 1, h);
    }

    int allocate(int rooms)
    {
        if (tree[1] < rooms)
            return -1;
        return allocate(1, 0, n - 1, rooms);
    }

private:
    int n;
    std::vector<int> tree;

    void build(int v, int l, int r, const std::vector<int> &h)
    {
        if (l == r)
        {
            tree[v] = h[l];
            return;
        }
        int mid = (l + r) / 2;
        build(2 * v, l, mid, h);
        build(2 * v + 1, mid + 1, r, h);
        tree[v] = std::max(tree[2 * v], tree[2 * v + 1]);
    }

    int allocate(int v, int l, int r, int rooms)
    {
        if (l == r)
        {
            tree[v] -= rooms;
            return l;
        }
        int mid = (l + r) / 2;
        int pos;
        if (tree[2 * v] >= rooms)
            pos = allocate(2 * v, l, mid, rooms);
        else
            pos = allocate(2 * v + 1, mid + 1, r, rooms);
        tree[v] = std::max(tree[2 * v], tree[2 * v + 1]);
        return pos;
    }
};

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m;
    std::cin >> n >> m;
    std::vector<int> h(n);
    for (int &hotel : h)
        std::cin >> hotel;
    SegmentTree tree(h);
    for (int i = 0; i < m; ++i)
    {
        int rooms;
        std::cin >> rooms;
        int hotel = tree.allocate(rooms);
        std::cout << hotel + 1 << '\n';
    }
    return 0;
}