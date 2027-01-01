# Dijkstra 法

[一覧](../library/README.md) · [実装](../library/graph/dijkstra.cpp) · [テスト](../test/dijkstra.cpp) · [Shortest Path](../verify/yosupo/shortest_path.cpp)

非負重みの有向グラフで単一始点最短路を求める。多重辺のうちどの辺を使ったかも復元できる。

```cpp
dijkstra<> g(4);
g.add_edge(0, 1, 9);
g.add_edge(0, 1, 2);
g.add_edge(1, 2, 3);
auto ans = g.solve(0);
assert(ans.dist[2] == 5 && ans.path(2) == vector<int>({0, 1, 2}));
assert(ans.edge_id[1] == 1 && !ans.reachable(3) && ans.path(3).empty());
```

```cpp
template<class T = long long> struct dijkstra;
explicit dijkstra(int n);
int add_edge(int u, int v, T cost);
result solve(int s) const;

struct result {
    vector<T> dist;
    vector<int> parent, edge_id;
    bool reachable(int v) const;
    vector<int> path(int v) const;
};
```

$n$ 頂点を用意し、`add_edge` で $u\to v$ を追加する。辺番号は追加順で 0 始まり。無向辺は両方向に追加する。自己ループと多重辺を許す。

`solve` は始点 $s$ からの距離、直前の頂点、最後に通る辺の番号を返す。始点自身の親は $s$ 、始点の辺番号は -1。到達不能な頂点の距離は型の最大値、親と辺番号は -1。最短距離がちょうど型の最大値でも `reachable` で区別できる。`path` は両端を含む頂点列を始点から順に返す。到達不能なら空配列。

頂点番号は $[0,n)$ 。頂点数と辺数 $m$ は非負で `int` に収まること。`T` は `bool` 以外の整数型。重みは非負で、必要な最短距離は `T` に収める。型の最大値を超える経路は探索から除く。

構築は $O(n)$ 、辺追加は償却 $O(1)$ 、最短路計算は $O(n+m\log(m+2))$ 時間、領域 $O(n+m)$ 。到達判定は $O(1)$ 、経路復元は出力頂点数を $k$ として $O(k+1)$ 時間。
