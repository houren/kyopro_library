# Undoable Union-Find

[一覧](../library/README.md) · [実装](../library/data_structure/undoable_union_find.cpp) · [テスト](../test/undoable_union_find.cpp)

探索の分岐ごとに連結成分と集約値を元に戻す。ACL の DSU にない更新履歴を持つ。

```cpp
int zero() { return 0; }
using uf_type = undoable_union_find<int, plus<int>{}, zero>;

void example() {
    uf_type uf(vector<int>{1, 2, 4});
    uf.unite(0, 1);
    auto pos = uf.snapshot();
    uf.update(1, 5);
    uf.unite(1, 2);
    assert(uf.prod(2) == 12);
    uf.rollback(pos);
    assert(uf.prod(1) == 3 && uf.count() == 2);
}
```

## 構築

```cpp
template<class S, auto op, auto e> struct undoable_union_find;
explicit undoable_union_find(int n);
explicit undoable_union_find(vector<S> a);
```

各頂点が独立した状態から始める。初期値は `e()` または `a[i]` 。
`op(S,S)` は可換かつ結合的で、`e()` は単位元を返す。以降、値のコピーと演算は定数時間とする。
頂点数 $n$ は非負の `int` 、頂点番号 $x,y$ は $[0,n)$ 。構築は $O(n)$ 時間。最大履歴長を $q$ として領域は $O(n+q)$ 。

## 参照

```cpp
int count() const;
int root(int x) const;
int size(int x) const;
bool same(int x, int y) const;
S prod(int x) const;
```

順に成分数、代表元、成分の頂点数、同一成分か、成分の集約値を返す。`count` は $O(1)$ 、他は $O(\log(n+1))$ 時間。

## 更新

```cpp
bool unite(int x, int y);
void update(int x, const S& v);
```

`unite` は両成分を併合し、併合できたときだけ真を返す。既に同じ成分でも履歴を 1 件追加する。
`update` は $x$ の成分の集約値を `op(prod(x), v)` に変える。各操作は償却 $O(\log(n+1))$ 時間。

## 巻き戻し

```cpp
size_t snapshot() const;
bool undo();
void rollback(size_t pos);
```

`snapshot` は現在の履歴長を返す。`undo` は直近の更新を一つ取り消し、履歴が空なら何もせず偽を返す。いずれも $O(1)$ 時間。
`rollback` は履歴長が `pos` になるまで取り消す。現在の履歴上の位置 $0 \le pos \le$ `snapshot()` を指定する。取り消し件数を $k$ として $O(1+k)$ 時間。
