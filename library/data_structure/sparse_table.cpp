#pragma once

template<class S, auto op, auto e>
struct sparse_table {
private:
    vector<vector<S>> table;

public:
    sparse_table() = default;
    explicit sparse_table(const vector<S>& a){ init(a); }

    void init(const vector<S>& a){
        assert(a.size() <= INT_MAX);
        int n = a.size();
        table.clear();
        table.reserve(bit_width(unsigned(n)));
        if(n == 0) return;
        table.push_back(a);
        for(int half = 1; half <= n / 2; half *= 2){
            int count = n - 2 * half + 1;
            const auto& prev = table.back();
            auto& row = table.emplace_back();
            row.reserve(count);
            for(int i = 0; i < count; ++i)
                row.push_back(op(prev[i], prev[i + half]));
        }
    }

    S prod(int l, int r) const {
        assert(0 <= l && l <= r && r <= (table.empty() ? 0 : int(table[0].size())));
        if(l == r) return e();
        int k = bit_width(unsigned(r - l)) - 1;
        return op(table[k][l], table[k][r - (1 << k)]);
    }
};
