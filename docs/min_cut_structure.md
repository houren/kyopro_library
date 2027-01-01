# 全最小カットの構造

[一覧](../library/README.md) · [実装](../library/graph/min_cut_structure.cpp) · [テスト](../test/min_cut_structure.cpp)

始点と終点を固定し、同じ最小値を達成する全ての分割について調べる。最小カットが一つ欲しいときは [max_flow](max_flow.md) の `min_cut(s)` で足りる。

## 例

容量 1 の一本道 $0 \to 1 \to 2 \to 3$ では、どの辺を切っても費用は 1。始点側の集合は次の 3 通りになる。

| 始点側 | 頂点 1 が入る | 頂点 2 が入る |
| --- | --- | --- |
| {0} | × | × |
| {0, 1} | ○ | × |
| {0, 1, 2} | ○ | ○ |

頂点 2 を含む行は全て頂点 1 も含む。逆は 2 行目で成り立たない。

```cpp
#include "library/graph/min_cut_structure.cpp"
```

```cpp
max_flow<> g(4);
g.add_edge(0, 1, 1);
g.add_edge(1, 2, 1);
g.add_edge(2, 3, 1);
g.flow(0, 3);
min_cut_structure cuts(g, 0, 3);
assert(!cuts.unique());
assert(cuts.implies(2, 1) && !cuts.implies(1, 2));
```

## 構築と問い合わせ

```cpp
struct min_cut_structure;
template<class Cap> min_cut_structure(const max_flow<Cap>& g, int s, int t);
bool unique() const;
bool always_source(int v) const;
bool always_sink(int v) const;
int component(int v) const;
bool implies(int u, int v) const;
const vector<vector<int>>& dag() const;
```

$n$ 頂点 $m$ 辺の `max_flow` で異なる頂点 $s$ から $t$ への最大流を流し終えてから構築する。流量制限で増加路が残っている状態では使えない。頂点番号は $[0,n)$ 。構築後に元のグラフを変更しても結果は変わらない。

| 操作 | 返り値 |
| --- | --- |
| `unique()` | 最小カットの頂点分割が 1 通りなら真 |
| `always_source(v)` | 全ての最小カットで始点側なら真 |
| `always_sink(v)` | 全ての最小カットで終点側なら真 |
| `component(v)` | 始点側に固定なら -1、終点側に固定なら -2、その他は 0 以上のグループ番号 |
| `implies(u, v)` | $u$ が始点側で $v$ が終点側になる最小カットが存在しなければ真。$u$ が終点側に固定の場合も真 |
| `dag()` | 所属が変わり得るグループ間の依存関係を表す隣接リストへの参照 |

構築は時間・領域ともに $O(n+m)$ 。`implies` は最悪 $O(n+m)$ 時間、追加領域 $O(n)$ 。他の問い合わせは $O(1)$ 時間。2 頂点が常に同じ側かは `component(u) == component(v)` で判定できる。

## 全ての最小カットを表す仕組み

最大流の残余グラフで、始点側から終点側に残余辺が 1 本も出ないことが最小カットの必要十分条件になる。したがって始点から到達できる頂点は必ず始点側、終点に到達できる頂点は必ず終点側になる。

残りの頂点を互いに到達できるグループ（強連結成分）にまとめる。グループ番号はトポロジカル順で、`dag()[i]` に $j$ があれば $i<j$ 。グループ $i$ を始点側に置くと $j$ も始点側に置く必要がある。この条件を全て満たす選び方と最小カットが一対一に対応する。重複辺は除くが、推移的に導ける辺は残る。

始点側を最小にするには固定された始点側だけを選ぶ。最大にするには固定された終点側以外を全て選ぶ。両者が一致するときに限り分割は一意になる。
