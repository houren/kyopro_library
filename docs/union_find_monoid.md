# 成分集約付き Union-Find

[一覧](../library/README.md) · [実装](../library/data_structure/union_find_monoid.cpp) · [テスト](../test/union_find_monoid.cpp)

[Union-Find](union_find.md) の各成分に和や最小値などを持たせる。併合で代表元が変わっても値を引き継ぐ。

```cpp
int zero() { return 0; }
using groups_type = union_find_monoid<int, plus<int>{}, zero>;

void example() {
    groups_type uf(vector<int>{2, 3, 7});
    uf.unite(0, 1);
    uf.add(1, 5);
    assert(uf.val(0) == 10 && uf.count() == 2);
}
```

## 構築

```cpp
template<class S, auto op, auto e> struct union_find_monoid;
explicit union_find_monoid(int n);
explicit union_find_monoid(vector<S> a);
```

各頂点の値を `e()` または `a[i]` とし、独立した成分で初期化する。`op` は可換かつ結合的で、`e()` は単位元を返す。頂点数は非負の `int` 。演算とコピーを定数時間として、構築は時間・領域ともに $O(n)$ 。

## 操作

```cpp
bool unite(int x, int y);
int root(int x);
bool same(int x, int y);
int size(int x);
int count() const;
void add(int x, const S& v);
S val(int x);
```

`unite` は異なる成分を併合するときだけ集約値を合成して真を返す。`root` は代表元、`same` は同じ成分かどうか、`size` は所属成分の頂点数、`count` は全成分数を返す。
`add` は所属成分の集約値を `op(val(x), v)` に更新し、`val` はその集約値を返す。
頂点番号は $[0,n)$ 。`count` は $O(1)$ 、他は償却 $O(\alpha(n))$ 時間。
