#include <bits/stdc++.h>
using namespace std;
#include "../lowest_common_ancestor.cpp"
#include "../segtree.cpp"
#include "../union_find.cpp"

long long add(long long a, long long b){ return a+b; }
long long zero(){ return 0; }

int main(){
    constexpr int n = 73;
    vector<vector<int>> g = {{1,2},{0,3},{0},{1}};
    lowest_common_ancestor tree(g);
    assert(tree.lca(3,2) == 0 && tree.lca(1,3) == 1);
    segtree<long long,add,zero> seg(n);
    vector<long long> a(n);
    mt19937 rng(0);
    for(int i=0; i<2000; ++i){
        int p = rng()%n, x = rng()%100;
        a[p] += x;
        seg.set(p,a[p]);
        int l = rng()%(n+1), r = rng()%(n+1);
        if(l>r) swap(l,r);
        long long s = accumulate(a.begin()+l,a.begin()+r,0LL);
        assert(seg.prod(l,r) == s);
    }
    union_find uf(4);
    assert(uf.unite(0,1));
    assert(uf.unite(2,3));
    assert(!uf.same(0,3));
    assert(uf.unite(1,3));
    assert(!uf.unite(0,2));
    assert(uf.size(3) == 4 && uf.cnt == 1);
}
