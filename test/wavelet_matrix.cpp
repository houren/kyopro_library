#include <bits/stdc++.h>
using namespace std;
#include "library/wavelet_matrix.cpp"

using U = unsigned long long;
mt19937_64 rng(42);

template<int B, bool offline>
void test(int n){
    auto key = [](){ return rng() & (~0ULL >> (64-B)); };
    vector<U> a(n);
    vector<pair<int,U>> updates;
    for(U& x : a) x = key();
    for(int i=0; i<3*n; ++i) updates.emplace_back(rng()%n, key());
    auto wm = [&](){
        if constexpr(offline) return offline_wavelet_matrix<B>(a,updates);
        else return wavelet_matrix<B>(a);
    }();
    vector<vector<int>> ids(B+1);
    wm.for_each_layer([&](int d, const vector<int>& v){ ids[d] = v; });
    for(int it=0; it<500; ++it){
        if constexpr(offline){
            if(n){
                auto [p,x] = updates[rng()%updates.size()];
                wm.set(p,x,[&](int d, int j, bool on){
                    assert(ids[d][j] == (on ? -1 : p));
                    ids[d][j] = on ? p : -1;
                });
                a[p] = x;
                assert(wm.get(p) == x);
            }
        }
        if(n){
            int p = rng()%n;
            wm.for_each_point(p,[&](int d, int j){ assert(ids[d][j] == p); });
        }
        int l = rng()%(n+1), r = rng()%(n+1);
        if(l > r) swap(l,r);
        U mask = it%3 ? key() : rng();
        U lo = key(), hi = key();
        if(it%3 == 0) lo ^= mask, hi ^= mask;
        if(lo > hi) swap(lo,hi);
        auto t = wm.range(l,r);
        vector<U> v;
        vector<int> want, got;
        for(int j=l; j<r; ++j){
            U x = a[j]^mask;
            v.push_back(x);
            if(lo <= x && x < hi) want.push_back(j);
        }
        sort(v.begin(),v.end());
        assert(t.size() == r-l);
        assert(t.count(lo^mask) == count(v.begin(),v.end(),lo));
        assert(t.count_less(hi,mask) == lower_bound(v.begin(),v.end(),hi)-v.begin());
        assert(t.freq(lo,hi,mask) == (int)want.size());
        if(l < r){
            int k = rng()%(r-l);
            assert(t.kth(k,mask) == v[k]);
        }
        t.visit(lo,hi,[&](int d, int L, int R){
            for(int j=L; j<R; ++j) if(ids[d][j]>=0) got.push_back(ids[d][j]);
        },mask);
        sort(got.begin(),got.end());
        assert(got == want);
    }
}
int main(){
    constexpr U top = 1ULL << 63, mx = ~0ULL;
    vector<U> a = {0, top, mx, mx};
    wavelet_matrix<64> wm(a);
    auto t = wm.range(0,4);
    assert(t.kth(3) == mx && t.count(mx) == 2);
    assert(t.child(1).count(top-1) == 2);
    assert(t.count_less(mx) == 2 && t.kth(0,mx) == 0);
    int seen = 0;
    t.visit(0,1,[&](int d, int l, int r){
        assert(d == 0);
        seen += r-l;
    },mx);
    assert(seen == 2);
    offline_wavelet_matrix<64> dyn(a, {{1,mx},{1,mx}});
    auto u = dyn.range(0,4);
    dyn.set(1,mx);
    assert(u.count(mx) == 3);
    dyn.set(1,top);
    assert(u.count(mx) == 2 && u.kth(1) == top);

    for(int n : {0,1,63,64,65,128,513}){
        test<1,false>(n);
        test<8,true>(n);
        test<64,false>(n);
        test<64,true>(n);
    }
}
