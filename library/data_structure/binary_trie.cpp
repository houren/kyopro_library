#pragma once

struct binary_trie {
private:
    struct node {
        int child[2] = {};
        long long count = 0;
    };
    // 0 は空の子、1 は根。空の子の個数は常に 0。
    vector<node> nodes = vector<node>(2);
    int bits;

    void check(uint64_t x) const { assert(bits == 64 || (x >> bits) == 0); }

public:
    explicit binary_trie(int bits = 30) : bits(bits) {
        assert(1 <= bits && bits <= 64);
    }

    long long size() const { return nodes[1].count; }

    long long count(uint64_t x) const {
        check(x);
        int v = 1;
        for (int i = bits - 1; i >= 0 && v; --i) v = nodes[v].child[x >> i & 1];
        return nodes[v].count;
    }

    void add(uint64_t x, long long n = 1) {
        check(x);
        assert(-count(x) <= n && n <= LLONG_MAX - size());
        if (!n) return;
        int v = 1;
        nodes[v].count += n;
        for (int i = bits - 1; i >= 0; --i) {
            int b = x >> i & 1;
            if (!nodes[v].child[b]) {
                assert(nodes.size() < INT_MAX);
                nodes[v].child[b] = nodes.size();
                nodes.emplace_back();
            }
            v = nodes[v].child[b];
            nodes[v].count += n;
        }
    }

    long long erase(uint64_t x, long long n = 1) {
        assert(n >= 0);
        long long removed = min(count(x), n);
        add(x, -removed);
        return removed;
    }

    uint64_t kth(long long k, uint64_t mask = 0) const {
        check(mask);
        assert(0 <= k && k < size());
        uint64_t result = 0;
        int v = 1;
        for (int i = bits - 1; i >= 0; --i) {
            int b = mask >> i & 1;
            long long left = nodes[nodes[v].child[b]].count;
            if (k >= left) {
                k -= left;
                b ^= 1;
                result |= uint64_t(1) << i;
            }
            v = nodes[v].child[b];
        }
        return result;
    }

    uint64_t xor_min(uint64_t x) const { return kth(0, x); }
};
