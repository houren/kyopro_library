#include <bits/stdc++.h>
using namespace std;
#include "library/data_structure/sparse_table.cpp"

int minimum(int a, int b){ return min(a, b); }
int identity_value(){ return INT_MAX; }

int main(){
    sparse_table<int, minimum, identity_value> st;
    assert(st.prod(0, 0) == INT_MAX);
    st.init({INT_MAX, INT_MIN, 3});
    assert(st.prod(0, 3) == INT_MIN && st.prod(3, 3) == INT_MAX);
    mt19937 rng(42);
    for(int n : {1, 2, 3, 7, 8, 9, 31, 32, 33, 255, 256, 257, 0}){
        vector<int> a(n);
        for(int& x : a) x = int(rng() % 101) - 50;
        st.init(a);
        for(int l = 0; l <= n; ++l){
            int best = INT_MAX;
            assert(st.prod(l, l) == best);
            for(int r = l + 1; r <= n; ++r){
                best = min(best, a[r - 1]);
                assert(st.prod(l, r) == best);
            }
        }
    }
}
