#include <bits/stdc++.h>
using namespace std;
#include "library/math/bostan_mori.cpp"

using mint = fps::mint;

int main(){
    assert(bostan_mori({0,1}, {1,-1,-1}, 10) == 55);
    assert(linear_recurrence({0,1}, {1,1}, 10) == 55);
    assert(linear_recurrence({1,2}, {3,4}, 2) == 10);
    assert(linear_recurrence({1,2}, {0,0}, 2) == 0);
    assert(bostan_mori({}, {1}, LLONG_MAX) == 0);
    assert(bostan_mori({1,2,3}, {2,0}, 2) == mint(3)/2);
    assert(bostan_mori({1}, {2,-6}, LLONG_MAX) == mint(3).pow(LLONG_MAX)/2);
    assert(linear_recurrence({7}, {5}, LLONG_MAX) == 7 * mint(5).pow(LLONG_MAX));

    mt19937 rng(841);
    for(int d : {1,2,3,16,31,32,33,63,64,65,127,128,129,256}){
        fps a(d), c(d);
        for(auto& x : a) x = rng();
        for(auto& x : c) x = rng();
        fps seq = a;
        for(int i = d; i <= 3*d+1; ++i){
            mint x = 0;
            for(int j = 0; j < d; ++j) x += c[j] * seq[i-1-j];
            seq.push_back(x);
        }
        for(int k : {0,d-1,d,d+1,3*d,3*d+1})
            assert(linear_recurrence(a,c,k) == seq[k]);

        // 周期 d の列で、2 の冪の次数と大きな添字を同時に検査する。
        c.assign(d, 0);
        c.back() = 1;
        for(long long k : {1000000000000000000LL, LLONG_MAX})
            assert(linear_recurrence(a,c,k) == a[k%d]);

        for(int n : {1,d/2,d,d+1,2*d+3}){
            fps f(n), g(d+1);
            for(auto& x : f) x = rng();
            for(auto& x : g) x = rng();
            g[0] = 17;
            fps h(4*d+6);
            for(int i = 0; i < int(h.size()); ++i){
                mint x = i < n ? f[i] : mint(0);
                for(int j = 1; j <= min(i,d); ++j) x -= g[j] * h[i-j];
                h[i] = x / g[0];
            }
            for(int k : {0,1,d,d+1,4*d,4*d+1,int(rng()%h.size())})
                assert(bostan_mori(f,g,k) == h[k]);
        }
    }
}
