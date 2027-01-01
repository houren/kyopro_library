# 下限制約付きフロー

[一覧](../library/README.md) · [実装](../library/graph/lower_bound_flow.cpp) · [テスト](../test/lower_bound_flow.cpp)

各辺に流す量の下限と上限を指定する。例えば二部マッチングで必ず使いたい左頂点には、始点からその頂点への辺に下限 1、上限 1 を設定する。[ABC285 G](https://atcoder.jp/contests/abc285/tasks/abc285_g) のように特定のマスを必ず覆う問題で使える。

```cpp
lower_bound_flow<> g(3);
g.add_edge(0, 1, 2, 5);
g.add_edge(1, 2, 1, 4);
g.add_edge(0, 2, 0, 3);
auto ans = g.flow(0, 2);
assert(ans && ans->first == 7 && ans->second == vector<long long>({4, 4, 3}));
assert(!g.solve());  // 始点・終点なしでは頂点 0 からの必須流量を戻せない
g.add_supply(0, 2);
g.add_demand(2, 2);
assert(g.solve() && g.flow(0, 2)->first == 5);
```

## 構築

```cpp
template<class Cap = long long, class T = __int128> struct lower_bound_flow;
explicit lower_bound_flow(int n);
int add_edge(int u, int v, Cap lo, Cap hi);
void add_supply(int v, Cap b);
void add_demand(int v, Cap b);
```

$n$ 頂点を作る。辺 $u\to v$ の流量を閉区間 $[lo,hi]$ に制限し、0 始まりの追加番号を返す。負の流量は逆向きに流すことを表す。自己ループと多重辺を許す。
各頂点で「流出量 − 流入量 ＝ 供給量 − 需要量」を満たす。供給・需要は初期値 0、指定ごとに加算する。負の供給は需要と等価。

`Cap` は 64 ビット以下の符号付き整数型。頂点番号は $[0,n)$ 、$lo\le hi$ 。$0\le n\le\mathrm{INT\_MAX}-2$ で、辺数を $m$ とすると補助グラフの辺数 $m+n+1$ と $2m$ がともに $\lfloor\mathrm{INT\_MAX}/2\rfloor$ 以下であればよい。計算型 `T` は `__int128`（既定）か `long long` を選べる。各辺の上限と下限の差、収支の累積、下限処理後の供給総量と需要総量は `T` に収める。範囲を超えた場合は `overflow_error` を送出する。
構築は $O(n)$ 、辺追加は償却 $O(1)$ 、供給・需要の追加は $O(1)$ 。

## 求解

```cpp
optional<vector<Cap>> solve() const;
optional<pair<T, vector<Cap>>> flow(
    int s, int t, T limit = numeric_limits<T>::max()) const;
```

- `solve()` は指定した収支を満たす各辺の流量を追加順で返す。供給・需要が全て 0 なら循環流を求める。ちょうど $F$ 流したいときは `add_supply(s, F)` と `add_demand(t, F)` を指定して呼ぶ。
- `flow(s, t, limit)` は異なる $s,t$ について、指定済みの収支に加えて $s$ から $t$ に送れる $[0,\mathrm{limit}]$ 内の最大流量と、そのときの各辺の流量を返す。`limit` は非負で、省略時は `T` の最大値。供給・需要が未指定なら通常の下限制約付き最大流となる。下限のため最低 2 流す必要がある場合、上限 1 なら `nullopt` となる。

どちらも実行不能なら `nullopt` 。流量 0 の解とは区別する。再呼び出し時は初めから解き直す。$n=0$ での `solve()` は空配列を返す。

各辺にまず下限だけ流し、収支のずれを補助始点・終点間の最大流で解消する。`flow` では $t\to s$ に戻り辺を加えて同じ処理を行い、補助辺を除いた残余グラフで追加の最大流を求める。[Dinic 法](max_flow.md) を高々 2 回使い、時間 $O((n+2)^2(m+n+1))$ 、領域 $O(n+m)$ 。
