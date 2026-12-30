#pragma once
template<int B> class wavelet_matrix;
template<int B> class offline_wavelet_matrix;

namespace wavelet_detail {
// 各段のビット列。更新版では並べ替え後の有効フラグも同じ形式で持つ。
template<bool mutable_rank>
class rank_bits{
    using U = unsigned long long;
    vector<U> bits;
    vector<int> sum;
public:
    explicit rank_bits(int n): bits(n/64+1), sum(bits.size()+1) {}
    int get(int p) const { return bits[p/64] >> (p%64) & 1; }
    void mark(int p){ bits[p/64] |= 1ULL << (p%64); }
    void build(){
        for(int i=1; i<(int)sum.size(); ++i){
            sum[i] += __builtin_popcountll(bits[i-1]);
            int j = mutable_rank ? i+(i&-i) : i+1;
            if(j < (int)sum.size()) sum[j] += sum[i];
        }
    }
    int rank(int p) const {
        int ans = __builtin_popcountll(bits[p/64] & ((1ULL << (p%64))-1));
        if constexpr(mutable_rank){
            for(int i=p/64; i; i-=i&-i) ans += sum[i];
        }else ans += sum[p/64];
        return ans;
    }
    void flip(int p){
        static_assert(mutable_rank);
        U bit = 1ULL << (p%64);
        int delta = bits[p/64] & bit ? -1 : 1;
        bits[p/64] ^= bit;
        for(int i=p/64+1; i<(int)sum.size(); i+=i&-i) sum[i] += delta;
    }
};

template<int B, bool offline>
class wavelet_base{
    friend class ::wavelet_matrix<B>;
    friend class ::offline_wavelet_matrix<B>;
    wavelet_base() = default;
    using U = conditional_t<(B <= 64), unsigned long long, __uint128_t>;
    static constexpr int width = numeric_limits<U>::digits;
    static_assert(1 <= B && B <= width);

    template<class T>
    static U key(T x){
        static_assert(numeric_limits<T>::is_integer);
        if constexpr(numeric_limits<T>::is_signed) assert(x >= 0);
        if constexpr(numeric_limits<T>::digits > B) assert((x >> B) == 0);
        return U(x);
    }
    class view{
        friend class wavelet_base;
        const wavelet_base* tree;
        view(const wavelet_base* tree, int d, int l, int r)
            : tree(tree), d(d), l(l), r(r) {}
    public:
        int d, l, r; // 残り d bit。対応するデータは段 d の [l,r)。
        long long size() const { return tree->size(l, r, d); }
        view child(int b) const {
            assert(d && (b == 0 || b == 1));
            return {tree, d-1, tree->map_pos(l,d-1,b), tree->map_pos(r,d-1,b)};
        }
        // f(left, right) が選んだ枝を上位ビットから連結する。
        template<class F>
        U descend(F&& f) const {
            auto t = *this;
            U ans = 0;
            while(t.d){
                int i = t.d-1;
                int a = tree->bits[i].rank(t.l), b = tree->bits[i].rank(t.r);
                const view left{tree, i, t.l-a, t.r-b};
                const view right{tree, i, tree->mid[i]+a, tree->mid[i]+b};
                int bit = f(left, right);
                assert(bit == 0 || bit == 1);
                ans = (ans << 1) | bit;
                t = bit ? right : left;
            }
            assert(t.size() > 0);
            return ans;
        }
        long long count(U x) const {
            auto t = *this;
            if(d < width && (x >> d)) return 0;
            while(t.d) t = t.child(x >> (t.d-1) & 1);
            return t.size();
        }
        U kth(long long k, U mask = 0) const {
            assert(0 <= k && k < size());
            auto t = *this;
            U ans = d == width ? 0 : (mask >> d) << d;
            while(t.d){
                int i = t.d-1, b = mask >> i & 1;
                auto left = t.child(b);
                long long n = left.size();
                if(k < n) t = left;
                else {
                    k -= n;
                    ans |= U(1) << i;
                    t = t.child(b^1);
                }
            }
            return ans;
        }
        long long count_less(U x, U mask = 0) const {
            if(d < width && (x >> d) != (mask >> d))
                return x > mask ? size() : 0;
            auto t = *this;
            long long ans = 0;
            while(t.d){
                int i = t.d-1, b = mask >> i & 1;
                if(x >> i & 1){
                    ans += t.child(b).size();
                    b ^= 1;
                }
                t = t.child(b);
            }
            return ans;
        }
        long long freq(U lo, U hi, U mask = 0) const {
            assert(lo <= hi);
            return count_less(hi, mask) - count_less(lo, mask);
        }

        // lo <= (a[p] ^ mask) < hi を満たす部分木を列挙。
        template<class F>
        void visit(U lo, U hi, F f, U mask = 0) const {
            assert(lo <= hi);
            if(lo == hi) return;
            auto dfs = [&](auto& self, view t, U low) -> void {
                U high = low | (t.d ? ~U(0) >> (width-t.d) : 0);
                if(high < lo || hi <= low || !t.size()) return;
                if(lo <= low && high < hi){
                    f(t.d, t.l, t.r);
                    return;
                }
                int i = t.d-1, b = mask >> i & 1;
                self(self, t.child(b), low);
                self(self, t.child(b^1), low | (U(1) << i));
            };
            dfs(dfs, *this, d == width ? 0 : (mask >> d) << d);
        }
    };
    view root(int l, int r) const { return {this, B, l, r}; }
    vector<rank_bits<false>> bits;
    vector<rank_bits<true>> active;
    int mid[B];

    // bits[i] は bit i で分ける前、active[i] は分けた後の順序。
    void build(vector<U> a, vector<char> on){
        int n = a.size();
        bits.assign(B, rank_bits<false>(n));
        if constexpr(offline){
            active.assign(B+1, rank_bits<true>(n));
            for(int j=0; j<n; ++j) if(on[j]) active[B].mark(j);
            active[B].build();
        }
        vector<U> tmp(n);
        vector<char> next(on.size());
        for(int i=B-1; i>=0; --i){
            for(int j=0; j<n; ++j) if(a[j] >> i & 1) bits[i].mark(j);
            bits[i].build();
            mid[i] = n - bits[i].rank(n);
            int pos[] = {0, mid[i]};
            for(int j=0; j<n; ++j){
                int k = pos[a[j] >> i & 1]++;
                tmp[k] = a[j];
                if constexpr(offline){
                    next[k] = on[j];
                    if(on[j]) active[i].mark(k);
                }
            }
            a.swap(tmp);
            if constexpr(offline){
                on.swap(next);
                active[i].build();
            }
        }
    }
    // 各段の元添字を順に渡す。order はコールバック内のみ有効。
    template<class F>
    void layers(vector<int> order, F f) const {
        vector<int> tmp(order.size());
        f(B, as_const(order));
        for(int i=B-1; i>=0; --i){
            int pos[] = {0, mid[i]};
            for(int j=0; j<(int)order.size(); ++j){
                int b = bits[i].get(j);
                tmp[pos[b]++] = order[j];
            }
            order.swap(tmp);
            f(i, as_const(order));
        }
    }
    template<class F>
    void path(int j, F f) const {
        f(B,j);
        for(int i=B-1; i>=0; --i){
            int b = bits[i].get(j);
            j = map_pos(j,i,b);
            f(i,j);
        }
    }
    int map_pos(int p, int i, int b) const {
        int ones = bits[i].rank(p);
        return b ? mid[i]+ones : p-ones;
    }
    int size(int l, int r, int d) const {
        if constexpr(offline){
            return active[d].rank(r) - active[d].rank(l);
        }
        return r-l;
    }
};
} // namespace wavelet_detail

template<int B>
class wavelet_matrix : private wavelet_detail::wavelet_base<B,false>{
    using U = typename wavelet_detail::wavelet_base<B,false>::U;
    int n;
public:
    using view = typename wavelet_detail::wavelet_base<B,false>::view;
    template<class T>
    explicit wavelet_matrix(const vector<T>& a): n(a.size()){
        vector<U> keys;
        keys.reserve(n);
        for(T x : a) keys.push_back(this->key(x));
        this->build(move(keys), {});
    }
    template<class F>
    void for_each_layer(F f) const {
        vector<int> order(n);
        iota(order.begin(), order.end(), 0);
        this->layers(move(order), f);
    }
    template<class F>
    void for_each_point(int p, F f) const {
        assert(0 <= p && p < n);
        this->path(p, f);
    }
    view range(int l, int r) const {
        assert(0 <= l && l <= r && r <= n);
        return this->root(l,r);
    }
};

template<class T>
wavelet_matrix(const vector<T>&) -> wavelet_matrix<numeric_limits<T>::digits>;

template<int B>
class offline_wavelet_matrix : private wavelet_detail::wavelet_base<B,true>{
    using U = typename wavelet_detail::wavelet_base<B,true>::U;
    int n;
    vector<int> start, cur;
    vector<U> values;

public:
    using view = typename wavelet_detail::wavelet_base<B,true>::view;
    // updates は (位置, 変更先) の候補。順序は自由、重複可。
    template<class T>
    offline_wavelet_matrix(const vector<T>& a, const vector<pair<int,T>>& updates)
        : n(a.size()), start(n+1), cur(n){
        vector<vector<U>> xs(n);
        for(int i=0; i<n; ++i) xs[i].push_back(this->key(T(a[i])));
        for(auto [p,x] : updates){
            assert(0 <= p && p < n);
            xs[p].push_back(this->key(x));
        }
        vector<char> on;
        for(int i=0; i<n; ++i){
            auto& v = xs[i];
            sort(v.begin(), v.end());
            v.erase(unique(v.begin(), v.end()), v.end());
            for(U x : v){
                if(x == U(a[i])) cur[i] = values.size();
                values.push_back(x);
                on.push_back(x == U(a[i]));
            }
            start[i+1] = values.size();
        }
        this->build(values, move(on));
    }
    view range(int l, int r) const {
        assert(0 <= l && l <= r && r <= n);
        return this->root(start[l],start[r]);
    }
    U get(int p) const {
        assert(0 <= p && p < n);
        return values[cur[p]];
    }
    // 無効な候補の添字は -1。追加データには単位元を置く。
    template<class F>
    void for_each_layer(F f) const {
        vector<int> order(values.size(), -1);
        for(int i=0; i<n; ++i) order[cur[i]] = i;
        this->layers(move(order), f);
    }
    template<class F>
    void for_each_point(int p, F f) const {
        assert(0 <= p && p < n);
        this->path(cur[p], f);
    }
    void set(int p, U x){ set(p,x,[](int,int,bool){}); }
    // f(段, 位置, 更新後に有効か) で追加データも更新できる。
    template<class F>
    void set(int p, U x, F f){
        assert(0 <= p && p < n);
        int q = lower_bound(values.begin()+start[p], values.begin()+start[p+1], x) - values.begin();
        assert(q < start[p+1] && values[q] == x);
        if(q == cur[p]) return;
        for(int j : {cur[p], q}){
            this->path(j, [&](int d, int k){
                this->active[d].flip(k);
                f(d,k,j == q);
            });
        }
        cur[p] = q;
    }
};

template<class T>
offline_wavelet_matrix(const vector<T>&, const vector<pair<int,T>>&)
    -> offline_wavelet_matrix<numeric_limits<T>::digits>;
