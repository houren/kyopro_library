# Monge コスト最小化

[一覧](../library/README.md) · [実装](../library/graph/monge_minimizer.cpp) · [テスト](../test/monge_minimizer.cpp)

$n$ 個の変数 $0 \le x_i < k$ のコストの和を最小化する。しきい値ごとの頂点を作り、最小カットに帰着する。

```cpp
monge_minimizer<> m(2, 3);
m.add_unary(0, {4, 1, 0});
m.add_pairwise(0, 1, [](int x, int y) { return abs(x - y); });
m.set(1, 0);
auto ans = m.solve();
assert(ans == 2);
```

## 構築

```cpp
template<class T = long long> struct monge_minimizer;
explicit monge_minimizer(int n, int k, T inf = numeric_limits<T>::max());
```

$n \ge 0$ 、 $k \ge 1$ 。`T` は 64 bit 以下の符号付き整数型。変数番号は $[0,n)$ 。初期コストは 0。構築時間は $O(1+nk)$ 。
最初の `solve` または `restore` より前に全条件を追加する。

## 単項・二項コスト

```cpp
template<class F> void add_unary(int i, F f);
void add_unary(int i, const vector<T>& a);
template<class F> void add_pairwise(int i, int j, F f);
void add_pairwise(int i, int j, const vector<vector<T>>& a);
```

それぞれ $f(x_i)$ 、 $f(x_i,x_j)$ を加える。関数の代わりに長さ $k$ の配列または $k \times k$ の表を渡せる。負の値も使える。
二項では $i \ne j$ とし、隣接するすべての行・列で $f(x,y)+f(x+1,y+1)\le f(x+1,y)+f(x,y+1)$ が必要。
関数評価が定数時間なら、償却時間は単項 $O(k)$ 、二項 $O(k^2)$ 。

## 固定と条件付きコスト

```cpp
void set(int i, int x);
void add_cost_if_any_ge(const vector<pair<int,int>>& cond, T c);
void add_cost_if_any_lt(const vector<pair<int,int>>& cond, T c);
```

`set` は $x_i$ を $[0,k)$ の値 `x` に固定する。同一変数に異なる値を指定しない。償却 $O(1)$ 時間。
`cond` の組 $(i,d)$ のいずれかで $x_i \ge d$ または $x_i < d$ が成立したとき、それぞれ非負の $c$ を一度加える。空なら加算しない。しきい値 $d$ は任意の `int` 。償却 $O(1+|cond|)$ 時間。

## 最適値と復元

```cpp
T solve();
vector<int> restore();
```

`solve` は最小値、`restore` は最適な割り当てを一つ返す。初回に [最大流](max_flow.md) を解き、結果を保持する。
構築したグラフの頂点数 $V$ は $2+n(k-1)$ に条件付きコスト 1 件につき高々 1 を加えたもの。辺数 $E$ は構築と各追加の時間の和に比例する量以下。最大流の頂点数・辺数制約を満たすこと。初回は $O(V^2(E+1)+n)$ 時間、領域は $O(V+E+n)$ 。以後は最小値が $O(1)$ 、復元が $O(n+1)$ 時間。

各コストと最適値は `T` に収める。正の `inf` は有限辺の容量と最小カット容量より大きくする。十分条件は、各単項・二項について隣接差の絶対値と隣接する混合差分の絶対値を全て足し、条件付きコストの総和を加えた値が `inf` 未満であること。
