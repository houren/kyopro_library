#pragma once

struct stern_brocot_tree {
    using fraction = pair<long long, long long>;
    using path = vector<long long>;

    static path encode(long long a, long long b) {
        assert(a > 0 && b > 0);
        path result;
        // 等しくなったところが現在の根。余りを 0 にする最後の一歩は進まない。
        while (a != b) {
            long long steps = (a - 1) / b;
            result.push_back(steps);
            a -= b * steps;
            swap(a, b);
        }
        return result;
    }

    static fraction decode(const path& p) {
        long long a = 1, b = 1;
        for (size_t i = p.size(); i > 0; --i) {
            long long steps = p[i - 1];
            assert(steps >= 0 && steps <= (LLONG_MAX - b) / a);
            b += steps * a;
            swap(a, b);
        }
        return {a, b};
    }

    static fraction lca(long long a, long long b, long long c, long long d) {
        auto p = encode(a, b), q = encode(c, d);
        p.resize(min(p.size(), q.size()));
        for (size_t i = 0; i < p.size(); ++i) {
            if (p[i] != q[i]) {
                p[i] = min(p[i], q[i]);
                p.resize(i + 1);
                break;
            }
        }
        return decode(p);
    }

    static optional<fraction> ancestor(long long k, long long a, long long b) {
        assert(k >= 0);
        auto p = encode(a, b);
        for (auto& steps : p) {
            steps = min(k, steps);
            k -= steps;
        }
        if (k) return nullopt;
        return decode(p);
    }
};
