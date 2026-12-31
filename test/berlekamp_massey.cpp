#include <bits/stdc++.h>
using namespace std;
#include "library/math/berlekamp_massey.cpp"

int main(){
    assert(berlekamp_massey({}).empty());
    assert(berlekamp_massey(fps(10)).empty());
    assert(berlekamp_massey({1,0,0,0}) == fps{0});
    assert(berlekamp_massey({0,0,0,7}).size() == 4);
    assert(kth_term({0,0}, LLONG_MAX) == 0);
    assert(kth_term({0,1,1,2}, 10) == 55);
    assert(kth_term({1,3}, LLONG_MAX) == fps::mint(3).pow(LLONG_MAX));
    fps a{1,2,10,38,154,614};
    assert(berlekamp_massey(a) == fps({3,4}));
    assert(kth_term(a, 0) == 1 && kth_term(a, 6) == 2458);

    mt19937 rng(319);
    for(int d : {1,2,3,7,8,9,31,32,33,64,129}){
        for(int rep = 0; rep < 8; ++rep){
            fps seq(d), c(d);
            for(auto& x : c) x = rng();
            if(rep == 0){
                // 最初の非零項が d-1 番目なので、次数 d 未満では表せない。
                seq.back() = 1;
            }else{
                for(auto& x : seq) x = rng();
                if(rep == 1) c.back() = 0;
            }
            for(int i = d; i <= 5*d; ++i){
                fps::mint v = 0;
                for(int j = 0; j < d; ++j) v += c[j] * seq[i-1-j];
                seq.push_back(v);
            }
            auto prefix = seq.pre(2*d);
            auto found = berlekamp_massey(prefix);
            if(rep == 0) assert(found == c);
            assert(found.size() <= c.size());
            for(int k : {2*d-1,2*d,2*d+1,5*d}) assert(kth_term(prefix,k) == seq[k]);
        }
    }
}
