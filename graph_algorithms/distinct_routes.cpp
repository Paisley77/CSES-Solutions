/**
 * @file distinct_routes.cpp
 * @brief
 * CSES - Graph Algorithms - Distinct Routes (https://cses.fi/problemset/task/1711/)
 * Ford-Fulkerson; Max-Flow Min-Cut; Edge-disjoint paths
 * @version 1.0
 * @date 2026-12-18
 */

#include <iostream>
#include <vector>
#include <queue>

/* DATA STRUCTURES */

// For graph structure
struct Edge
{
    int to;
    int cap;
};

std::vector<Edge> edges;
std::vector<std::vector<int>> out;

// For DFS residual path search
std::vector<char> visited;

// For BFS positive-flow path search
std::vector<char> available;
std::vector<int> parent;
std::vector<int> path;

/* METHODS */

/*
Add residual edges to construct residual graph
pre: there is an edge from u to v
post: update out[u], out[v], and edges
*/
void add_edge(int u, int v)
{
    // Add original edge as forward residual edge
    int id = edges.size();
    out[u].push_back(id);
    edges.push_back({v, 1});
    // Add reverse residual edge
    out[v].push_back(id + 1);
    edges.push_back({u, 0});
}

/*
DFS finding residual path
pre: visited[v] = false for all v = 1,...n
post: Returns true if path found so flow can be augmented
*/
bool find_residual_path(int u, int t)
{
    if (u == t)
        return true;
    visited[u] = 1;
    for (int id : out[u])
    {
        auto [v, cap] = edges[id];
        if (visited[v] || cap == 0)
            continue;
        if (find_residual_path(v, t))
        {
            edges[id].cap--;
            edges[id ^ 1].cap++;
            return true;
        }
    }
    return false;
}

/*
BFS for finding a directed path from s to t using positive-flow edges
pre:
    - available[id] = true iff edges[id].cap == 0 and edges[id] has not been traversed
    - parent[v] = -1 for all v = 1,...,n
    - path queue is empty
post:
    - prints out vertices along the path
    - permanently consumes all edges used in path
    - clears path queue after printing
*/
void find_flow_path(int t)
{
    std::queue<int> q;
    q.push(1);
    // Add virtual edge to mark 1 as visited
    parent[1] = 0;
    while (!q.empty() && parent[t] == -1)
    {
        int u = q.front();
        q.pop();
        for (int id : out[u])
        {
            if (!available[id])
                continue;
            int v = edges[id].to;
            if (parent[v] != -1)
                continue;
            // Store edge id to later mark edge as traversed
            // if the edge ends up being included in the path
            parent[v] = id;
            q.push(v);
        }
    }

    // Reconstruct path and mark traversed edges
    int v = t;
    while (v != 1)
    {
        path.push_back(v);
        int id = parent[v];
        available[id] = false;
        v = edges[id ^ 1].to;
    }
    path.push_back(1);

    // Print out path information
    int pathSize = (int)path.size();
    std::cout << pathSize << '\n';
    for (int i = pathSize - 1; i >= 0; --i)
        std::cout << path[i] << " \n"[i == 0];

    path.clear();
}

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    out.resize(n + 1);
    // Stores both forward and reverse residual edges
    edges.reserve(2 * m);
    for (int i = 0; i < m; ++i)
    {
        int u, v;
        std::cin >> u >> v;
        add_edge(u, v);
    }

    int flow = 0;
    while (true)
    {
        visited.assign(n + 1, 0);
        if (!find_residual_path(1, n))
            break;
        // |f'| = |f| + \delta
        flow++;
    }

    std::cout << flow << '\n';

    available.assign(2 * m, 0);
    path.reserve(n);
    for (int id = 0; id < 2 * m; id += 2)
    {
        if (edges[id].cap == 0)
            available[id] = 1;
    }

    for (int i = 0; i < flow; ++i)
    {
        parent.assign(n + 1, -1);
        find_flow_path(n);
    }

    return 0;
}