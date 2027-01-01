#include <bits/stdc++.h>
using namespace std;
#include "library/data_structure/swag.cpp"

int zero() { return 0; }
string unit() { return {}; }

int main() {
    swag<int, plus<int>{}, zero> q;
    q.push(2);
    q.push(3);
    q.push(4);
    assert(q.prod() == 9);
    int sum = q.prod(1);
    assert(sum == 7);
    q.pop();
    q.push(6);
    assert(q.prod() == 10);
    q.clear();
    assert(q.empty() && q.prod() == 0);
    swag<string, plus<string>{}, unit> s;
    string ref;
    int left = 0;
    mt19937 rng(99);
    for (int t = 0; t < 20000; ++t) {
        int action = rng() % 12;
        if (action < 7 || ref.empty()) {
            char c = 'a' + rng() % 26;
            ref += c;
            s.push(string(1, c));
        } else if (action < 10) {
            s.pop();
            ++left;
            ref.erase(0, 1);
        } else if (action == 10) {
            int d = rng() % (ref.size() + 1);
            left += d;
            ref.erase(0, d);
            auto value = s.prod(left);
            assert(value == ref);
        } else {
            ref.clear();
            left = 0;
            s.clear();
        }
        assert(s.prod() == ref && s.size() == (int)ref.size() && s.empty() == ref.empty());
    }
}
