#pragma once
#include "euler_tour.cpp"

template<class T = long long, class Op = plus<T>>
struct heavy_light_decomposition : tree_detail::paths {
private:
    struct segment {
        T forward, backward;
    };
    Op op;
    T unit;
    int n;
    vector<segment> data;

    segment combine(const segment& a, const segment& b) const {
        return {op(a.forward, b.forward), op(b.backward, a.backward)};
    }

    segment fold(int l, int r) const {
        segment left{unit, unit}, right{unit, unit};
        for(l += n, r += n; l < r; l >>= 1, r >>= 1){
            if(l & 1) left = combine(left, data[l++]);
            if(r & 1) right = combine(data[--r], right);
        }
        return combine(left, right);
    }

public:
    explicit heavy_light_decomposition(const vector<vector<int>>& g, int root = 0)
        : paths(g, root, true), op(), unit(), n(g.size()), data(2 * n, {unit, unit}){}

    heavy_light_decomposition(const vector<vector<int>>& g, const vector<T>& a, int root = 0)
        : heavy_light_decomposition(g, a, Op{}, T{}, root){}

    heavy_light_decomposition(const vector<vector<int>>& g, const vector<T>& a,
                              Op op, T unit, int root = 0)
        : paths(g, root, true), op(op), unit(unit), n(g.size()), data(2 * n, {unit, unit}){
        assert(a.size() == g.size());
        for(int v : order) data[n + in[v]] = {a[v], a[v]};
        for(int i = n - 1; i > 0; --i) data[i] = combine(data[2 * i], data[2 * i + 1]);
    }

    T get(int v) const {
        check_vertex(v);
        return data[n + in[v]].forward;
    }

    void set(int v, T x){
        check_vertex(v);
        int i = n + in[v];
        data[i] = {x, x};
        while((i >>= 1) > 0) data[i] = combine(data[2 * i], data[2 * i + 1]);
    }

    void add(int v, T x){ set(v, get(v) + x); }

    T subtree_prod(int v, bool edge = false) const {
        auto [l, r] = subtree(v, edge);
        return fold(l, r).forward;
    }

    // u 側は逆順、v 側は再帰から戻るときに正順で渡す。再帰は軽い辺の本数まで。
    template<class F>
    void path(int u, int v, F&& f, bool edge = false) const {
        check_vertex(u);
        check_vertex(v);
        auto visit = [&](int l, int r, bool reverse){
            if(l == r) return;
            if constexpr(is_invocable_v<F&, int, int, bool>) f(l, r, reverse);
            else f(l, r);
        };
        auto split = [&](auto& self, int a, int b) -> void {
            if(head[a] == head[b]){
                visit(min(in[a], in[b]) + edge, max(in[a], in[b]) + 1, in[a] > in[b]);
            }else if(depth[head[a]] >= depth[head[b]]){
                visit(in[head[a]], in[a] + 1, true);
                self(self, parent[head[a]], b);
            }else{
                self(self, a, parent[head[b]]);
                visit(in[head[b]], in[b] + 1, false);
            }
        };
        split(split, u, v);
    }

    T prod(int u, int v, bool edge = false) const {
        T result = unit;
        path(u, v, [&](int l, int r, bool reverse){
            auto s = fold(l, r);
            result = op(result, reverse ? s.backward : s.forward);
        }, edge);
        return result;
    }
};
