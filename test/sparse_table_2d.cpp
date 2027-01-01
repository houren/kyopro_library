#include <bits/stdc++.h>
using namespace std;
#include "library/data_structure/sparse_table_2d.cpp"

int minimum(int a, int b) { return min(a, b); }
int infinity_value() { return INT_MAX; }

int main() {
    sparse_table_2d<int, minimum, infinity_value> st({{2, 5, 1}, {4, 3, 6}});
    assert(st.prod(0, 1, 2, 3) == 1);
    assert(st.prod(0, 1, 2, 2) == 3);
    mt19937 rng(13);
    for (int h : {0, 1, 2, 3, 4, 7, 8, 9, 17}) {
        for (int w : {0, 1, 2, 3, 4, 7, 8, 9, 16}) {
            if (!h && w) continue;
            vector a(h, vector<int>(w));
            for (auto& row : a)
                for (int& x : row) x = int(rng());
            if (h && w) a.back().back() = INT_MIN;
            st.init(a);
            for (int t = 0; t <= h; ++t)
                for (int b = t; b <= h; ++b)
                    for (int l = 0; l <= w; ++l)
                        for (int r = l; r <= w; ++r) {
                            int ans = INT_MAX;
                            for (int i = t; i < b; ++i)
                                for (int j = l; j < r; ++j) ans = min(ans, a[i][j]);
                            assert(st.prod(t, l, b, r) == ans);
                        }
        }
    }
    st.init({});
    assert(st.prod(0, 0, 0, 0) == INT_MAX);
}
