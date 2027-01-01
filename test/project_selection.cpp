#include <bits/stdc++.h>
using namespace std;
#include "library/graph/project_selection.cpp"

int main() {
    project_selection<> p(3);
    p.add_profit(0, 9);
    p.add_profit(1, -5);
    p.add_profit(2, -3);
    p.require(0, 1);
    p.add_bonus({0, 2}, 6);
    p.add_shared_cost({0, 2}, 2);
    auto [profit, chosen] = p.solve();
    assert(profit == 5 && chosen == vector<bool>({true, true, true}));

    project_selection<> zero(1);
    zero.add_profit(0, -3);
    zero.add_bonus({0}, 0);
    auto no_bonus = zero.solve();
    assert(no_bonus.first == 0 && !no_bonus.second[0]);

    project_selection<> limit(2);
    limit.require(0, 1);
    limit.add_profit(0, LLONG_MAX);
    auto first = limit.solve();
    assert(first.first == LLONG_MAX && first.second == vector<bool>({true, true}));
    limit.add_profit(1, LLONG_MIN);
    auto second = limit.solve();
    assert(second.first == 0 && second.second == vector<bool>({false, false}));
    project_selection<> empty(0);
    empty.add_bonus({}, 3);
    empty.add_bonus({}, 0);
    empty.add_shared_cost({}, 5);
    auto result = empty.solve();
    assert(result.first == 3 && result.second.empty());

    mt19937 rng(3401);
    for (int rep = 0; rep < 1000; ++rep) {
        int n = 1 + rng() % 8;
        project_selection<int> model(n);
        vector<int> score(1 << n);
        vector<bool> feasible(1 << n, true);
        for (int j = 0; j < 25; ++j) {
            int u = rng() % n, v = rng() % n, c = rng() % 11, op = rng() % 5;
            int mask = rng() % (1 << n);
            vector<int> group;
            for (int i = 0; i < n; ++i) if (mask >> i & 1) group.push_back(i);
            if (op == 0) model.add_profit(u, c - 5);
            if (op == 1) model.require(u, v);
            if (op == 2) model.add_penalty(u, v, c);
            if (op == 3) model.add_bonus(group, c);
            if (op == 4) model.add_shared_cost(group, c);
            for (int s = 0; s < (1 << n); ++s) {
                bool a = s >> u & 1, b = s >> v & 1;
                if (op == 0 && a) score[s] += c - 5;
                if (op == 1 && a && !b) feasible[s] = false;
                if (op == 2 && a && !b) score[s] -= c;
                if (op == 3 && (s & mask) == mask) score[s] += c;
                if (op == 4 && (s & mask)) score[s] -= c;
            }
        }
        auto [value, selection] = model.solve();
        int actual = 0;
        for (int i = 0; i < n; ++i) if (selection[i]) actual |= 1 << i;
        assert(feasible[actual] && score[actual] == value);
        for (int s = 0; s < (1 << n); ++s) if (feasible[s]) {
            assert(score[s] <= value);
            if (score[s] == value) assert((s & actual) == actual);
        }
    }
}
