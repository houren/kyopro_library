# Project Selection（燃やす埋める問題）

[一覧](../library/README.md) · [実装](../library/graph/project_selection.cpp) · [テスト](../test/project_selection.cpp)

案件ごとの利益、依存関係、グループごとの報酬や費用から、純利益が最大になる案件集合を求める。始点側を採用とし、[Pseudoflow](pseudoflow.md) で最小カットを 1 回求める。

```cpp
project_selection<> p(3);
p.add_profit(0, 9);
p.add_profit(1, -5);
p.add_profit(2, -3);
p.require(0, 1);                // 0 の採用には 1 が必要
p.add_bonus({0, 2}, 6);         // 両方を採用すると +6
p.add_shared_cost({0, 2}, 2);   // 片方でも採用すると一度だけ -2
auto [profit, chosen] = p.solve();
assert(profit == 5 && chosen == vector<bool>({true, true, true}));
```

## 構築と条件の追加

```cpp
template<class T = long long> struct project_selection;
explicit project_selection(int n);
void add_profit(int v, T value);
void require(int u, int v);
void add_penalty(int u, int v, T cost);
void add_bonus(const vector<int>& group, T value);
void add_shared_cost(const vector<int>& group, T cost);
```

同じ案件への指定は加算する。案件番号は $[0,n)$ 。

| 操作 | 効果 |
| --- | --- |
| `add_profit` | 採用時に `value` を得る。負の値で費用を表す |
| `require` | $u$ を採用するなら $v$ も必ず採用する。逆向きの制約はない |
| `add_penalty` | $u$ を採用して $v$ を採用しないときだけ `cost` を払う |
| `add_bonus` | 全員採用なら `value` を得る。空集合なら常に得る |
| `add_shared_cost` | 一つでも採用すると `cost` を一度払う。空集合なら払わない |

`T` は 64 ビット以下の符号付き整数型。費用とボーナスは非負。正の利益とボーナスの合計は `T` に収まること。必須条件を表す辺の容量はこの合計に 1 を足した値で自動設定する。
$n \ge 0$ とし、補助頂点と始点・終点を含む頂点数および各頂点の残余辺数は `int` に収まること。
構築は $O(1)$ 、グループの追加は償却 $O(1+|\mathrm{group}|)$ 、その他の追加は償却 $O(1)$ 。

## 最適化

```cpp
pair<T, vector<bool>> solve() const;
```

最大純利益と、採用案件を真とする長さ $n$ の配列を返す。同点なら包含関係で最小の集合を返す。空の案件集合も許す。条件を追加して再計算できる。

グループ指定ごとに高々 1 個の補助頂点とグループの要素数に 1 を足した本数の辺を使う。他の条件は各 1 辺以下。構築したグラフを $V$ 頂点 $E$ 辺とすると、1 回あたり時間 $O(V^2(E+1))$ 、領域 $O(V+E)$ 。
