# 全方位木 DP

[一覧](../library/README.md) · [実装](../library/tree/rerooting.cpp) · [テスト](../test/rerooting.cpp)

全頂点からの最遠距離などを、根を変えるたびに木を走査せずに求める。

```cpp
vector<vector<int>> g{{1}, {0, 2}, {1}};
auto height = rerooting(g, 0, [](int a, int b) { return max(a, b); },
                        [](int h, int, int) { return h + 1; });
assert(height == vector<int>({2, 1, 2}));
```

## 全頂点の集約

```cpp
template<class S, class Merge, class Lift>
vector<S> rerooting(const vector<vector<int>>& g, S id, Merge merge, Lift lift);
```

辺 $v \to u$ の寄与は、頂点 $v$ で $u$ 以外の隣接頂点から受けた寄与を隣接リスト順に `merge` した値 $s$ に対する `lift(s, v, u)` とする。
戻り値の第 $v$ 要素は全隣接頂点からの寄与を同じ順で集約した値。根自身への `lift` は行わない。隣接頂点がなければ `id` となる。

`g` は頂点番号 $[0,n)$ の無向木の隣接リストで、各辺を両向きに 1 回ずつ含む。頂点数は `int` に収まること。空なら空配列を返す。
`merge(S,S)` は結合的で `id` を両側単位元とする。可換性は不要。`lift(S,int,int)` は `S` を返す。

各演算とコピーを定数時間として時間・領域ともに $O(n)$ 。探索は再帰を使わない。

## 辺番号と頂点の処理を分ける場合

```cpp
template<class S, class Merge, class PutEdge, class PutVertex>
auto rerooting(const vector<vector<pair<int, int>>>& g, S id, Merge merge,
               PutEdge put_edge, PutVertex put_vertex);
```

[noya2 さんの記事](https://trap.jp/post/1702/) を参考に、辺の寄与の型 `S` と頂点での結果の型 `V` を分ける。4 引数版と同じ木の条件・隣接順・計算量で使える。根自身の処理も含めた `vector<V>` を返す。

`g[v]` の要素 `{u, i}` に対し、隣の頂点 $u$ で $v$ 以外から得た集約値を `x` とする。$v$ が受け取る寄与は `put_edge(put_vertex(x, u), i)` 。辺番号は **受け取る側の隣接リスト** から取る。無向辺の両向きで同じ番号を使ってもよい。最後に $v$ の全寄与の集約値に `put_vertex(集約値, v)` を適用する。葉では `put_vertex(id, v)` になる。

以下は向きによって距離の違う道で、各頂点からの最遠距離と出発点の組を返す例。

```cpp
vector<vector<pair<int, int>>> tree{{{1, 0}}, {{0, 1}, {2, 2}}, {{1, 3}}};
vector<int> weight{2, 3, 5, 7};
auto farthest = rerooting(tree, 0, [](int a, int b) { return max(a, b); },
    [&](pair<int, int> x, int i) { return x.first + weight[i]; },
    [](int d, int v) { return pair{d, v}; });
assert((farthest == vector<pair<int, int>>{{7, 0}, {5, 1}, {10, 2}}));
```
