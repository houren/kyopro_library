#pragma once
#include "formal_power_series.cpp"

fps::mint bostan_mori(fps f, fps g, long long k){
    using mint = fps::mint;
    using ntt = number_theoretic_transform;
    assert(k >= 0 && !g.empty() && g[0] != 0);
    assert(f.size() <= (1 << 22) && g.size() <= (1 << 22) + 1);
    while(true){
        if(k < int(f.size())) f.resize(k + 1);
        if(k < int(g.size())) g.resize(k + 1);
        while(!f.empty() && f.back() == 0) f.pop_back();
        while(g.back() == 0) g.pop_back();
        if(f.empty()) return 0;
        if(g.size() == 1) return k < int(f.size()) ? f[k] / g[0] : mint(0);

        int d = g.size() - 1, n = max(int(f.size()), d);
        int parity = k & 1;
        int len = (int(f.size()) + d + 1 - parity) / 2;
        if(n <= 32){
            fps neg = g;
            for(int i = 1; i <= d; i += 2) neg[i] = -neg[i];
            f = move(f) * neg;
            g = move(g) * move(neg);
            for(int i = 0; i <= d; ++i) g[i] = g[2*i];
        }else{
            int m = bit_ceil(unsigned(n));
            mint top = g[d] * g[d];
            f.resize(2*m);
            g.resize(2*m);
            ntt::forward(f);
            ntt::forward(g);
            // ビット反転順で隣り合う点は x と -x。分母の積は x² の多項式。
            for(int i = 0; i < m; ++i){
                mint a = g[2*i], b = g[2*i+1];
                f[2*i] *= b;
                f[2*i+1] *= a;
                g[i] = a * b;
            }
            ntt::inverse(f);
            g.resize(m);
            ntt::inverse(g);
            // d = m のときだけ最高次が定数項に折り返す。ここでは m は偶数。
            if(d == m){
                g[0] -= top;
                g.push_back(top);
            }
        }
        for(int i = 0; i < len; ++i) f[i] = f[2*i + parity];
        f.resize(len);
        g.resize(d + 1);
        k >>= 1;
    }
}

fps::mint linear_recurrence(const fps& a, const fps& c, long long k){
    assert(!a.empty() && a.size() == c.size() && a.size() <= (1 << 22) && k >= 0);
    int d = a.size();
    if(k < d) return a[k];
    fps g(d + 1);
    g[0] = 1;
    for(int i = 0; i < d; ++i) g[i+1] = -c[i];
    fps f = a * g;
    f.resize(d);
    return bostan_mori(move(f), move(g), k);
}
