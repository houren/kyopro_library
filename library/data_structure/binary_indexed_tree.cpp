#pragma once

template<class T = long long>
struct binary_indexed_tree {
private:
    int n;
    vector<T> data;

public:
    explicit binary_indexed_tree(int n = 0) : n(n){
        assert(0 <= n && n < INT_MAX);
        data.resize(n + 1);
    }

    explicit binary_indexed_tree(const vector<T>& a) : n(a.size()){
        assert(a.size() < INT_MAX);
        data.resize(n + 1);
        for(int i = 1; i <= n; ++i){
            data[i] += a[i - 1];
            unsigned parent = unsigned(i) + (i & -i);
            if(parent <= unsigned(n)) data[parent] += data[i];
        }
    }

    void add(int i, T x){
        assert(0 <= i && i < n);
        for(unsigned p = i + 1; p <= unsigned(n); p += p & -p) data[p] += x;
    }

    T sum(int i) const {
        assert(0 <= i && i <= n);
        T result{};
        for(; i > 0; i &= i - 1) result += data[i];
        return result;
    }

    T sum(int l, int r) const {
        assert(0 <= l && l <= r && r <= n);
        return sum(r) - sum(l);
    }

    int lower_bound(T w) const {
        unsigned pos = 0;
        for(unsigned step = bit_floor(unsigned(n)); step; step >>= 1){
            unsigned next = pos + step;
            if(next <= unsigned(n) && data[next] < w){
                pos = next;
                w -= data[next];
            }
        }
        return pos;
    }
};
