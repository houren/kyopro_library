#pragma once
#include "bostan_mori.cpp"

fps berlekamp_massey(const fps& a){
    using mint = fps::mint;
    assert(a.size() <= (1 << 22));
    // current = 1 - c[0] x - ...。末尾の 0 も漸化式の次数に含める。
    fps current{1}, previous{1};
    mint last_error = 1;
    int shift = 1;
    for(int i = 0; i < int(a.size()); ++i, ++shift){
        int d = current.size() - 1;
        mint error = a[i];
        for(int j = 1; j <= d; ++j) error += current[j] * a[i-j];
        if(error == 0) continue;

        // 次数を増やすときだけ、補正前の式と誤差を次回の基準にする。
        fps saved;
        if(2*d <= i){
            saved = current;
            current.resize(i + 2 - d);
        }
        mint scale = error / last_error;
        for(int j = 0; j < int(previous.size()); ++j)
            current[shift + j] -= scale * previous[j];
        if(2*d <= i){
            previous = move(saved);
            last_error = error;
            shift = 0;
        }
    }
    current.erase(current.begin());
    for(auto& x : current) x = -x;
    return current;
}

fps::mint kth_term(const fps& a, long long k){
    assert(!a.empty() && a.size() <= (1 << 22) && k >= 0);
    if(k < int(a.size())) return a[k];
    auto c = berlekamp_massey(a);
    if(c.empty()) return 0;
    return linear_recurrence(a.pre(c.size()), c, k);
}
