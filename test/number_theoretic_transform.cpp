#include <bits/stdc++.h>
using namespace std;
#include "library/math/number_theoretic_transform.cpp"

int main(){
    using ntt = number_theoretic_transform;
    using mint = ntt::mint;
    mt19937 rng(93);
    for(int n = 1; n <= (1 << 16); n *= 2){
        vector<mint> a(n);
        for(auto& x : a) x = rng();
        auto f = a;
        ntt::forward(f);
        if(n <= 128){
            int j = 0;
            for(int i = 0; i < n; ++i){
                mint w = mint(3).pow((mint::mod() - 1) / n * j), y = 0;
                for(int k = n - 1; k >= 0; --k) y = y * w + a[k];
                assert(y == f[i]);
                int bit = n / 2;
                while(j & bit) j ^= bit, bit /= 2;
                j ^= bit;
            }
        }
        ntt::inverse(f);
        assert(f == a);
    }
    for(int n : {0,1,7,8,9,39,40,41,63,64,65,256,513}){
        for(int m : {0,1,40,41,64,65,129}){
            vector<mint> a(n), b(m), c(n && m ? n+m-1 : 0);
            for(auto& x : a) x = rng();
            for(auto& x : b) x = rng();
            for(int i = 0; i < n; ++i)
                for(int j = 0; j < m; ++j) c[i+j] += a[i] * b[j];
            assert(ntt::convolution(a, b) == c);
        }
    }
}
