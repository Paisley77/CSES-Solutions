/**
 * @file range_queries_and_copies.cpp
 * @brief CSES - Range Queries - Ranage Queries and Copies (https://cses.fi/problemset/task/1737/)
 * Persistent Segment Tree
 * @version 1.0
 * @date 2026-01-02
 */

#include <iostream>
#include <vector>

typedef long long int64;

class PersistentSegmentTree
{
public:
    explicit PersistentSegmentTree(int maxRoots, const std::vector<int64> &vec)
    {
        root.reserve(maxRoots);
        build(vec);
    }

    void build(const std::vector<int64> &vec)
    {
        n = (int)vec.size();
        root.push_back(
            buildImpl(0, n - 1, vec));
    }

    void update(int k, int pos, int64 value)
    {
        root[k] = updateImpl(root[k], 0, n - 1, pos, value);
    }

    void copy(int k)
    {
        root.push_back(root[k]);
    }

    int64 query(int k, int qleft, int qright) const
    {
        return queryImpl(root[k], 0, n - 1, qleft, qright);
    }

private:
    struct Node
    {
        int leftChild;
        int rightChild;
        int64 sum;
    };
    int n;
    std::vector<Node> tree;
    std::vector<int> root;

    int buildImpl(int left, int right, const std::vector<int64> &vec)
    {
        int id = (int)tree.size();
        tree.push_back({-1, -1, 0});
        if (left == right)
        {
            tree[id].sum = vec[left];
            return id;
        }
        int mid = (left + right) >> 1;
        int leftChildId = buildImpl(left, mid, vec);
        int rightChildId = buildImpl(mid + 1, right, vec);
        tree[id].leftChild = leftChildId;
        tree[id].rightChild = rightChildId;
        tree[id].sum = tree[leftChildId].sum + tree[rightChildId].sum;
        return id;
    }

    int updateImpl(int node, int left, int right, int pos, int64 value)
    {
        int id = (int)tree.size();
        tree.push_back(tree[node]);
        if (left == right)
        {
            tree[id].sum = value;
            return id;
        }
        int mid = (left + right) >> 1;
        if (pos <= mid)
        {
            int leftChildId = updateImpl(tree[node].leftChild, left, mid, pos, value);
            tree[id].leftChild = leftChildId;
        }
        else
        {
            int rightChildId = updateImpl(tree[node].rightChild, mid + 1, right, pos, value);
            tree[id].rightChild = rightChildId;
        }
        tree[id].sum = tree[tree[id].leftChild].sum + tree[tree[id].rightChild].sum;
        return id;
    }

    int64 queryImpl(int node, int left, int right, int qleft, int qright) const
    {
        if (left > qright || right < qleft)
            return 0;
        if (qleft <= left && right <= qright)
            return tree[node].sum;
        int mid = (left + right) >> 1;
        return queryImpl(tree[node].leftChild, left, mid, qleft, qright) + queryImpl(tree[node].rightChild, mid + 1, right, qleft, qright);
    }
};

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    std::vector<int64> vec(n);
    for (int64 &t : vec)
        std::cin >> t;
    PersistentSegmentTree pst(q, vec);
    while (q--)
    {
        int type;
        int k;
        std::cin >> type >> k;
        --k;
        if (type == 1)
        {
            int pos, value;
            std::cin >> pos >> value;
            --pos;
            pst.update(k, pos, value);
        }
        else if (type == 2)
        {
            int qleft, qright;
            std::cin >> qleft >> qright;
            --qleft;
            --qright;
            std::cout << pst.query(k, qleft, qright) << '\n';
        }
        else
        {
            pst.copy(k);
        }
    }
    return 0;
}