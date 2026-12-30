#include <bits/stdc++.h>
using namespace std;
#include "library/geometry/argument_sort.cpp"

int main(){
    assert(argument_sort({}).empty());
    assert(argument_sort({{3, -2}}, 3, -2).empty());
    assert(argument_sort({{3, -2}, {3, -2}}, 3, -2).empty());
    assert((argument_sort({{-1, 0}}) == vector<int>{0}));
    assert((argument_sort({{1, 0}, {0, -1}, {0, 0}, {0, 1}}) == vector<int>{0, 3, 1}));

    vector<pair<long long, long long>> points = {
        {-1, -1}, {0, 1}, {1, 1}, {-1, 0}, {0, -1},
        {-1, 1}, {1, -1}, {1, 0}, {2, 2}, {1, 1}, {0, 0}
    };
    assert((argument_sort(points) == vector<int>{7, 2, 8, 9, 1, 5, 3, 0, 4, 6}));

    constexpr long long limit = 1'000'000'000LL;
    assert((argument_sort({{limit, limit - 1}, {limit - 1, limit - 2}}) == vector<int>{1, 0}));
    assert((argument_sort({{limit, limit}, {-limit, limit}, {limit, -limit},
                            {limit - 1, limit}, {limit, limit - 1}, {-limit, -limit}},
                           -limit, -limit) == vector<int>{2, 4, 0, 3, 1}));

    mt19937 rng(42);
    uniform_int_distribution<int> coordinate(-20, 20);
    uniform_int_distribution<int> count(0, 100);
    for(int trial = 0; trial < 500; ++trial){
        int center_x = coordinate(rng), center_y = coordinate(rng);
        points.resize(count(rng));
        vector<pair<long double, int>> by_angle;
        for(int i = 0; i < static_cast<int>(points.size()); ++i){
            int x = coordinate(rng), y = coordinate(rng);
            points[i] = {center_x + x, center_y + y};
            int divisor = gcd(x, y);
            if(divisor == 0) continue;
            long double angle = atan2l(y / divisor, x / divisor);
            if(angle < 0) angle += 2 * numbers::pi_v<long double>;
            by_angle.emplace_back(angle, i);
        }
        sort(by_angle.begin(), by_angle.end());
        vector<int> expected;
        for(const auto& [angle, index] : by_angle) expected.push_back(index);
        assert(argument_sort(points, center_x, center_y) == expected);
    }
}
