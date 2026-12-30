#include <bits/stdc++.h>
using namespace std;
#include "library/data_structure/binary_indexed_tree.cpp"

int main(){
    binary_indexed_tree empty;
    assert(empty.sum(0) == 0);
    assert(empty.sum(0, 0) == 0);
    assert(empty.lower_bound(0) == 0 && empty.lower_bound(1) == 0);

    binary_indexed_tree fw(4);
    fw.add(0, 3);
    fw.add(3, 5);
    assert(fw.sum(0, 3) == 3);
    assert(fw.lower_bound(4) == 3);
    fw.add(0, -7);
    assert(fw.sum(1) == -4 && fw.sum(4) == 1);

    const binary_indexed_tree wide(vector<long long>{0, INT_MAX, 0, INT_MAX});
    assert(wide.sum(4) == 2LL * INT_MAX);
    assert(wide.lower_bound(-1) == 0 && wide.lower_bound(0) == 0);
    assert(wide.lower_bound(INT_MAX) == 1);
    assert(wide.lower_bound(INT_MAX + 1LL) == 3);
    assert(wide.lower_bound(2LL * INT_MAX + 1) == 4);

    mt19937 rng(42);
    for(int n : {1, 2, 3, 7, 8, 9, 63, 64, 65, 511, 512, 513}){
        vector<int> a(n);
        for(auto& x : a) x = rng() % 10;
        binary_indexed_tree tree(a);
        vector<int> prefix(n + 1);
        for(int trial = 0; trial < 1000; ++trial){
            partial_sum(a.begin(), a.end(), prefix.begin() + 1);
            int l = rng() % (n + 1), r = rng() % (n + 1);
            if(l > r) swap(l, r);
            assert(tree.sum(l, r) == prefix[r] - prefix[l]);
            int w = rng() % (prefix[n] + 2);
            auto it = lower_bound(prefix.begin() + 1, prefix.end(), w);
            assert(tree.lower_bound(w) == it - (prefix.begin() + 1));
            int i = rng() % n, value = rng() % 10;
            tree.add(i, value - a[i]);
            a[i] = value;
        }
    }
}
