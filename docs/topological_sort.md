# トポロジカルソート

[一覧](../library/README.md) · [実装](../library/graph/topological_sort.cpp) · [テスト](../test/topological_sort.cpp)

依存関係を満たす処理順を求める。長い一本道でも再帰を使わずに処理できる。

```cpp
vector<vector<int>> g{{2}, {2}, {}};
auto order = topological_sort(g);
assert(order && order->back() == 2);
```

## 順序の取得

```cpp
optional<vector<int>> topological_sort(const vector<vector<int>>& g);
```

`g[u]` は頂点 $u$ から出る辺の行き先の列。全ての辺で始点が終点より前になる頂点の順列を一つ返す。閉路があれば `nullopt` 、頂点数が 0 なら空の順列を返す。多重辺を許し、自己ループは閉路とする。辞書順最小は保証しない。

頂点数を $n$ 、辺数を $m$ とする。頂点番号は $[0,n)$ で、頂点数と各入次数は `int` に収まること。
時間 $O(n+m)$ 、追加領域 $O(n)$ 。
