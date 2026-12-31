/**
 * @file graph_paths_I.cpp
 * @brief CSES - Mathematisc - Graph Paths I (https://cses.fi/problemset/task/1723)
 * Matrix exponentiation
 * @version 1.0
 * @date 2026-12-31
 */

#include <iostream>
#include <vector>

using ll = long long;
using Matrix = std::vector<std::vector<ll>>;

const ll MOD = 1e9 + 7;

Matrix multiply(const Matrix &A, const Matrix &B)
{
    int n = (int)A.size();
    Matrix C(n, std::vector<ll>(n, 0));
    for (int i = 0; i < n; ++i)
    {
        for (int k = 0; k < n; ++k)
        {
            if (A[i][k] == 0)
                continue;
            for (int j = 0; j < n; ++j)
            {
                C[i][j] = (C[i][j] + A[i][k] * B[k][j]) % MOD;
            }
        }
    }
    return C;
}

Matrix matrix_power(Matrix A, int k)
{
    int n = (int)A.size();
    Matrix result(n, std::vector<ll>(n, 0));
    for (int i = 0; i < n; ++i)
        result[i][i] = 1;
    while (k > 0)
    {
        if (k & 1)
            result = multiply(result, A);
        A = multiply(A, A);
        k >>= 1;
    }
    return result;
}

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m, k;
    std::cin >> n >> m >> k;
    Matrix A(n, std::vector<ll>(n, 0));
    for (int i = 0; i < m; ++i)
    {
        int a, b;
        std::cin >> a >> b;
        --a;
        --b;
        A[a][b] = (A[a][b] + 1) % MOD;
    }
    std::cout << matrix_power(A, k)[0][n - 1];
    return 0;
}