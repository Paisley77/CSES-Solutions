#include <iostream>
#include <vector>
#include <algorithm>

typedef long long int64;

struct Project
{
    int start;
    int end;
    int64 reward;

    bool operator<(const Project &other) const { return end < other.end; }
};

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    std::vector<Project> projects(n);
    for (auto &proj : projects)
    {
        std::cin >> proj.start >> proj.end >> proj.reward;
    }
    std::sort(projects.begin(), projects.end());
    std::vector<int> ends(n);
    for (int i = 0; i < n; ++i)
        ends[i] = projects[i].end;
    std::vector<int64> dp(n + 1, 0);
    for (int i = 1; i <= n; ++i)
    {
        int start = projects[i - 1].start;
        int j = std::lower_bound(ends.begin(), ends.begin() + i - 1, start) - ends.begin();
        dp[i] = std::max(dp[i - 1], projects[i - 1].reward + dp[j]);
    }
    std::cout << dp[n] << '\n';
    return 0;
}