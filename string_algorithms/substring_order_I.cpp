/**
 * @file substring_order_I.cpp
 * @brief CSES - String Algorithms - Substring Order I (https://cses.fi/problemset/task/2108/)
 * Suffix array / doubling algorithm; longest common prefix / Kasai's algorithm;
 * @version 1.0
 * @date 2026-12-29
 */

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

const char SENTINEL = '#';

std::vector<int> suffix_order(std::string s)
{
    s += SENTINEL;
    int n = (int)s.size();
    std::vector<int> sa(n);
    std::vector<int> cls(n);
    // sort on single characters
    {
        std::vector<std::pair<char, int>> charIdx;
        for (int i = 0; i < n; ++i)
            charIdx.push_back({s[i], i});
        std::sort(charIdx.begin(), charIdx.end());
        for (int i = 0; i < n; ++i)
            sa[i] = charIdx[i].second;
        cls[sa[0]] = 0;
        for (int i = 1; i < n; ++i)
            cls[sa[i]] = cls[sa[i - 1]] + (charIdx[i].first != charIdx[i - 1].first);
    }
    int classes = cls[sa[n - 1]] + 1;
    for (int len = 1; len < n; len <<= 1)
    {
        std::vector<int> shift(n);
        for (int i = 0; i < n; ++i)
        {
            shift[i] = sa[i] - len;
            if (shift[i] < 0)
                shift[i] += n;
        }
        std::vector<int> count(classes, 0);
        for (int idx : shift)
            count[cls[idx]]++;
        std::vector<int> pos(classes, 0);
        for (int c = 1; c < classes; ++c)
            pos[c] = pos[c - 1] + count[c - 1];
        std::vector<int> new_sa(n);
        for (int idx : shift)
        {
            new_sa[pos[cls[idx]]++] = idx;
        }
        sa.swap(new_sa);

        // Reassign classes for length-2L substrings
        std::vector<int> new_cls(n, 0);
        int new_classes = 1;
        for (int i = 1; i < n; ++i)
        {
            int curr = sa[i];
            int prev = sa[i - 1];
            std::pair<int, int> curr_cls = {cls[curr], cls[(curr + len) % n]};
            std::pair<int, int> prev_cls = {cls[prev], cls[(prev + len) % n]};
            if (curr_cls != prev_cls)
                new_classes++;
            new_cls[curr] = new_classes - 1;
        }
        cls.swap(new_cls);
        classes = new_classes;
    }
    sa.erase(sa.begin()); // sa[0] = n, which is the SENTINEL
    return sa;
}

std::vector<int> build_lcp(const std::string &s, const std::vector<int> &sa)
{
    int n = (int)sa.size();
    std::vector<int> rank(n);
    std::vector<int> lcp(n);
    for (int i = 0; i < n; ++i)
    {
        rank[sa[i]] = i;
    }
    int h = 0;
    lcp[0] = 0;
    for (int i = 0; i < n; ++i)
    {
        int r = rank[i];
        if (r == 0)
        {
            h = 0;
            continue;
        }
        int j = sa[r - 1];
        // i and j are original string indices
        while (i + h < n && j + h < n && s[i + h] == s[j + h])
            ++h;
        lcp[r] = h;
        if (h > 0)
            --h;
    }
    return lcp;
}

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    long long k;
    std::string s;
    std::cin >> s;
    std::cin >> k;
    int n = (int)s.size();
    std::vector<int> sa = suffix_order(s);
    std::vector<int> lcp = build_lcp(s, sa);
    for (int i = 0; i < n; ++i)
    {
        int new_substrings = (n - sa[i]) - lcp[i];
        if (k > new_substrings)
            k -= new_substrings;
        else
        {
            int len = lcp[i] + (int)k;
            std::cout << s.substr(sa[i], len) << '\n';
            return 0;
        }
    }
    return 0;
}