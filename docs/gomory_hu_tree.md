# Gomory–Hu Tree

[一覧](../library/README.md) · [実装](../library/graph/gomory_hu_tree.cpp) · [テスト](../test/gomory_hu_tree.cpp)

無向グラフの任意の 2 頂点間の最小カット値を、木上のパスの最小辺重みとして表す。単位容量なら、2 頂点間に取れる辺素な経路の最大本数が分かる。

```cpp
gomory_hu_tree<> g(4);
g.add_edge(0, 1, 5);
g.add_edge(1, 2, 3);
g.add_edge(0, 2, 2);
g.add_edge(2, 3, 4);
g.build();
assert(g.min_cut(0, 1) == 7);
assert(g.min_cut(0, 3) == 4);
```

## 構築

```cpp
template<class Cap = long long> struct gomory_hu_tree;
explicit gomory_hu_tree(int n);
void add_edge(int u, int v, Cap cap);
void build();
```

$n \ge 0$ 頂点のグラフに無向辺を 1 本ずつ追加する。両方向に登録する必要はない。頂点番号は $[0,n)$ 。多重辺を許し、自己ループと容量 0 の辺は無視する。非連結でもよい。
`Cap` は `bool` 以外の 64 ビット以下の整数型。容量は非負で、各頂点対の最小カット値が `Cap` に収まること。各頂点の残余辺数は `int` に収まること。

初期化は $O(1)$ 、辺追加は償却 $O(1)$ 。辺の登録後に `build()` を 1 回呼ぶ。構築後の辺追加はできない。
Gusfield 法で縮約せずに [Pseudoflow](pseudoflow.md) を $\max(0,n-1)$ 回実行し、ダブリング表を作る。辺数を $m$ 、最小カット 1 回の時間を $F(n,m)$ とすると、構築時間は $O(n(F(n,m)+n+m))$ 、領域は $O(m+n\log(n+1))$ 。

## 問い合わせと木の取得

```cpp
Cap min_cut(int u, int v) const;
vector<tuple<int, int, Cap>> edges() const;
```

いずれも構築後に呼ぶ。

- `min_cut` は異なる 2 頂点の最小カット値を $O(\log n)$ 時間で返す。異なる連結成分間なら 0。
- `edges` は木の辺を `(子, 親, 重み)` の配列として $O(n)$ 時間で返す。頂点 0 を根とし、子の番号順に並ぶ。$n\le 1$ なら空配列。

分割そのものが必要なら、木上の $u,v$ 間のパスから最小重みの辺を 1 本取り除く。残った木の 2 成分が元のグラフでの最小カットを与える。
