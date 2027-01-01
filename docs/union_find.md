# Union-Find

[一覧](../library/README.md) · [実装](../library/data_structure/union_find.cpp) · [テスト](../test/union_find.cpp)

連結成分の併合と同時に成分数を管理する。`unite` の戻り値をそのまま Kruskal 法の採用判定に使える。

```cpp
union_find uf(4);
bool merged = uf.unite(0, 1);
assert(merged && uf.count() == 3);
```

## 構築

```cpp
explicit union_find(int n);
```

非負の $n$ 頂点をそれぞれ独立な成分として作る。時間・領域は $O(n)$ 。

## 操作

```cpp
bool unite(int x, int y);
int root(int x);
bool same(int x, int y);
int size(int x);
int count() const;
```

`unite` は異なる成分を併合したときだけ真を返す。`root` は代表元、`same` は同じ成分かどうか、`size` は所属成分の頂点数、`count` は全成分数を返す。空なら成分数は 0。
頂点番号は $[0,n)$ 。`count` は $O(1)$ 、他はサイズによる併合と経路圧縮により償却 $O(\alpha(n))$ 時間。
