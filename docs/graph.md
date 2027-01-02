# 隣接リスト

[一覧](../library/README.md) · [実装](../library/graph/graph.cpp) · [テスト](../test/graph.cpp)

無向辺の両方向に同じ辺番号を付ける。入力順の配列を辺番号で参照できる。重みの型は既定で `long long` で、`graph<int>` なども使える。

```cpp
graph<> g(3);
int a = g.add_edge(0, 1, 7);
int b = g.add_edge(1, 2);
long long sum = 0;
for (auto [to, cost, id] : g[1]) sum += cost;  // 7 + 1
centroid_decomposition cd(g);  // tree/centroid_decomposition.cpp も include
```

## 構築

```cpp
template<class T = long long> class graph;
explicit graph(int n);
int size() const;
int edge_count() const;
```

頂点番号が $[0,n)$ の辺のないグラフを作る。 $0 \le n \le \mathrm{INT\_MAX}$ 。空グラフも作れる。`size()` は頂点数、`edge_count()` は無向辺を 1 本と数えた辺数 $m$ を返す。構築は $O(n)$ 時間、各取得は $O(1)$ 時間。全体の空間は $O(n+m)$ 。

## 辺の追加

```cpp
int add_edge(int u, int v, T cost = T(1));
int add_directed_edge(int u, int v, T cost = T(1));
```

`add_edge` は無向辺、`add_directed_edge` は $u$ から $v$ への有向辺を追加し、追加前の $m$ を辺番号として返す。両操作で通し番号を使う。多重辺と自己ループを許す。無向の自己ループは同じ隣接リストに 2 回入る。

$0 \le u,v < n$ 、追加前に $m < \mathrm{INT\_MAX}$ 。重みはコピー可能な `T` で表せる値。コピーが定数時間なら償却 $O(1)$ 時間。

## 隣接辺の取得

```cpp
template<class T = long long> struct edge { int to; T cost; int id; operator int() const; };
const vector<edge<T>>& operator[](int v) const;
```

$0 \le v < n$ で、頂点 $v$ から出る辺の列を追加順に返す。各辺は行き先、重み、辺番号を持つ。`int` への変換は行き先を返すので、`for (int u : g[v])` と書ける。辺を追加すると要素への参照やイテレータが無効になることがある。取得と変換は $O(1)$ 時間。
