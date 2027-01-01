#pragma once

template<class S, auto op, auto e>
struct swag {
private:
    vector<S> front_prod, back_values;
    S back_prod = e();
    int left = 0;

public:
    int size() const { return int(front_prod.size() + back_values.size()); }
    bool empty() const { return !size(); }

    void clear() {
        front_prod.clear();
        back_values.clear();
        back_prod = e();
        left = 0;
    }

    void push(S value) {
        assert(size() < INT_MAX - left);
        back_prod = op(back_prod, value);
        back_values.push_back(move(value));
    }

    void pop() {
        assert(!empty());
        if (front_prod.empty()) {
            // 転送後は先頭を除くたびに次の接尾辞積が現れる。
            S acc = e();
            while (!back_values.empty()) {
                acc = op(back_values.back(), acc);
                front_prod.push_back(acc);
                back_values.pop_back();
            }
            back_prod = e();
        }
        front_prod.pop_back();
        ++left;
    }

    S prod() const {
        if (front_prod.empty()) return back_prod;
        return op(front_prod.back(), back_prod);
    }

    S prod(int l) {
        assert(left <= l && l <= left + size());
        while (left < l) pop();
        return prod();
    }
};
