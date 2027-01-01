# Cartesian Tree

[一覧](../library/README.md) · [実装](../library/tree/cartesian_tree.cpp) · [テスト](../test/cartesian_tree.cpp)

配列を区間の最小値で再帰的に左右へ分割した木を作る。単調列で区間ごとの線形探索を繰り返すと $O(n^2)$ かかる。右端の経路だけを更新すれば各頂点は高々一度しか経路から外れない。

```cpp
vector<int> a{3, 1, 1, 2};
cartesian_tree tree(a);
assert(tree.root == 1 && tree.l[1] == 0 && tree.r[1] == 2);
assert(tree.par[0] == 1);
```

## 構築

```cpp
template<class T, class Compare = less<>>
explicit cartesian_tree(const vector<T>& a, Compare comp = {});
```

頂点番号は配列の添字。各区間では比較順で先頭となる要素のうち最も左のものを根にする。最大値で分割するには `greater<>{}` を渡す。

- `int root` は根。空配列では -1。
- `vector<int> l, r, par` は各頂点の左の子、右の子、親。存在しない場合は -1。

長さは $0 \le n \le \mathrm{INT\_MAX}$ 。`comp` は狭義弱順序を定める。
比較を定数時間として構築は $O(n)$ 時間、出力以外の補助領域は $O(1)$ 。各参照は $O(1)$ 時間。
