# 最大流

[一覧](../library/README.md) · [実装](../library/graph/max_flow.cpp) · [テスト](../test/max_flow.cpp)

長い増加路でも再帰の深さに依存しない Dinic 法。辺の流量を追加順に取り出せる。

```cpp
max_flow<> g(3);
int id = g.add_edge(0, 1, 5'000'000'000LL);
g.add_edge(1, 2, 6'000'000'000LL);
auto f = g.flow(0, 2);
assert(f == 5'000'000'000LL && g.get_edge(id) == f);
assert(!g.min_cut(0)[1]);
```

## 構築と辺の追加

```cpp
template<class Cap = long long> struct max_flow;
explicit max_flow(int n);
int add_edge(int from, int to, Cap cap);
```

$n$ 頂点で初期化する。容量 `cap` の有向辺を追加して 0 始まりの辺番号を返す。多重辺、逆向きの辺、自己ループを許す。
`Cap` は `bool` 以外の整数型。$n \ge 0$ 、頂点番号は $[0,n)$ 、容量は非負。辺数 $m$ は $\lfloor \mathrm{INT\_MAX}/2\rfloor$ 以下。
構築は $O(n)$ 、辺追加は償却 $O(1)$ 時間。領域は $O(n+m)$ 。

## 最大流

```cpp
Cap flow(int s, int t, Cap limit = numeric_limits<Cap>::max());
```

異なる頂点 $s$ から $t$ に非負の `limit` を上限として流せるだけ流し、今回追加した流量を返す。残余グラフを保持し、同じ始点・終点で再開できる。最大流が型の上限を超える場合は 1 回では完了しない。
時間 $O(n^2(m+1))$ 。

## 流量とカット

```cpp
Cap get_edge(int i) const;
vector<Cap> edges() const;
vector<bool> min_cut(int s) const;
```

`get_edge` は辺 $0 \le i < m$ の現在の流量を $O(1)$ 時間で返す。`edges` は全辺の流量を追加順に $O(m)$ 時間で返す。
`min_cut` は残余グラフで $s$ から到達できる頂点を真とする配列を $O(n+m)$ 時間で返す。最大流を流し終えたとき、真の頂点集合が最小カットの始点側となる。
