#include <bits/stdc++.h>
using namespace std;
#include "library/data_structure/range_add_binary_indexed_tree.cpp"

int main(){
    range_add_binary_indexed_tree empty;
    empty.add(0, 0, 5);
    assert(empty.sum(0, 0) == 0);
    range_add_binary_indexed_tree fw(73);
    fw.add(0, 73, 2);
    fw.add(1, 3, -1);
    assert(fw.sum(73) == 144 && fw.sum(2) == 3);
    fw.add(72, 73, 1LL << 40);
    fw.add(73, 73, LLONG_MIN);
    assert(fw.sum(72, 73) == (1LL << 40) + 2);

    mt19937 rng(42);
    uniform_int_distribution<int> value(-100, 100);
    for(int n : {0, 1, 2, 7, 8, 9, 63, 64, 65, 513}){
        vector<long long> a(n);
        for(auto& x : a) x = value(rng);
        range_add_binary_indexed_tree tree(a);
        assert(tree.sum(n) == accumulate(a.begin(), a.end(), 0LL));
        for(int trial = 0; trial < 2000; ++trial){
            int l = rng() % (n + 1), r = rng() % (n + 1);
            if(l > r) swap(l, r);
            if(trial % 2 == 0){
                int x = value(rng);
                tree.add(l, r, x);
                for(int i = l; i < r; ++i) a[i] += x;
            }else{
                assert(tree.sum(l, r) == accumulate(a.begin() + l, a.begin() + r, 0LL));
            }
        }
    }
}
