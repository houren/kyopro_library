#include <bits/stdc++.h>
using namespace std;
#include "library/data_structure/wavelet_matrix.cpp"

using U = unsigned long long;
mt19937_64 rng(42);

template<class T>
concept encapsulated_matrix =
    requires(const T& wm, typename T::view v){
        { wm.range(0,0) } -> same_as<typename T::view>;
        v.d; v.l; v.r;
    } &&
    (!requires(T& wm){ wm.bits; }) &&
    (!requires(T& wm){ wm.active; }) &&
    (!requires(T& wm){ wm.build({},{}); }) &&
    (!requires(typename T::view v){ v.tree; }) &&
    (!is_aggregate_v<typename T::view>);

static_assert(encapsulated_matrix<wavelet_matrix<1>>);
static_assert(encapsulated_matrix<offline_wavelet_matrix<1>>);

template<template<int...> class Matrix>
concept has_default_width = requires { typename Matrix<>; };

static_assert(!has_default_width<wavelet_matrix>);
static_assert(!has_default_width<offline_wavelet_matrix>);

auto kth_largest(auto t, long long k){
    return t.descend([&](auto left, auto right){
        long long n = right.size();
        if(k < n) return 1;
        k -= n;
        assert(k < left.size());
        return 0;
    });
}

void test_weighted_kth(){
    vector<int> a = {7,0,3,7,1,0}, w = {0,2,0,3,1,1};
    wavelet_matrix<3> wm(a);
    vector<vector<long long>> s(4);
    wm.for_each_layer([&](int d, const vector<int>& order){
        s[d].push_back(0);
        for(int p : order) s[d].push_back(s[d].back()+w[p]);
    });
    for(int l=0; l<(int)a.size(); ++l){
        vector<U> values;
        for(int r=l+1; r<=(int)a.size(); ++r){
            values.insert(values.end(),w[r-1],a[r-1]);
            sort(values.begin(),values.end());
            auto t = wm.range(l,r);
            for(int i=0; i<(int)values.size(); ++i){
                long long k = i;
                U x = t.descend([&](auto left, auto){
                    long long sum = s[left.d][left.r] - s[left.d][left.l];
                    if(k < sum) return 0;
                    k -= sum;
                    return 1;
                });
                assert(x == values[i]);
            }
        }
    }
}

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
            assert(kth_largest(t,k) == t.kth(r-l-1-k));
        }
        t.visit(lo,hi,[&](int d, int L, int R){
            for(int j=L; j<R; ++j) if(ids[d][j]>=0) got.push_back(ids[d][j]);
        },mask);
        sort(got.begin(),got.end());
        assert(got == want);
    }
}

template<class Matrix>
void test_boundaries(const Matrix& wm, int n){
    for(int p : {0,n}){
        auto empty = wm.range(p,p);
        assert(empty.size() == 0 && empty.freq(0,2) == 0);
        empty.visit(0,2,[](int,int,int){ assert(false); });
    }
    if(!n) return;
    auto t = wm.range(0,n);
    assert(t.count(1) == n && t.count(2) == 0);
    assert(t.count_less(1) == 0 && t.count_less(2) == n);
    assert(t.kth(0) == 1 && t.kth(n-1,1) == 0);
    assert(kth_largest(t,n-1) == 1);
    assert(t.child(1).descend([](auto,auto){ assert(false); return 0; }) == 0);
    assert(t.freq(1,1) == 0 && t.freq(1,2) == n);
    t.visit(1,1,[](int,int,int){ assert(false); });
    assert(wm.range(n-1,n).kth(0) == 1);
    assert(t.kth(0,2) == 3 && t.freq(3,4,2) == n);
}

void test_block_boundaries(){
    for(int n : {0,1,63,64,65,127,128,129}){
        vector<int> a(n,1);
        test_boundaries(wavelet_matrix<1>(a),n);
        test_boundaries(offline_wavelet_matrix<1>(a,{}),n);
    }
    vector<int> a(65,1);
    offline_wavelet_matrix<1> wm(a,{{0,0},{63,0},{64,0}});
    auto t = wm.range(0,65);
    for(int p : {0,63,64}){
        wm.set(p,0);
        wm.set(p,0,[](int,int,bool){ assert(false); });
        assert(wm.range(p,p+1).kth(0) == 0);
    }
    assert(t.count(0) == 3 && t.kth(2) == 0 && t.kth(3) == 1);
    assert(wm.range(1,63).count(0) == 0);
    assert(wm.range(63,65).count(0) == 2);
    for(int p : {64,63,0}) wm.set(p,1);
    test_boundaries(wm,65);
}

template<class T>
void test_full_width(){
    constexpr int width = numeric_limits<T>::digits;
    constexpr T top = T(1) << (width-1), mx = numeric_limits<T>::max();
    vector<T> a = {0, top, mx, mx};
    wavelet_matrix wm(a);
    static_assert(same_as<decltype(wm),wavelet_matrix<width>>);
    auto t = wm.range(0,4);
    assert(t.kth(3) == mx && t.count(mx) == 2);
    assert(kth_largest(t,0) == mx && kth_largest(t,3) == 0);
    assert(kth_largest(t.child(1),0) == top-1);
    assert(t.child(1).count(top-1) == 2);
    assert(t.count_less(mx) == 2 && t.kth(0,mx) == 0);
    int seen = 0;
    t.visit(0,1,[&](int d, int l, int r){
        assert(d == 0);
        seen += r-l;
    },mx);
    assert(seen == 2);
    offline_wavelet_matrix dyn(a, {{1,mx},{1,mx}});
    static_assert(same_as<decltype(dyn),offline_wavelet_matrix<width>>);
    auto u = dyn.range(0,4);
    dyn.set(1,mx);
    assert(dyn.get(1) == mx && u.count(mx) == 3);
    dyn.set(1,top);
    assert(u.count(mx) == 2 && u.kth(1) == top);
}

void test_deduction(){
    vector<int> a = {0, INT_MAX};
    wavelet_matrix wm(a);
    static_assert(same_as<decltype(wm),wavelet_matrix<31>>);
    assert(wm.range(0,2).kth(1) == INT_MAX);
    vector<long long> b = {0, 1};
    vector<pair<int,long long>> updates = {{0,LLONG_MAX}};
    offline_wavelet_matrix dyn(b,updates);
    static_assert(same_as<decltype(dyn),offline_wavelet_matrix<63>>);
    dyn.set(0,LLONG_MAX);
    assert(dyn.range(0,2).kth(1) == LLONG_MAX);
    wavelet_matrix<1> small(b);
    assert(small.range(0,2).d == 1);
    constexpr __uint128_t high = __uint128_t(1) << 64;
    vector<__uint128_t> c = {1,high+1};
    wavelet_matrix<65> wide(c);
    auto t = wide.range(0,2);
    assert(t.count(1) == 1 && t.kth(1) == high+1);
    assert(t.freq(high,high+2) == 1 && t.count_less(high<<1) == 2);
    assert(t.kth(0,high<<1) == (high<<1)+1);
}

int main(){
    test_weighted_kth();
    test_block_boundaries();
    test_deduction();
    test_full_width<U>();
    test_full_width<__int128_t>();
    test_full_width<__uint128_t>();
    for(int n : {0,1,63,64,65,128,513}){
        test<1,false>(n);
        test<8,true>(n);
        test<64,false>(n);
        test<64,true>(n);
    }
}
