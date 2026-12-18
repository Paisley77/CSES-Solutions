#include <iostream>
#include <vector>
#include <queue>

std::vector<std::vector<int>> adj;
std::vector<char> seen;
std::vector<int> matchCol;

bool augment(int r)
{
    for (int c : adj[r])
    {
        if (seen[c])
            continue;
        seen[c] = 1;
        if (matchCol[c] == -1 || augment(matchCol[c]))
        {
            matchCol[c] = r;
            return true;
        }
    }
    return false;
}

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    adj.resize(n);
    for (int i = 0; i < n; ++i)
    {
        std::string line;
        std::cin >> line;
        for (int j = 0; j < n; ++j)
        {
            if (line[j] == 'o')
                adj[i].push_back(j);
        }
    }
    matchCol.assign(n, -1);
    // Find the maximum matching of the bipartite graph
    int matching = 0;
    for (int r = 0; r < n; ++r)
    {
        seen.assign(n, 0);
        if (augment(r))
            matching++;
    }
    std::vector<int> matchRow(n, -1);
    for (int c = 0; c < n; ++c)
    {
        if (matchCol[c] != -1)
            matchRow[matchCol[c]] = c;
    }
    // Traverse along alternating paths
    std::vector<char> visRow(n, 0), visCol(n, 0);
    std::queue<int> q;
    for (int r = 0; r < n; ++r)
        if (matchRow[r] == -1)
        {
            visRow[r] = 1;
            q.push(r);
        }
    while (!q.empty())
    {
        int r = q.front();
        q.pop();
        for (int c : adj[r])
        {
            if (visCol[c])
                continue;
            int nextRow = matchCol[c];
            if (nextRow == r)
                continue;
            // (r, c) is a non-matching edge; we can traverse along this edge to reach c;
            // then c is visited
            visCol[c] = 1;
            // If c is unmatched or its matching row has been visited, we stop expanding the path
            if (nextRow == -1 || visRow[nextRow])
                continue;
            // Otherwise, we go from c to visit its matching row
            visRow[nextRow] = 1;
            q.push(nextRow);
        }
    }
    // Reconstruct the minimum vertex cover
    std::vector<std::pair<int, int>> moves;
    for (int r = 0; r < n; ++r)
        if (!visRow[r])
            moves.push_back({1, r});
    for (int c = 0; c < n; ++c)
        if (visCol[c])
            moves.push_back({2, c});
    std::cout << moves.size() << '\n';
    for (auto &[type, index] : moves)
        std::cout << type << " " << index + 1 << '\n';
    return 0;
}