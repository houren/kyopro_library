# 二部グラフの最小頂点被覆

[一覧](../library/README.md) · [実装](../library/graph/bipartite_min_cover.cpp) · [テスト](../test/bipartite_min_cover.cpp)

全辺の少なくとも一端を選び、選んだ頂点の重みの合計を最小化する。二部の色分けと最小カットからの復元をまとめて行う。

```cpp
bipartite_min_cover<> g(vector<long long>{2, 5, 1});
g.add_edge(0, 1);
g.add_edge(1, 2);
auto [cost, chosen] = g.solve();
assert(cost == 3 && chosen[0] && chosen[2]);
```

## 構築と辺の追加

```cpp
template<class T = long long> struct bipartite_min_cover;
explicit bipartite_min_cover(int n = 0);
explicit bipartite_min_cover(vector<T> w);
void add_edge(int u, int v);
```

重みが全て 1 の $n$ 頂点、または重み列 `w` で初期化し、無向辺を追加する。
$n \ge 0$ 、頂点番号は $[0,n)$ 。非連結と多重辺を許す。重みは非負整数で、総和に 1 を足した値が `T` に収まること。構築は $O(n)$ 、追加は償却 $O(1)$ 時間。

## 最適化

```cpp
pair<T, vector<bool>> solve() const;
```

最小重みと、選んだ頂点を真とする長さ $n$ の配列を返す。空なら重みは 0。
入力は二部グラフとし、辺数を $m$ として $n+2$ 頂点 $n+m$ 辺が [最大流](max_flow.md) の制約を満たすこと。
時間 $O((n+2)^2(n+m+1))$ 、領域 $O(n+m+1)$ 。
