#include <iostream>
#include <vector>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m;
    std::cin >> n >> m;
    std::vector<int> a(n), b(m);
    for (int &x : a)
        std::cin >> x;
    for (int &x : b)
        std::cin >> x;
    std::vector<std::vector<int>> dp(n + 1, std::vector<int>(m + 1, 0));
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            if (a[i - 1] == b[j - 1])
            {
                dp[i][j] = dp[i - 1][j - 1] + 1;
            }
            else
            {
                dp[i][j] = std::max(dp[i - 1][j], dp[i][j - 1]);
            }
        }
    }
    int i = n, j = m;
    std::vector<int> lcs;
    while (i > 0 && j > 0)
    {
        if (a[i - 1] == b[j - 1])
        {
            lcs.push_back(a[i - 1]);
            --i;
            --j;
        }
        else
        {
            if (dp[i - 1][j] > dp[i][j - 1])
            {
                --i;
            }
            else
            {
                --j;
            }
        }
    }
    int l = lcs.size();
    std::cout << l << '\n';
    for (int i = l - 1; i >= 0; --i)
    {
        std::cout << lcs[i] << " \n"[i == 0];
    }
    return 0;
}