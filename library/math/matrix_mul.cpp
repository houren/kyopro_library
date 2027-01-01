#pragma once

template<class T>
vector<vector<T>> matrix_mul(const vector<vector<T>>& a, const vector<vector<T>>& b,
                             T zero = T{}) {
    size_t m = b.empty() ? 0 : b.front().size();
    for (size_t k = 0; k < b.size(); ++k) assert(b[k].size() == m);
    vector<vector<T>> c;
    c.reserve(a.size());
    for (const auto& row : a) {
        assert(row.size() == b.size());
        auto& dst = c.emplace_back(m, zero);
        for (size_t k = 0; k < b.size(); ++k)
            for (size_t j = 0; j < m; ++j)
                dst[j] += row[k] * b[k][j];
    }
    return c;
}
