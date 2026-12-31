#pragma once
#include "montgomery_modint.cpp"

class number_theoretic_transform {
public:
    using mint = montgomery_modint<998244353>;
private:
    // ブロック番号のビット反転順に回転因子を更新する。
    template<bool INVERSE>
    static constexpr auto steps(){
        array<mint, 23> step{};
        mint product = 1;
        for(int i = 0; i < 21; ++i){
            mint root = mint(3).pow((mint::mod() - 1) >> (i + 3));
            if(INVERSE) root = root.inv();
            step[i] = root * product;
            product /= root;
        }
        return step;
    }

    template<bool INVERSE>
    static void stage(vector<mint>& a, int width){
        static constexpr auto step = steps<INVERSE>();
        constexpr mint I = step[0] * step[0];
        mint w = 1;
        int d = width / 4;
        for(int l = 0, block = 0; l < int(a.size()); l += width, ++block){
            mint w2 = w * w, w3 = w2 * w;
            for(int j = l; j < l + d; ++j){
                mint x = a[j], y = a[j + d], z = a[j + 2*d], t = a[j + 3*d];
                if constexpr(INVERSE){
                    mint u = x + y, v = x - y, s = z + t, r = (z - t) * I;
                    a[j] = u + s;
                    a[j + d] = (v + r) * w;
                    a[j + 2*d] = (u - s) * w2;
                    a[j + 3*d] = (v - r) * w3;
                }else{
                    y *= w;
                    z *= w2;
                    t *= w3;
                    mint u = x + z, v = x - z, s = y + t, r = (y - t) * I;
                    a[j] = u + s;
                    a[j + d] = u - s;
                    a[j + 2*d] = v + r;
                    a[j + 3*d] = v - r;
                }
            }
            w *= step[countr_one(unsigned(block))];
        }
    }
    // 段数が奇数なら最も幅の広い段だけ radix-2 にする。
    static void split(vector<mint>& a){
        int d = a.size() / 2;
        for(int i = 0; i < d; ++i){
            mint x = a[i], y = a[i + d];
            a[i] = x + y;
            a[i + d] = x - y;
        }
    }
public:
    static void forward(vector<mint>& a){
        assert(has_single_bit(a.size()) && a.size() <= (1 << 23));
        int n = a.size();
        if(countr_zero(unsigned(n)) % 2){
            split(a);
            n /= 2;
        }
        for(int w = n; w >= 4; w /= 4) stage<false>(a, w);
    }
    static void inverse(vector<mint>& a){
        assert(has_single_bit(a.size()) && a.size() <= (1 << 23));
        int n = a.size();
        for(int w = 4; w <= n; w *= 4) stage<true>(a, w);
        if(countr_zero(unsigned(n)) % 2) split(a);
        mint scale = mint(n).inv();
        for(auto& x : a) x *= scale;
    }
    static vector<mint> convolution(vector<mint> a, vector<mint> b){
        if(a.empty() || b.empty()) return {};
        size_t len = a.size() + b.size() - 1;
        assert(len <= (1 << 23));
        if(a.size() > b.size()) swap(a, b);
        if(a.size() <= 40){
            vector<mint> c(len);
            for(size_t i = 0; i < a.size(); ++i)
                for(size_t j = 0; j < b.size(); ++j) c[i+j] += a[i] * b[j];
            return c;
        }
        a.resize(bit_ceil(len));
        b.resize(a.size());
        forward(a);
        forward(b);
        for(size_t i = 0; i < a.size(); ++i) a[i] *= b[i];
        inverse(a);
        a.resize(len);
        return a;
    }
};
