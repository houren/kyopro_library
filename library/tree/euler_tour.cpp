#pragma once

#include "../data_structure/binary_indexed_tree.cpp"

namespace tree_detail {

struct layout {
    vector<int> in, out, order, parent, depth;

    explicit layout(const vector<vector<int>>& g, int root){
        assert(!g.empty() && g.size() <= INT_MAX / 2);
        int n = g.size();
        assert(0 <= root && root < n);
        in.assign(n, -1);
        out.resize(n);
        parent.assign(n, -1);
        depth.resize(n);
        order.reserve(n);

        // 親に戻るときは、次の隣接頂点から探索を再開する。
        vector<int> next(n);
        int v = root;
        while(v != -1){
            if(next[v] == 0){
                in[v] = order.size();
                order.push_back(v);
            }
            if(next[v] == int(g[v].size())){
                out[v] = order.size();
                v = parent[v];
                continue;
            }
            int u = g[v][next[v]++];
            if(u == parent[v]) continue;
            assert(0 <= u && u < n && in[u] == -1);
            parent[u] = v;
            depth[u] = depth[v] + 1;
            v = u;
        }
        assert(int(order.size()) == n);
    }

    pair<int, int> subtree(int v, bool edge = false) const {
        assert(0 <= v && v < int(in.size()));
        return {in[v] + edge, out[v]};
    }

    // 入場済みの頂点のうち、祖先だけがまだ退場していない。
    int enter(int v) const {
        assert(0 <= v && v < int(in.size()));
        return 2 * in[v] - depth[v];
    }

    int leave(int v) const {
        assert(0 <= v && v < int(in.size()));
        return 2 * out[v] - depth[v] - 1;
    }

    vector<int> walk() const {
        vector<int> result(2 * order.size() - 1);
        for(int v : order){
            result[enter(v)] = v;
            if(parent[v] != -1) result[leave(v)] = parent[v];
        }
        return result;
    }
};

struct paths : layout {
protected:
    vector<int> head;

private:
    vector<int> chain_pos, chain_order;

protected:
    paths(const vector<vector<int>>& g, int root, bool heavy_first) : layout(g, root){
        int n = g.size();
        vector<int> heavy(n, -1);
        auto size = [&](int v){ return out[v] - in[v]; };
        for(int v : order){
            if(v == root) continue;
            int& child = heavy[parent[v]];
            if(child == -1 || size(v) > size(child)) child = v;
        }

        head.resize(n);
        chain_pos.resize(n);
        chain_order.reserve(n);
        vector<int> pending{root};
        while(!pending.empty()){
            int top = pending.back();
            pending.pop_back();
            for(int v = top; v != -1; v = heavy[v]){
                head[v] = top;
                chain_pos[v] = chain_order.size();
                chain_order.push_back(v);
                for(int u : views::reverse(g[v]))
                    if(u != parent[v] && u != heavy[v]) pending.push_back(u);
            }
        }
        // Euler Tour は入力順を保ち、HLD は重い子を先に訪れる。
        if(heavy_first){
            for(int v : order) out[v] = chain_pos[v] + size(v);
            in = move(chain_pos);
            order = move(chain_order);
        }
    }

    void check_vertex(int v) const {
        assert(0 <= v && v < int(in.size()));
    }

public:
    int lca(int u, int v) const {
        check_vertex(u);
        check_vertex(v);
        while(head[u] != head[v]){
            if(depth[head[u]] < depth[head[v]]) swap(u, v);
            u = parent[head[u]];
        }
        return depth[u] < depth[v] ? u : v;
    }

    int dist(int u, int v) const {
        int a = lca(u, v);
        return depth[u] + depth[v] - 2 * depth[a];
    }

    int prev(int v, int k) const {
        check_vertex(v);
        assert(k >= 0);
        if(k > depth[v]) return -1;
        while(depth[v] - k < depth[head[v]]){
            k -= depth[v] - depth[head[v]] + 1;
            v = parent[head[v]];
        }
        if(chain_order.empty()) return order[in[v] - k];
        return chain_order[chain_pos[v] - k];
    }

    int jump(int u, int v, int k) const {
        assert(k >= 0);
        int a = lca(u, v);
        int up = depth[u] - depth[a];
        int length = up + depth[v] - depth[a];
        if(k > length) return -1;
        return k <= up ? prev(u, k) : prev(v, length - k);
    }
};

} // namespace tree_detail

template<class T = long long>
struct euler_tour : tree_detail::paths {
private:
    binary_indexed_tree<T> values, diff;

public:
    explicit euler_tour(const vector<vector<int>>& g, int root = 0)
        : paths(g, root, false), values(g.size()), diff(g.size()){}

    euler_tour(const vector<vector<int>>& g, const vector<T>& a, int root = 0)
        : paths(g, root, false){
        assert(a.size() == g.size());
        int n = g.size();
        vector<T> data(n), delta(n);
        for(int v : order){
            data[in[v]] = a[v];
            delta[in[v]] += a[v];
            if(out[v] < n) delta[out[v]] -= a[v];
        }
        values = binary_indexed_tree<T>(data);
        diff = binary_indexed_tree<T>(delta);
    }

    T get(int v) const {
        check_vertex(v);
        return values.sum(in[v], in[v] + 1);
    }

    void add(int v, T x){
        check_vertex(v);
        values.add(in[v], x);
        diff.add(in[v], x);
        if(out[v] < int(order.size())) diff.add(out[v], -x);
    }

    void set(int v, T x){ add(v, x - get(v)); }

    T subtree_prod(int v, bool edge = false) const {
        auto [l, r] = subtree(v, edge);
        return values.sum(l, r);
    }

    T prod(int u, int v, bool edge = false) const {
        int a = lca(u, v);
        // 差分の累積和は根からの経路和。LCA より下の 2 本を足す。
        T result = diff.sum(in[a] + 1, in[u] + 1) + diff.sum(in[a] + 1, in[v] + 1);
        if(!edge) result += get(a);
        return result;
    }
};
