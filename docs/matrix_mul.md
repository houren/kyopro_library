# 行列積

[一覧](../library/README.md) · [実装](../library/math/matrix_mul.cpp) · [テスト](../test/matrix_mul.cpp)

整数や modint の二次元配列をそのまま掛け合わせる。行列型への変換は不要。

```cpp
vector<vector<long long>> a{{1, 2, 3}, {4, 5, 6}}, b{{1}, {0}, {-1}};
auto c = matrix_mul(a, b);
assert(c == vector<vector<long long>>({{-2}, {-2}}));
```

## 積

```cpp
template<class T>
vector<vector<T>> matrix_mul(const vector<vector<T>>& a, const vector<vector<T>>& b,
                             T zero = T{});
```

$n \times k$ 行列 $A$ と $k \times m$ 行列 $B$ に対して $AB$ を返す。各行列は長方形とする。左の行列が 0 行なら空を返す。右の行列が 0 行なら $m=0$ と扱う。

`zero` は加法の単位元。`T` は `*` と `+=` を持ち、積と累積値が表現範囲に収まること。自動で型を広げない。
演算が定数時間なら時間 $O(1+n+k+nk+nm+nkm)$ 、出力領域 $O(1+n+nm)$ 。
