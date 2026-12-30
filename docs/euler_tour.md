# Euler Tour

[一覧](../library/README.md) · [実装](../library/tree/euler_tour.cpp) · [テスト](../test/euler_tour.cpp) · [部分木和の例](../verify/yosupo/vertex_add_subtree_sum.cpp)

頂点番号をそのまま渡して一点更新・経路和・部分木和を扱う。[Heavy-Light Decomposition](heavy_light_decomposition.md) と共通の呼び方で使える。辺の値は子の頂点に置く。

## コンストラクタ

```cpp
euler_tour tour(const vector<vector<int>>& g, int root = 0)
euler_tour tour(const vector<vector<int>>& g, const vector<T>& a, int root = 0)
```

頂点 v の初期値を `a[v]` とする。省略時は全頂点が 0。値型 `T` は配列から推論し、既定は `long long` 。差分や符号反転を含む中間値も型の範囲に収める。

隣接リストの順に再帰を使わず深さ優先探索する。以下の配列はすべて `vector<int>` で、構築後は読み取り専用として扱う。

| 配列 | 意味 |
| --- | --- |
| `order[i]` | 初めて訪れた順で 0 始まりの i 番目の頂点 |
| `in[v]` | `order` 上の頂点 v の位置 |
| `out[v]` | 部分木の最後の位置の次 |
| `parent[v]` | 親。根は -1 |
| `depth[v]` | 根からの辺数 |

**制約** 頂点番号が 0 始まりの無向木、または根から子へ辺を張った有向木。頂点数は $1 \le n \le 2^{30}-1$ 、根は $0 \le root < n$ 。初期値を渡す場合は `a.size() == g.size()` 。

**計算量** 時間・空間ともに $O(n)$ 。

## 一点更新と値の取得

```cpp
T tour.get(int v) const
void tour.set(int v, T x)
void tour.add(int v, T x)
```

頂点 v の値を取得、代入、加算する。

**制約** $0 \le v < n$ 。

**計算量** 各 $O(\log n)$ 。

## prod / subtree_prod

```cpp
T tour.prod(int u, int v, bool edge = false) const
T tour.subtree_prod(int v, bool edge = false) const
```

`prod` は両端を含む u から v への経路和、`subtree_prod` は v 自身を含む部分木和を返す。
`edge = true` ではそれぞれ LCA と部分木の根を除く。辺が 0 本なら 0 を返す。

**制約** $0 \le u,v < n$ 。

**計算量** 各 $O(\log n)$ 。頂点の値と部分木区間への加算の差分を 2 本の BIT で管理する。

## lca / dist / prev / jump

```cpp
int tour.lca(int u, int v) const
int tour.dist(int u, int v) const
int tour.prev(int v, int k) const
int tour.jump(int u, int v, int k) const
```

順に最近共通祖先、距離（辺数）、v から k 個上の祖先、u から v に向かって k 辺進んだ頂点を返す。移動先が存在しなければ -1。

**制約** $0 \le u,v < n$ 、 $0 \le k \le 2^{31}-1$ 。

**計算量** 各 $O(\log n)$ 。重い辺でつながる列を使って親方向に移動する。LCA と距離を定数時間で求める場合は [Lowest Common Ancestor](lowest_common_ancestor.md) を使う。

## subtree

```cpp
pair<int, int> tour.subtree(int v, bool edge = false) const
```

頂点 v 自身を含む部分木に対応する `order` の半開区間 `[in[v], out[v])` の両端を返す。`edge = true` では部分木内部の辺に対応する `[in[v] + 1, out[v])` を返す。

**制約** $0 \le v < n$ 。

**計算量** $O(1)$ 。

## enter / leave

```cpp
int tour.enter(int v) const
int tour.leave(int v) const
```

入場と退場を 1 回ずつ数えた長さ $2n$ の列での位置を返す。旧 `euler_tour_tree` の `in[v]` と `out[v]` に対応する。入場時に頂点の値を加え、退場時に引くと、入場時点までの累積和が根からその頂点までの経路和になる。

**制約** $0 \le v < n$ 。

**計算量** $O(1)$ 。

## walk

```cpp
vector<int> tour.walk() const
```

根から出発し、辺を 1 本移動するたびに到着した頂点を記録した長さ $2n-1$ の列を生成する。子から戻ると親が並ぶ。

**計算量** 時間・追加領域ともに $O(n)$ 。

## 使用例

```cpp
#include <bits/stdc++.h>
using namespace std;
#include "library/tree/euler_tour.cpp"

int main(){
    vector<vector<int>> g = {{1, 2}, {0, 3}, {0}, {1}};
    vector<long long> a = {1, 2, 3, 4};
    euler_tour tour(g, a);
    assert(tour.prod(3, 2) == 10);
    tour.add(1, 5);
    assert(tour.subtree_prod(1) == 11);
    assert((tour.order == vector<int>{0, 1, 3, 2}));
    auto [l, r] = tour.subtree(1);
    assert(l == 1 && r == 3);
    // 入退場列は 0, 1, 3, 3, 1, 2, 2, 0
    assert(tour.enter(1) == 1 && tour.leave(1) == 4);
    assert((tour.walk() == vector<int>{0, 1, 3, 1, 0, 2, 0}));
}
```
