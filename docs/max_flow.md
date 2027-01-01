# 最大流

[一覧](../library/README.md) · [実装](../library/graph/max_flow.cpp) · [テスト](../test/max_flow.cpp)

反復版 Dinic 法と FIFO 順の Push–Relabel 法を同じ残余グラフで使える。途中で方式を切り替える `hybrid_flow` も含め、再帰を使わず、辺の流量を追加順に取り出せる。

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
Cap hybrid_flow(int s, int t, Cap limit = numeric_limits<Cap>::max());
Cap push_relabel(int s, int t, Cap limit = numeric_limits<Cap>::max());
```

異なる頂点 $s$ から $t$ に非負の `limit` を上限として流せるだけ流し、今回追加した流量を返す。残余グラフを保持し、同じ始点・終点で再開できる。最大流が型の上限を超える場合は 1 回では完了しない。
いずれも時間の上界は $O(n^2(m+1))$ 、作業領域は $O(n)$ 。

- `flow` は Dinic 法。最短路の層を作り、共通経路の流量をまとめて更新する。通常は終点から逆向きに探索し、始点の隣接辺数が終点の半分未満なら順方向に探索する。二部マッチングなどで使いやすい。
- `push_relabel` は余剰を持つ頂点を FIFO 順に処理する。逆 BFS で高さを定期的に再計算し、終点に送れない余剰は始点に戻す。格子グラフの最小カットなどで試す価値がある。高さを `int` で管理するため $n < \lfloor \mathrm{INT\_MAX}/2 \rfloor$ が必要。
- `hybrid_flow` は Dinic 法で開始し、次の増加路があるときに限り、同じ残余グラフで FIFO Push–Relabel 法へ最大 1 回切り替える。頂点数の制約は `push_relabel` と同じ。再呼び出し時は再び Dinic 法から始める。

切り替えの目安には、直前のフェーズで流量を更新した辺の延べ回数 $u$ と、そのフェーズの最短路長 $d$ を使う。$u > m$ なら同じ辺を繰り返し更新している。これに加え、4 フェーズ目以降は $u > n/8 + 4d$ でも切り替える。長い経路が少数あるだけのときや、更新が少なくなった終盤は Dinic 法を続けやすい。これらは経験則で、速い方を選べる保証はない。[比較ツール](../tools/bench_flow.md)で入力ごとの差を確認できる。

### 流量を制限してから再開する例

```cpp
max_flow<> net(4);
net.add_edge(0, 1, 8);
net.add_edge(1, 3, 5);
net.add_edge(0, 2, 4);
net.add_edge(2, 3, 4);
auto first = net.hybrid_flow(0, 3, 6);
auto rest = net.flow(0, 3);
assert(first == 6 && rest == 3);
```

## 流量とカット

```cpp
Cap get_edge(int i) const;
vector<Cap> edges() const;
vector<bool> min_cut(int s) const;
```

`get_edge` は辺 $0 \le i < m$ の現在の流量を $O(1)$ 時間で返す。`edges` は全辺の流量を追加順に $O(m)$ 時間で返す。
`min_cut` は残余グラフで $s$ から到達できる頂点を真とする配列を $O(n+m)$ 時間で返す。最大流を流し終えたとき、真の頂点集合が最小カットの始点側となる。
同じ始点と終点について、最小カットの一意性や全解に共通する条件を調べるには [min_cut_structure](min_cut_structure.md) を使う。
