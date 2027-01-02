#pragma once
#include "number_theoretic_transform.cpp"

struct formal_power_series : vector<number_theoretic_transform::mint> {
    using mint = number_theoretic_transform::mint;
    using vector<mint>::vector;
    formal_power_series(vector<mint> a) : vector<mint>(move(a)){}

private:
    using ntt = number_theoretic_transform;

    static void multiply_transformed(formal_power_series& a, const formal_power_series& b){
        ntt::forward(a);
        for(size_t i = 0; i < a.size(); ++i) a[i] *= b[i];
        ntt::inverse(a);
    }

    void extend_inverse(formal_power_series& g, int n) const {
        int k = g.size();
        auto h = g.pre(2*k);
        ntt::forward(h);
        // 長さ 2k の巡回積で折り返すのは、捨てる下位 k 項だけ。
        auto error = pre(2*k);
        multiply_transformed(error, h);
        fill_n(error.begin(), k, mint(0));
        multiply_transformed(error, h);
        for(int i = k; i < n; ++i) g.push_back(-error[i]);
    }
    int precision(int n) const {
        assert(n >= -1 && size() <= (1 << 22));
        if(n == -1) n = size();
        assert(n <= (1 << 22));
        return n;
    }

    void trim(){
        while(!empty() && back() == 0) pop_back();
    }

public:
    formal_power_series pre(int n) const {
        assert(n >= 0);
        formal_power_series result(begin(), begin() + min(n, int(size())));
        result.resize(n);
        return result;
    }

    formal_power_series& operator+=(const formal_power_series& rhs){
        if(size() < rhs.size()) resize(rhs.size());
        for(size_t i = 0; i < rhs.size(); ++i) (*this)[i] += rhs[i];
        return *this;
    }

    formal_power_series& operator-=(const formal_power_series& rhs){
        if(size() < rhs.size()) resize(rhs.size());
        for(size_t i = 0; i < rhs.size(); ++i) (*this)[i] -= rhs[i];
        return *this;
    }

    friend formal_power_series operator+(formal_power_series lhs, const formal_power_series& rhs){
        lhs += rhs;
        return lhs;
    }

    friend formal_power_series operator-(formal_power_series lhs, const formal_power_series& rhs){
        lhs -= rhs;
        return lhs;
    }

    friend formal_power_series operator*(formal_power_series lhs, formal_power_series rhs){
        return ntt::convolution(move(lhs), move(rhs));
    }

    formal_power_series& operator*=(mint c){
        for(auto& x : *this) x *= c;
        return *this;
    }
    formal_power_series& operator/=(mint c){ return *this *= c.inv(); }
    friend formal_power_series operator*(formal_power_series a, mint c){
        a *= c;
        return a;
    }
    friend formal_power_series operator*(mint c, formal_power_series a){ return move(a) * c; }
    friend formal_power_series operator/(formal_power_series a, mint c){ return move(a) * c.inv(); }

    formal_power_series taylor_shift(mint c) const {
        assert(size() <= (1 << 22));
        if(size() <= 1 || c == 0) return *this;
        int n = size();
        formal_power_series a(n), b(n);
        mint fact = 1;
        // i! f[i] を反転し、c^j / j! との畳み込みで二項係数の和を得る。
        for(int i = 0; i < n; ++i){
            a[n-1-i] = (*this)[i] * fact;
            if(i + 1 < n) fact *= i + 1;
        }
        vector<mint> inv_fact(n);
        inv_fact[n-1] = fact.inv();
        for(int i = n-1; i > 0; --i) inv_fact[i-1] = inv_fact[i] * i;
        mint power = 1;
        for(int i = 0; i < n; ++i){
            b[i] = power * inv_fact[i];
            power *= c;
        }
        auto product = move(a) * move(b);
        for(int i = 0; i < n; ++i) inv_fact[i] *= product[n-1-i];
        return inv_fact;
    }

    formal_power_series diff() const {
        if(empty()) return {};
        formal_power_series result(size() - 1);
        for(size_t i = 1; i < size(); ++i) result[i - 1] = (*this)[i] * i;
        return result;
    }

    formal_power_series integral() const {
        assert(size() < size_t(mint::mod()));
        formal_power_series result(size() + 1);
        if(empty()) return result;
        // 逆数を先に格納し、すべて求めてから係数を掛ける。
        result[1] = 1;
        for(int i = 2; i <= int(size()); ++i)
            result[i] = -result[mint::mod() % i] * (mint::mod() / i);
        for(size_t i = 0; i < size(); ++i) result[i + 1] *= (*this)[i];
        return result;
    }

    formal_power_series inv(int n = -1) const {
        n = precision(n);
        if(!n) return {};
        assert(!empty() && front() != 0);
        formal_power_series g{front().inv()};
        g.reserve(n);
        for(int k = 1; k < n; k *= 2) extend_inverse(g, min(2*k, n));
        return g;
    }

    formal_power_series log(int n = -1) const {
        n = precision(n);
        if(!n) return {};
        assert(!empty() && front() == 1);
        auto derivative = pre(n).diff() * inv(n - 1);
        derivative.resize(n - 1);
        return derivative.integral();
    }

    formal_power_series exp(int n = -1) const {
        n = precision(n);
        if(!n) return {};
        assert(empty() || front() == 0);
        formal_power_series g{1}, h{1};
        g.reserve(n);
        h.reserve(bit_floor(unsigned(n)));
        vector<mint> reciprocal(n);
        if(n > 1) reciprocal[1] = 1;
        for(int i = 2; i < n; ++i)
            reciprocal[i] = -reciprocal[mint::mod() % i] * (mint::mod() / i);
        for(int k = 1; k < n; k *= 2){
            int m = min(2 * k, n);
            if(k > 1) g.extend_inverse(h, k);
            auto transformed = g.pre(2*k);
            ntt::forward(transformed);
            // x(g*f' - g') は k 次未満が 0。上位では g' も消える。
            auto error = pre(2*k);
            for(int i = 0; i < 2*k; ++i) error[i] *= i;
            multiply_transformed(error, transformed);
            fill_n(error.begin(), k, mint(0));
            auto inverse_g = h.pre(2*k);
            ntt::forward(inverse_g);
            multiply_transformed(error, inverse_g);
            // 積分で f - log(g) を得て、g に掛けて上位を補う。
            fill_n(error.begin(), k, mint(0));
            for(int i = k; i < m; ++i) error[i] *= reciprocal[i];
            multiply_transformed(error, transformed);
            g.insert(g.end(), error.begin() + k, error.begin() + m);
        }
        return g;
    }

    formal_power_series pow(long long k, int n = -1) const {
        n = precision(n);
        if(!n) return {};
        assert(k >= 0);
        formal_power_series result(n);
        if(k == 0){
            result[0] = 1;
            return result;
        }
        int first = 0;
        while(first < min(n, int(size())) && (*this)[first] == 0) ++first;
        if(first == int(size()) || first > (n - 1) / k) return result;
        int shift = first * k;
        mint lead = (*this)[first];
        formal_power_series unit(begin() + first, begin() + min(int(size()), first + n - shift));
        unit /= lead;
        auto exponent = unit.log(n - shift);
        exponent *= k;
        auto power = exponent.exp();
        mint factor = lead.pow(k);
        for(int i = shift; i < n; ++i) result[i] = power[i - shift] * factor;
        return result;
    }

    pair<formal_power_series, formal_power_series> divmod(formal_power_series divisor) const {
        assert(size() <= (1 << 22) && divisor.size() <= (1 << 22));
        formal_power_series remainder = *this;
        remainder.trim();
        divisor.trim();
        assert(!divisor.empty());
        if(remainder.size() < divisor.size()) return {{}, move(remainder)};
        int k = remainder.size() - divisor.size() + 1;
        formal_power_series high(remainder.rbegin(), remainder.rbegin() + k);
        formal_power_series reversed(divisor.rbegin(), divisor.rend());
        auto quotient = move(high) * reversed.inv(k);
        quotient.resize(k);
        reverse(quotient.begin(), quotient.end());
        remainder -= divisor * quotient;
        remainder.trim();
        return {move(quotient), move(remainder)};
    }

private:
    static vector<formal_power_series> product_tree(const vector<mint>& points){
        int n = points.size();
        vector<formal_power_series> tree(2 * n);
        for(int i = 0; i < n; ++i) tree[n + i] = {-points[i], 1};
        for(int i = n - 1; i > 0; --i) tree[i] = tree[2 * i] * tree[2 * i + 1];
        return tree;
    }

    vector<mint> eval_tree(const vector<formal_power_series>& tree) const {
        int n = tree.size() / 2;
        // 各節点で f(X)/P(X) の X^-1 から X^-deg(P) までを保持する。
        auto h = size() > size_t(n) ? divmod(tree[1]).second : *this;
        h.resize(n);
        reverse(h.begin(), h.end());
        formal_power_series denominator(tree[1].rbegin(), tree[1].rend());
        h = move(h) * denominator.inv(n);
        h.resize(n);
        vector<mint> result(n);
        auto descend = [&](auto&& self, int i, formal_power_series v) -> void {
            if(i >= n){
                result[i-n] = v[0];
                return;
            }
            int m = v.size();
            bool transform = m > 48;
            if(transform){
                v.resize(bit_ceil(unsigned(m)));
                ntt::forward(v);
            }
            for(int j : {2*i, 2*i+1}){
                const auto& sibling = tree[j^1];
                int d = sibling.size() - 1;
                formal_power_series w(sibling.rbegin(), sibling.rend());
                // 兄弟の積を掛けて分母を子の積にする。巡回積の折り返しは d 次未満。
                if(transform){
                    w.resize(v.size());
                    multiply_transformed(w, v);
                }else{
                    w = move(w) * v;
                }
                copy(w.begin()+d, w.begin()+m, w.begin());
                w.resize(m-d);
                self(self, j, move(w));
            }
        };
        descend(descend, 1, move(h));
        return result;
    }

    friend formal_power_series interpolate(const vector<mint>& x, const vector<mint>& y);

public:
    vector<mint> eval(const vector<mint>& points) const {
        assert(size() <= (1 << 22) && points.size() < (1 << 22));
        if(points.empty()) return {};
        return eval_tree(product_tree(points));
    }
};

using fps = formal_power_series;

fps interpolate(const vector<fps::mint>& x, const vector<fps::mint>& y){
    assert(x.size() == y.size() && x.size() < (1 << 22));
    if(x.empty()) return {};
    int n = x.size();
    auto tree = fps::product_tree(x);
    // P = ∏(X-x[i])。各葉の重み y[i]/P'(x[i]) に兄弟側の積を掛けて併合する。
    auto derivative = tree[1].diff().eval_tree(tree);
    auto build = [&](auto&& self, int i) -> fps {
        if(i >= n){
            assert(derivative[i-n] != 0);
            return {y[i-n] / derivative[i-n]};
        }
        auto left = self(self, 2*i);
        auto right = self(self, 2*i+1);
        return move(left) * move(tree[2*i+1]) + move(right) * move(tree[2*i]);
    };
    return build(build, 1);
}
