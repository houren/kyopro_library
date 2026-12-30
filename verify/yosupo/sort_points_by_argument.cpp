// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/sort_points_by_argument
#include <bits/stdc++.h>
using namespace std;
#include "library/geometry/argument_sort.cpp"

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<pair<long long, long long>> points(n);
    for(auto& [x, y] : points) cin >> x >> y;
    auto order = argument_sort(points);

    // Library Checker の偏角は (-π, π] で、原点は偏角 0 と扱う。
    auto split = find_if(order.begin(), order.end(), [&](int i){
        return points[i].second < 0;
    });
    auto print = [&](int i){
        auto [x, y] = points[i];
        cout << x << ' ' << y << '\n';
    };
    for_each(split, order.end(), print);
    for(int i = int(order.size()); i < n; ++i) cout << "0 0\n";
    for_each(order.begin(), split, print);
}
