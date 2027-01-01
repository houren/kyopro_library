#include <bits/stdc++.h>
using namespace std;
#include "library/geometry/directed_angle.cpp"

int main() {
    auto a = directed_angle({2, 1}, {1, 0}, 1, 1);
    assert(abs(a - 270) < 1e-12L);
    assert(directed_angle({1, 0}, {2, 0}) == 0);
    assert(directed_angle({1, 0}, {-1, 0}) == 180);
    constexpr int m = 1000000000;
    assert(directed_angle({m, m}, {m, m}, -m, -m) == 0);
    assert(directed_angle({m-1,m-2}, {m,m-1}) > 0);
    assert(directed_angle({m,m-1}, {m-1,m-2}) < 360);
    mt19937 rng(18);
    for (int t = 0; t < 10000; ++t) {
        auto coord = [&] { return int(rng() % 2001) - 1000; };
        int x = coord(), y = coord(), u = coord(), v = coord();
        if ((!x && !y) || (!u && !v)) continue;
        long double expected = (atan2l(v,u) - atan2l(y,x)) * 180 / acosl(-1);
        long double actual = directed_angle({x,y}, {u,v});
        assert(0 <= actual && actual < 360);
        assert(abs(remainderl(expected - actual, 360)) < 1e-12L);
    }
}
