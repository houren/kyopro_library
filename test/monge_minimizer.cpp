#include <bits/stdc++.h>
using namespace std;
#include "library/graph/monge_minimizer.cpp"

int main() {
    monge_minimizer<> m(2, 3);
    m.add_unary(0, {4, 1, 0});
    m.add_pairwise(0, 1, [](int x, int y) { return abs(x - y); });
    m.set(1, 0);
    auto ans = m.solve();
    assert(ans == 2);
    monge_minimizer<> empty(0, 1);
    assert(empty.restore().empty() && empty.solve() == 0);
    monge_minimizer<> wide(1, 2);
    wide.add_unary(0, {0, -5'000'000'000LL});
    assert(wide.solve() == -5'000'000'000LL);
    mt19937 rng(13);
    for (int t = 0; t < 1000; ++t) {
        int n = 2 + rng() % 4, k = 1 + rng() % 4;
        monge_minimizer<int> model(n, k);
        vector a(n, vector<int>(k));
        int states = 1;
        for (int i = 0; i < n; ++i) {
            states *= k;
            for (int& x : a[i]) x = int(rng() % 31) - 15;
            model.add_unary(i, a[i]);
        }
        vector b(k, vector<int>(k));
        for (int x = 0; x < k; ++x)
            for (int y = 0; y < k; ++y)
                b[x][y] = x && y ? b[x-1][y] + b[x][y-1] - b[x-1][y-1] - int(rng() % 8)
                                 : int(rng() % 30) - 15;
        model.add_pairwise(1, 0, b);
        for (int i = 2; i < n; ++i)
            model.add_pairwise(i - 1, i, [](int x, int y) { return (x-y)*(x-y); });
        vector<pair<int,int>> cond;
        for (int i = 0; i < t % 5; ++i) cond.emplace_back(rng() % n, int(rng() % (k + 2)) - 1);
        model.add_cost_if_any_ge(cond, 7);
        model.add_cost_if_any_lt(cond, 3);
        int fixed = t % 2 ? int(rng() % k) : -1;
        if (fixed >= 0) model.set(0, fixed);
        auto eval = [&](const vector<int>& v) {
            if (fixed >= 0 && v[0] != fixed) return INT_MAX;
            int res = b[v[1]][v[0]];
            for (int i = 0; i < n; ++i) res += a[i][v[i]];
            for (int i = 2; i < n; ++i) {
                int d = v[i] - v[i-1];
                res += d*d;
            }
            bool ge = false, lt = false;
            for (auto [i,d] : cond) ge |= v[i] >= d, lt |= v[i] < d;
            return res + 7*ge + 3*lt;
        };
        int best = INT_MAX;
        vector<int> v(n);
        for (int s = 0; s < states; ++s) {
            int z = s;
            for (int& x : v) x = z % k, z /= k;
            best = min(best, eval(v));
        }
        auto sol = model.restore();
        assert(model.solve() == best && eval(sol) == best);
    }
}
