# Pseudoflow による最小カット

[一覧](../library/README.md) · [実装](../library/graph/pseudoflow.cpp) · [テスト](../test/pseudoflow.cpp)

有向グラフの最小カット値と始点側の頂点集合を求める。格子の領域分割や多値ラベルの最適化など、解を頂点の所属から復元できる問題に向く。辺ごとの流量や流量上限、追加計算が必要なら [max_flow](max_flow.md) を使う。

```cpp
pseudoflow<> g(4, 0, 3);
g.add_edge(0, 1, 10);
g.add_edge(1, 2, 3);
g.add_edge(2, 3, 10);
auto [cost, side] = g.solve();
assert(cost == 3 && side == vector<bool>({true, true, false, false}));
```

## 構築と辺の追加

```cpp
template<class Cap = long long> struct pseudoflow;
pseudoflow(int n, int s, int t);
void add_edge(int u, int v, Cap c);
```

$n$ 頂点のグラフに始点 $s$ と終点 $t$ を固定する。`add_edge` で $u$ から $v$ に容量 $c$ の有向辺を追加する。自己ループ、多重辺、逆向きの辺を許す。

頂点番号は $[0,n)$ 、 $s \ne t$ 。`Cap` は `bool` を除く 64 ビット以下の整数型で $c \ge 0$ 。辺数 $m$ は `int` に収める。容量の合計には `__int128` を使い、最小カット値は `Cap` に収まること。

構築は $O(n)$ 時間、辺追加は償却 $O(1)$ 時間、全体の領域は $O(n+m)$ 。

## 最小カット

```cpp
pair<Cap, vector<bool>> solve();
```

最小カット値と、始点側の頂点を真とする長さ $n$ の配列を返す。複数の解がある場合は始点側が包含関係で最小のものを返す。最大流最小カット定理により、値は最大流量にも等しい。

全辺の登録後に 1 回だけ呼ぶ。呼び出した後の辺追加と再実行はできない。
時間の上界は $O(n^2(m+1))$ 。容量の大きさに比例する反復はない。

## 仕組み

始点から出る辺と終点へ入る辺を飽和させ、内部頂点ごとに流入量から流出量を引いた収支を持つ。上の例では頂点 1 の余剰 10 と頂点 2 の不足 10 のうち 3 だけを解消できる。残った余剰 7 を始点に戻さずに、最小値 $10-7=3$ が分かる。

余剰から不足への残余経路がなくなると、始点と余剰から残余辺で到達できる頂点を始点側にする。この集合は全ての余剰を含み、不足を含まない。外向きの辺は飽和し、内向きの辺の流量は 0 なので、始点の初期流出量から残った余剰の合計を引いた下界に一致する。下界を達成するどのカットにもこの集合が含まれる。

[Hochbaum と Orlin の論文](https://hochbaum.ieor.berkeley.edu/html/pub/Hoch-Orlin-HPFspeedups2013.pdf) を参考に、余剰のある根を高さの大きい順に処理する。木の連結と分割では経路を直接たどる。
