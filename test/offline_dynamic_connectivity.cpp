#include <bits/stdc++.h>
using namespace std;
#include "library/graph/offline_dynamic_connectivity.cpp"

long long zero() { return 0; }
using graph_type = offline_dynamic_connectivity<long long, plus<long long>{}, zero>;

int main() {
    graph_type g(vector<long long>{2, 3});
    g.add_edge(0, 1);
    int a = g.prod(0);
    g.erase_edge(1, 0);
    int b = g.same(0, 1);
    auto answer = g.run();
    assert(answer[a].second == 5 && answer[b].first == 0);
    graph_type empty;
    assert(empty.run().empty());
    empty.num();
    assert(empty.run()[0].first == 0);
    g.add_edge(1, 0);
    g.add_edge(0, 1);
    g.erase_edge(1, 0);
    g.update(0, 3);
    g.prod(1);
    assert(g.run().back().second == 8);
    mt19937 rng(75);
    for (int n : {1, 2, 6, 15}) {
        graph_type d(n);
        vector cnt(n, vector<int>(n));
        vector<long long> w(n);
        vector<pair<int, long long>> expected;
        for (int i = 0; i < 4000; ++i) {
            int u = rng() % n, v = rng() % n, type = rng() % 8;
            if (type < 3) {
                auto [x, y] = minmax(u, v);
                if (cnt[x][y] && type != 0) {
                    --cnt[x][y];
                    d.erase_edge(u, v);
                } else {
                    ++cnt[x][y];
                    d.add_edge(u, v);
                }
            } else if (type == 3) {
                long long delta = int(rng() % 15) - 7;
                w[u] += delta;
                d.update(u, delta);
            } else {
                int components = 0;
                vector<int> label(n, -1);
                for (int s = 0; s < n; ++s) {
                    if (label[s] >= 0) continue;
                    ++components;
                    label[s] = s;
                    vector<int> q{s};
                    for (size_t p = 0; p < q.size(); ++p)
                        for (int j = 0; j < n; ++j)
                            if (label[j] < 0 && (cnt[j][q[p]] || cnt[q[p]][j])) {
                                label[j] = s;
                                q.push_back(j);
                            }
                }
                int id;
                if (type == 4) {
                    id = d.same(u, v);
                    expected.emplace_back(label[u] == label[v], 0);
                } else if (type == 5) {
                    id = d.num();
                    expected.emplace_back(components, 0);
                } else if (type == 6) {
                    id = d.size(u);
                    expected.emplace_back(count(label.begin(), label.end(), label[u]), 0);
                } else {
                    id = d.prod(u);
                    long long sum = 0;
                    for (int j = 0; j < n; ++j) if (label[j] == label[u]) sum += w[j];
                    expected.emplace_back(-1, sum);
                }
                assert(id + 1 == (int)expected.size());
            }
            if (i % 333 == 0) assert(d.run() == expected);
        }
        assert(d.run() == expected);
    }
}
