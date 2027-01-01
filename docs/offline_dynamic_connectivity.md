# オフライン動的連結性

[一覧](../library/README.md) · [実装](../library/graph/offline_dynamic_connectivity.cpp) · [テスト](../test/offline_dynamic_connectivity.cpp)

無向辺を削除できる連結性クエリを一括処理する。辺の有効期間を問い合わせ番号で区切り、[Undoable Union-Find](undoable_union_find.md) で時刻ごとの状態を復元する。

```cpp
long long zero() { return 0; }
using graph_type = offline_dynamic_connectivity<long long, plus<long long>{}, zero>;

void example() {
    graph_type g(vector<long long>{2, 3});
    g.add_edge(0, 1);
    int a = g.prod(0);
    g.erase_edge(1, 0);
    int b = g.same(0, 1);
    auto answer = g.run();
    assert(answer[a].second == 5 && answer[b].first == 0);
}
```

## 構築

```cpp
template<class S, auto op, auto e> struct offline_dynamic_connectivity;
explicit offline_dynamic_connectivity(int n = 0);
explicit offline_dynamic_connectivity(vector<S> a);
```

頂点値を `e()` または `a[i]` で初期化し、辺のないグラフを作る。`op` は結合的かつ可換で、`e()` は単位元を返す。値のコピーと演算を定数時間とする。頂点数 $n$ は非負で、頂点番号は $[0,n)$ 。頂点数と総操作数は `int` に収める。構築は $O(n)$ 時間。

## 更新

```cpp
void add_edge(int u, int v);
void erase_edge(int u, int v);
void update(int v, const S& value);
```

無向辺を 1 本追加または削除する。多重辺と自己ループを許し、削除時には対応する辺が必要。`update` は頂点 $v$ の値に `value` を `op` で合成する。成分が分かれた後も更新は頂点に残る。
異なる有効辺の数を $m$ として辺の操作は償却 $O(\log(m+2))$ 、頂点の更新は償却 $O(1)$ 時間。

## 問い合わせ登録

```cpp
int same(int u, int v);
int size(int v);
int num();
int prod(int v);
```

登録時点での連結判定、成分サイズ、全成分数、成分の集約値をそれぞれ問い合わせる。戻り値は全種類を通した 0 始まりの問い合わせ番号。各償却 $O(1)$ 時間。

## 一括処理

```cpp
vector<pair<int, S>> run() const;
```

登録順に回答を返す。`prod` の回答は `{-1, 集約値}` 、他は `{答え, e()}` で、連結判定は 0 または 1。問い合わせがなければ空。実行後も追加登録と再実行ができる。
更新操作数を $u$ 、問い合わせ数を $q$ とし、時間 $O(n+q+u\log(q+2)\log(n+2))$ 、領域 $O(n+q+u\log(q+2))$ 。
