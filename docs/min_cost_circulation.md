# 最小費用循環流

[一覧](../library/README.md) · [実装](../library/graph/min_cost_circulation.cpp) · [テスト](../test/min_cost_circulation.cpp) · [Library Checker](../verify/yosupo/min_cost_b_flow.cpp)

各辺の流量を下限・上限の範囲に収め、各頂点で指定した収支を満たしながら、流量と単位費用の積の総和を最小化する。供給・需要を指定しなければ全頂点で流入量と流出量が等しい循環流になる。負費用の閉路も利用できる。

## 使い方

閉路を 1 周すると費用が 3 減り、10 単位まで回せる。

```cpp
min_cost_circulation<> g(3);
g.add_edge(0, 1, 0, 10, -5);
g.add_edge(1, 2, 0, 10, 1);
g.add_edge(2, 0, 0, 10, 1);
auto a = g.solve();
assert(a && a->cost == -30 && a->flow == vector<long long>({10, 10, 10}));
```

通常の最小費用流で 0 から 2 へちょうど 5 流すには、0 に供給、2 に需要を指定する。下の例では中継経路に 3、直通経路に 2 流す。

```cpp
min_cost_circulation<> h(3);
h.add_supply(0, 5);
h.add_demand(2, 5);
h.add_edge(0, 1, 0, 5, 1);
h.add_edge(1, 2, 0, 3, 1);
assert(!h.solve());
h.add_edge(0, 2, 1, 5, 4);
auto b = h.solve();
assert(b && b->cost == 14 && b->flow == vector<long long>({3, 3, 2}));
```

### 上限付き最小費用最大流

上限まで流せるだけ流し、その流量を保ったまま費用を最小化する。単位費用 1 の辺を先に使い切り、残りを単位費用 4 の辺で送る例。

```cpp
min_cost_circulation<> paths(2);
paths.add_edge(0, 1, 5, 4);
paths.add_edge(0, 1, 3, 1);
auto limited = paths.flow(0, 1, 5);
assert(limited && limited->value == 5 && limited->cost == 11);
assert(limited->flow == vector<long long>({2, 3}));
auto full = paths.flow(0, 1);
assert(full && full->value == 8 && full->cost == 23);
```

### 応用例　最短距離の最大化

[ABC397 G](https://atcoder.jp/contests/abc397/tasks/abc397_g) の [費用流双対による解説](https://atcoder.jp/contests/abc397/editorial/12459) を使う。重み 0 の有向辺のうち $k$ 本を重み 1 にしたとき、頂点 0 から $n-1$ への最短距離を $d$ 以上にできるか判定する。最大の $d$ は二分探索で求まる。

```cpp
bool possible(int n, const vector<pair<int, int>>& edges, int k, int d) {
    min_cost_circulation<> net(n);
    int limit = int(edges.size()) + 1;
    for (auto [u, v] : edges) {
        net.add_edge(u, v, 0, 1, 0);
        net.add_edge(u, v, 0, limit, 1);
    }
    net.add_edge(n - 1, 0, 0, limit, -d);
    return -net.solve()->cost <= k;
}
```

戻り辺で 1 単位あたり $d$ の報酬を与える。経路上の各辺は最初の 1 単位が無料、以降は 1 単位あたり費用 1 となる。双対性により目標を達成できる場合、最小費用の符号を反転した値が必要な変更本数になる。余った変更はどこに使っても距離を縮めない。

辺数を $m$ とすると、無限容量は $m+1$ で代用できる。全辺を重み 1 にしても距離が足りない場合、短い経路に $m+1$ 単位送るだけで報酬から費用を引いた値は $k$ を超える。達成可能なら、負費用の単純閉路は必ず無料の辺を 1 本以上使うので、閉路分解で非負費用の閉路を除くと戻り辺の流量は $m$ 以下になる。

## 構築

```cpp
template<class Cap = long long, class Cost = long long, class T = long long> struct min_cost_circulation;
explicit min_cost_circulation(int n);
int add_edge(int u, int v, Cap hi, Cost cost);
int add_edge(int u, int v, Cap lo, Cap hi, Cost cost);
void add_supply(int v, Cap b);
void add_demand(int v, Cap b);
```

頂点番号は $[0,n)$ 。辺 $u\to v$ に流量の閉区間 $[lo,hi]$ と単位費用を設定し、0 始まりの追加番号を返す。4 引数版は下限 0。下限・上限・費用は負でもよい。多重辺、自己ループを許す。各頂点の流出量から流入量を引いた値が、供給の合計から需要の合計を引いた値になる。負の供給は需要と等価。

`Cap` と `Cost` は 64 ビット以下の符号付き整数型。計算型 `T` の既定は `long long` 。頂点数・辺数・収支の制約は [lower_bound_flow<Cap, T>](lower_bound_flow.md) と同じ。
残余容量、余剰量、費用を $n+1$ 倍した値とその逆符号、価格更新、被約費用、各辺の流量と費用の積、追加順に足し合わせた途中の総費用は `T` に収める。これらの演算で範囲を超えた場合は `overflow_error` を送出する。実行不能を表す `nullopt` とは区別する。
64 ビットでは不足する場合は `min_cost_circulation<long long, long long, __int128>` を使う。入力の型はそのまま、内部計算と総費用・追加流量・ポテンシャルを 128 ビットにできる。

構築は $O(n)$ 、辺追加は償却 $O(1)$ 、供給・需要の追加は $O(1)$ 。

## 求解

```cpp
struct result {
    T cost;
    vector<Cap> flow;
    vector<T> potential;
};
optional<result> solve() const;
struct flow_result {
    T value, cost;
    vector<Cap> flow;
    vector<T> potential;
};
optional<flow_result> flow(
    int s, int t, T limit = numeric_limits<T>::max()) const;
```

`solve()` は指定した収支を満たす最小費用、追加順の辺流量、頂点番号順の整数ポテンシャルを返す。$n=0$ では費用 0 と空配列を返す。

`flow(s, t, limit)` は異なる $s,t$ と非負の上限を受け取る。指定済みの収支に加えて $s$ から $t$ に送れる非負の最大流量を `value` に返す。上限はこの追加分にだけ適用し、省略時は `T` の最大値。`cost` は指定済みの収支や循環も含む総費用の最小値。`flow` と `potential` はそのときの辺流量とポテンシャル。上限 0 は `solve()` と同じ最適値を与える。

どちらも実行不能なら `nullopt` 。上限まで送れなくても、それ以下に実行可能な流量があれば成功する。辺や収支を追加して再計算できる。毎回初めから解き直す。

頂点のポテンシャルを $p$ とすると、各辺の被約費用 $r=cost+p[u]-p[v]$ は、流量が上限未満なら $r\ge 0$ 、下限より大きければ $r\le 0$ となる。流量と収支の検査に加えて、この条件を確認すれば最適性を検証できる。

### アルゴリズム

`flow` では最初に下限制約付き最大流を求める。その後の費用最小化は各頂点の収支を変えないので、最大流量が保たれる。以下の計算量は両方式に共通する。

[下限制約付きフロー](lower_bound_flow.md) で実行可能な流量を 1 つ作り、残余グラフ上で FIFO 順の Cost Scaling と Global Relabel を使う。自己ループは収支に影響しないため、負費用なら上限、それ以外は下限とする。

費用を $n+1$ 倍して許容誤差を 1 まで下げる。最後の残余辺の被約費用は $-1$ 以上。全ての価格に同じ整数を加え、どの価格も $n+1$ の倍数にならないようにしてから $n+1$ で割って切り下げる。避けるべき剰余は高々 $n$ 個である。丸めの境界にある頂点がないため、差が 1 だけ不足する場合も丸め後に負の残余辺は生じない。

辺数を $m$ 、費用の絶対値の最大値を $C$ （辺がなければ 0）とする。実行可能性判定を含め、時間 $O((n+2)^2(m+n+1)\log(2+(n+1)C))$ 、領域 $O(n+m)$ 。
