# Lowest Common Ancestor

[一覧](../library/README.md) · [実装](../library/tree/lowest_common_ancestor.cpp) · [テスト](../test/lowest_common_ancestor.cpp)

## コンストラクタ / init

```cpp
lowest_common_ancestor tree(const vector<vector<int>>& g, int root = 0)
void tree.init(const vector<vector<int>>& g, int root = 0)
```

[Euler Tour](euler_tour.md) の初回訪問順で、根を除く各頂点の親の訪問番号を [Sparse Table](sparse_table.md) に載せる。訪問番号 $l < r$ の 2 頂点の LCA は、番号 $l+1$ から $r$ の頂点の親のうち最初に訪れた頂点である。`init` で木や根を変更できる。

**制約** 頂点番号が 0 始まりの無向木、または根から子へ辺を張った有向木。頂点数は $1 \le n \le 2^{30}-1$ 、根は $0 \le root < n$ 。

**計算量** 時間・空間ともに $O(n \log(n+1))$ 。

## lca / dist

```cpp
int tree.lca(int u, int v) const
int tree.dist(int u, int v) const
```

`lca` は最近共通祖先、`dist` は 2 頂点間の辺数を返す。

**制約** $0 \le u,v < n$ 。

**計算量** $O(1)$ 。

## prev

```cpp
int tree.prev(int u, int k) const
```

頂点 u から親を k 回たどった頂点を返す。0 回なら u、根を越える場合は -1 を返す。

**制約** $0 \le u < n$ 、 $0 \le k \le 2^{31}-1$ 。

**計算量** $O(\log(n+1))$ 。

## 使用例

```cpp
#include <bits/stdc++.h>
using namespace std;
#include "library/tree/lowest_common_ancestor.cpp"

int main(){
    vector<vector<int>> g = {{1, 2}, {0, 3}, {0}, {1}};
    lowest_common_ancestor tree(g);
    assert(tree.lca(3, 2) == 0);
    assert(tree.dist(3, 2) == 3);
    assert(tree.prev(3, 1) == 1);
}
```
