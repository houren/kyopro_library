# 2 次元 Sparse Table

[一覧](../library/README.md) · [実装](../library/data_structure/sparse_table_2d.cpp) · [テスト](../test/sparse_table_2d.cpp)

更新のない格子で長方形の最小値などを求める。行ごとに 1 次元 Sparse Table を引く場合と違い、問い合わせ回数は長方形の高さに依存しない。

```cpp
int minimum(int a, int b) { return min(a, b); }
int infinity_value() { return INT_MAX; }

void example() {
    sparse_table_2d<int, minimum, infinity_value> st({{2, 5, 1}, {4, 3, 6}});
    assert(st.prod(0, 1, 2, 3) == 1);
    assert(st.prod(0, 1, 2, 2) == 3);
}
```

## 構築

```cpp
template<class S, auto op, auto e> struct sparse_table_2d;
sparse_table_2d();
explicit sparse_table_2d(const vector<vector<S>>& a);
void init(const vector<vector<S>>& a);
```

既定では空。`init` は表を作り直す。`op(S,S)` は結合的、可換かつ冪等で、`e()` は単位元を返す。各操作とコピーは定数時間とする。

全行の列数は等しく、高さ $h$ と幅 $w$ は非負の `int` 。行がなければ幅は 0。既定構築は $O(1)$ 。構築時間は $O(1+h+hw\log(h+1)\log(w+1))$ 。再構築では旧表の破棄も加わる。
高さ $2^i$ 、幅 $2^j$ ごとに有効な位置だけを行優先で保持する。要素数は各サイズの $(h-2^i+1)(w-2^j+1)$ の総和となるため、メモリ制限に注意する。

## 長方形の集約

```cpp
S prod(int top, int left, int bottom, int right) const;
```

行 $[top,bottom)$ 、列 $[left,right)$ の要素を集約する。空なら `e()` を返す。
$0 \le top \le bottom \le h$ 、 $0 \le left \le right \le w$ 。四隅の長方形を使い $O(1)$ 時間。
