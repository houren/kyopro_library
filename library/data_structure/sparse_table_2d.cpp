#pragma once

template<class S, auto op, auto e>
struct sparse_table_2d {
private:
    int h = 0, w = 0;
    vector<vector<vector<S>>> table;

public:
    sparse_table_2d() = default;
    explicit sparse_table_2d(const vector<vector<S>>& a) { init(a); }

    void init(const vector<vector<S>>& a) {
        assert(a.size() <= INT_MAX && (a.empty() || a[0].size() <= INT_MAX));
        h = a.size();
        w = h ? a[0].size() : 0;
        table.clear();
        for (int i = 0; i < h; ++i) assert(a[i].size() == (size_t)w);
        if (!w) return;
        table.resize(bit_width(unsigned(h)));
        for (int k = 0; k < (int)table.size(); ++k) {
            int rows = h - (1 << k) + 1;
            table[k].resize(bit_width(unsigned(w)));
            for (int b = 0; b < (int)table[k].size(); ++b) {
                int cols = w - (1 << b) + 1;
                auto& dst = table[k][b];
                dst.reserve(size_t(rows) * cols);
                if (!k && !b) {
                    for (const auto& row : a) dst.insert(dst.end(), row.begin(), row.end());
                    continue;
                }
                // 横に連結するときだけ、入力と出力で行の幅が異なる。
                const auto& src = b ? table[k][b - 1] : table[k - 1][0];
                int stride = b ? w - (1 << (b - 1)) + 1 : w;
                size_t delta = b ? 1 << (b - 1) : size_t(w) << (k - 1);
                for (int i = 0; i < rows; ++i) {
                    size_t p = size_t(i) * stride;
                    for (int j = 0; j < cols; ++j, ++p)
                        dst.push_back(op(src[p], src[p + delta]));
                }
            }
        }
    }

    S prod(int top, int left, int bottom, int right) const {
        assert(0 <= top && top <= bottom && bottom <= h);
        assert(0 <= left && left <= right && right <= w);
        if (top == bottom || left == right) return e();
        int k = bit_width(unsigned(bottom - top)) - 1;
        int b = bit_width(unsigned(right - left)) - 1;
        const auto& a = table[k][b];
        size_t stride = w - (1 << b) + 1;
        size_t x = top * stride, y = (bottom - (1 << k)) * stride;
        int r = right - (1 << b);
        return op(op(a[x + left], a[x + r]), op(a[y + left], a[y + r]));
    }
};
