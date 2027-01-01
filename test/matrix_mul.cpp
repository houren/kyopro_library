#include <bits/stdc++.h>
using namespace std;
#include "library/math/matrix_mul.cpp"

int main() {
    vector<vector<long long>> a{{1, 2, 3}, {4, 5, 6}}, b{{1}, {0}, {-1}};
    auto c = matrix_mul(a, b);
    assert(c == vector<vector<long long>>({{-2}, {-2}}));
    assert(matrix_mul<int>({}, {}).empty());
    assert(matrix_mul<int>({{}, {}}, {}) == vector<vector<int>>(2));
    assert(matrix_mul<int>({{1}}, {{INT_MAX}})[0][0] == INT_MAX);
    mt19937 rng(71);
    for (int t = 0; t < 500; ++t) {
        int n = rng() % 12, k = rng() % 12, m = k ? rng() % 12 : 0;
        vector x(n, vector<int>(k)), y(k, vector<int>(m));
        for (auto& row : x) for (int& v : row) v = int(rng() % 21) - 10;
        for (auto& row : y) for (int& v : row) v = int(rng() % 21) - 10;
        auto z = matrix_mul(x, y, 0);
        assert((int)z.size() == n);
        for (int i = 0; i < n; ++i) {
            assert((int)z[i].size() == m);
            for (int j = 0; j < m; ++j) {
                int sum = 0;
                for (int l = 0; l < k; ++l) sum += x[i][l] * y[l][j];
                assert(z[i][j] == sum);
            }
        }
    }
}
