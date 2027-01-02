#include <bits/stdc++.h>
using namespace std;
#include "library/math/formal_power_series.cpp"

using mint = fps::mint;

fps naive(const fps& a, const fps& b, int n){
    fps c(n);
    for(int i = 0; i < min(n, int(a.size())); ++i)
        for(int j = 0; j < min(n-i, int(b.size())); ++j) c[i+j] += a[i] * b[j];
    return c;
}

int main(){
    assert(fps{}.taylor_shift(2).empty());
    assert(fps({1,2,3}).taylor_shift(2) == fps({17,14,3}));
    assert(fps({1,2,0}).taylor_shift(-1) == fps({-1,2,0}));
    assert(interpolate({}, {}).empty());
    assert(interpolate({0}, {7}) == fps{7});
    assert(interpolate({1,3,5}, {6,34,86}) == fps({1,2,3}));
    assert(interpolate({2,0,-1}, {5,5,5}) == fps({5,0,0}));
    assert(fps{}.pre(3) == fps(3));
    assert(fps{}.inv().empty() && fps{}.log().empty() && fps{}.exp().empty());
    assert(fps{}.exp(3) == fps({1,0,0}));
    assert(fps{}.pow(0,3) == fps({1,0,0}));
    assert(fps({0,1}).pow(LLONG_MAX,5) == fps(5));
    assert(fps({-1}).pow(LLONG_MAX,1) == fps{-1});
    assert(fps({0,0,1}).pow(2,2) == fps(2));
    assert(fps({1,2,3}).inv(4) == fps({1,-2,1,4}));
    assert(3 * fps({1,2}) / 2 == fps({mint(3)/2,3}));
    assert(fps({0,1}).exp(3) == fps({1,1,mint(1)/2}));
    assert(fps({1,2,3}).eval({0,1,1}) == fps({1,6,6}));
    assert(fps{}.eval({0,1}) == fps(2));
    assert(fps{1}.eval({}).empty());
    auto [q,r] = fps({1,2,1,0}).divmod({1,1,0});
    assert(q == fps({1,1}) && r.empty());
    mt19937 rng(145);
    for(int n : {1,2,3,7,8,9,39,40,41,47,48,49,63,64,65,127,128,129,513}){
        fps f(n), x(n), y(n);
        for(auto& v : f) v = rng();
        for(int i = 0; i < n; ++i) x[i] = i*i;
        shuffle(x.begin(), x.end(), rng);
        for(int i = 0; i < n; ++i)
            for(int j = n-1; j >= 0; --j) y[i] = y[i] * x[i] + f[j];
        assert(f.eval(x) == y);
        assert(interpolate(x,y) == f);
        fps repeated(n, 3);
        for(int len : {0,1,n-1,n+1,2*n+1}){
            fps p = f.pre(len);
            if(len) p.back() = 7;
            mint value = 0;
            for(int i = len-1; i >= 0; --i) value = value * 3 + p[i];
            assert(p.eval(repeated) == fps(n, value));
        }
        assert(interpolate(x,fps(n)) == fps(n));
        mint c = rng();
        fps shifted(n);
        for(int i = n-1; i >= 0; --i){
            for(int j = n-1; j > 0; --j) shifted[j] = shifted[j]*c + shifted[j-1];
            shifted[0] = shifted[0]*c + f[i];
        }
        assert(f.taylor_shift(c) == shifted);
        assert(shifted.taylor_shift(-c) == f && f.taylor_shift(0) == f);
    }
    for(int n : {1,2,3,7,8,9,31,40,41,63,64,65,127,128,129,257,512,513}){
        for(int rep = 0; rep < 4; ++rep){
            fps f(n + rep), g(n / 2 + 1);
            for(auto& x : f) x = rng();
            for(auto& x : g) x = rng();
            g.back() = 1;
            assert(f.integral().diff() == f);
            assert((f + g) - g == f);
            auto [a,b] = f.divmod(g);
            assert(a*g + b == f && b.size() < g.size());
            auto y = f.eval(g);
            for(size_t i = 0; i < g.size(); ++i){
                mint x = 0;
                for(auto it = f.rbegin(); it != f.rend(); ++it) x = x * g[i] + *it;
                assert(x == y[i]);
            }
            fps one = fps{1}.pre(n);
            f[0] = 7;
            assert(naive(f, f.inv(n), n) == one);
            f[0] = 0;
            fps e = one;
            for(int i = 1; i < n; ++i){
                for(int j = 1; j <= i; ++j) e[i] += j * f[j] * e[i-j];
                e[i] /= i;
            }
            assert(f.exp(n) == e && e.log() == f.pre(n));
            fill_n(f.begin(), min(rep, n), mint(0));
            if(rep == 0) f[0] = 3;
            auto p = one;
            for(int k = 0; k <= 4; ++k){
                assert(f.pow(k,n) == p);
                p = naive(p, f, n);
            }
        }
    }
}
