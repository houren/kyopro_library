# Heavy-Light Decomposition

[一覧](../library/README.md) · [実装](../library/tree/heavy_light_decomposition.cpp) · [テスト](../test/heavy_light_decomposition.cpp) · [関数合成の例](../verify/yosupo/vertex_set_path_composite.cpp)

頂点番号で経路積と部分木積を扱う。各区間の正順・逆順の積を保持し、関数合成のような非可換演算も u から v の順に計算する。

## コンストラクタ

```cpp
heavy_light_decomposition tree(const vector<vector<int>>& g, int root = 0)
heavy_light_decomposition tree(const vector<vector<int>>& g, const vector<T>& a, int root = 0)
heavy_light_decomposition tree(const vector<vector<int>>& g, const vector<T>& a,
                               Op op, T unit, int root = 0)
```

頂点 v の値は `a[v]` 。省略時は全頂点が 0。値型 `T` は配列から推論し、既定は `long long` 。既定の演算は加算、単位元は `T{}` 。

**制約** [Euler Tour](euler_tour.md) と同じ木・根・初期値の条件を満たすこと。`op` は結合的で `unit` がその単位元。中間値も型の範囲に収める。以下では要素のコピーと演算を定数時間とする。

**計算量** 時間・空間ともに $O(n)$ 。

## Euler Tour と共通の操作

引数の範囲、辺の指定、戻り値は [Euler Tour](euler_tour.md) と共通。訪問順は部分木の大きい子を優先する。元の隣接リストは変更しない。

| 操作 | 動作 | 計算量 |
| --- | --- | --- |
| `T get(int v) const` | 頂点の値 | $O(1)$ |
| `void set(int v, T x)` | 頂点に代入 | $O(\log n)$ |
| `void add(int v, T x)` | 頂点に加算。型に加算が必要 | $O(\log n)$ |
| `T prod(int u, int v, bool edge = false) const` | u から v の経路順の積 | $O(\log^2 n)$ |
| `T subtree_prod(int v, bool edge = false) const` | 部分木の訪問順の積 | $O(\log n)$ |
| `int lca(int u, int v) const` / `int dist(int u, int v) const` | 最近共通祖先・距離 | $O(\log n)$ |
| `int prev(int v, int k) const` / `int jump(int u, int v, int k) const` | k 個上の祖先・経路上の移動 | $O(\log n)$ |
| `pair<int, int> subtree(int v, bool edge = false) const` | 部分木の半開区間 | $O(1)$ |
| `int enter(int v) const` / `int leave(int v) const` | 入退場時刻 | $O(1)$ |
| `vector<int> walk() const` | 往復列の生成 | $O(n)$ |

辺の値を子に持たせる場合は `edge = true` を指定する。空の積は `unit` 。

## path

```cpp
void tree.path(int u, int v, F&& f, bool edge = false) const
```

u から v の順に `order` 上の半開区間を列挙し、各区間について `f(l, r, reverse)` を呼ぶ。`reverse` が真なら r−1 から l へ進む。順序が不要なら `f(l, r)` も使える。空区間は渡さない。

**制約** $0 \le u,v < n$ 。

**計算量** コールバックを除いて $O(\log n)$ 。

## 使用例

```cpp
#include <bits/stdc++.h>
using namespace std;
#include "library/tree/heavy_light_decomposition.cpp"

int main(){
    vector<vector<int>> g = {{1, 2}, {0, 3}, {0}, {1}};
    vector<long long> a = {1, 2, 3, 4};
    heavy_light_decomposition tree(g, a);
    assert(tree.prod(3, 2) == 10);
    tree.add(1, 5);
    assert(tree.subtree_prod(1) == 11);

    auto minimum = [](long long x, long long y){ return min(x, y); };
    heavy_light_decomposition rmq(g, a, minimum, LLONG_MAX);
    assert(rmq.prod(3, 2, true) == 2);
}
```

## 経路上の辺への一括加算

旧 `hld::apply` のように経路上の辺をまとめて更新する場合は、`path` と [区間加算 BIT](range_add_binary_indexed_tree.md) を組み合わせる。辺の値は外部の BIT だけに保持し、取得時も同じ BIT を参照する。経路の更新・取得は各 $O(\log^2 n)$ 時間。

```cpp
#include "library/tree/heavy_light_decomposition.cpp"
#include "library/data_structure/range_add_binary_indexed_tree.cpp"

void example(){
    vector<vector<int>> g = {{1, 2}, {0, 3}, {0}, {1}};
    heavy_light_decomposition tree(g);
    range_add_binary_indexed_tree<> fw(g.size());
    tree.path(3, 2, [&](int l, int r){ fw.add(l, r, 5); }, true);
    long long sum = 0;
    tree.path(1, 2, [&](int l, int r){ sum += fw.sum(l, r); }, true);
    assert(sum == 10);
}
```
