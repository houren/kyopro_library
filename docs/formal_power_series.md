# 形式的冪級数

`#include "library/math/formal_power_series.cpp"`

```cpp
fps f{1, 2, 3};                  // 1 + 2x + 3x²
auto a = f.inv(4);               // 1, -2, 1, 4
auto b = fps{0, 1}.exp(3);       // 1, 1, 1/2
auto [q, r] = f.divmod({1, 1});  // q = -1 + 3x, r = 2
auto y = f.eval({0, 1, 1});      // 1, 6, 6
auto g = f.taylor_shift(2);      // 17, 14, 3
auto h = interpolate({1, 3, 5}, {6, 34, 86});  // 1, 2, 3
```

`fps` は `formal_power_series`、`mint` は `fps::mint`（法 998244353）。`vector<mint>` を継承し、添字 i に i 次の係数を置く。空列も零多項式を表す。通常の演算では末尾の 0 を残す。

## 係数列と四則演算

```cpp
fps()
fps(size_t n, mint value = 0)
fps(initializer_list<mint> values)
fps(vector<mint> a)
fps pre(int n) const
fps operator+(fps a, const fps& b)   // - も同様
fps& operator+=(const fps& b)        // -= も同様
fps operator*(fps a, fps b)
fps operator*(fps a, mint c)         // c * a, a / c も可
fps& operator*=(mint c)              // /= も同様
```

`pre(n)` は先頭 n 項を返し、不足分を 0 で埋める。加減算は長い方の長さに合わせる。積は [NTT](number_theoretic_transform.md) の通常の畳み込み。級数として a / b を n 項求めるには `(a.pre(n) * b.inv(n)).pre(n)` を使う。

- n ≥ 0。積の出力長は 2^23 以下。スカラー除算では c ≠ 0。
- 積は出力長 L に対して O(L log L)。その他は処理する項数に対して線形。

## 微積分

```cpp
fps diff() const
fps integral() const
```

微分は定数以下なら空列を返す。積分は定数項を 0 として長さを 1 増やす。

- 積分前の項数は法未満。
- ともに項数に対して線形。

## 逆数・対数・指数・累乗

```cpp
fps inv(int n = -1) const
fps log(int n = -1) const
fps exp(int n = -1) const
fps pow(long long k, int n = -1) const
```

順に乗法逆元、形式対数、形式指数、k 乗を先頭 n 項まで求める。n = -1 は元の項数、n = 0 は空列。存在しない係数は 0 とする。0 乗は零多項式でも 1。

旧 `fps_pow(f, k)` から移す場合は出力長に注意する。`fps{1, 1}.pow(2)` は先頭 2 項の [1, 2] を返す。多項式の全係数が必要なら `fps{1, 1}.pow(2, 3)` と書く。

- 入力と出力は各 2^22 項以下。n > 0 の場合、定数項は inv で非零、log で 1、exp で 0。k ≥ 0。
- 時間 O(n log n)、累乗はさらに O(log(k+1))。追加領域 O(n)。

逆数は Newton 法で既知の k 項を 2k 項に伸ばす。長さ 2k の巡回積で折り返す低次を捨て、逆数の変換結果を補正にも使う。指数は g = exp(f) とその逆数を段階的に更新し、x(gf' − g') の上位から f − log(g) を求める。

## 多項式除算

```cpp
pair<fps, fps> divmod(fps divisor) const
```

多項式の商と余りをこの順に返す。両方とも末尾の 0 を取り除き、零多項式は空列にする。

- 除数は非零。両方の項数の最大値 N は 2^22 以下。
- 時間 O(N log N)、追加領域 O(N)。

## Taylor Shift

```cpp
fps taylor_shift(mint c) const
```

f(x+c) の係数を元と同じ長さで返す。空列なら空列。c = 1 なら k 次の係数は i ≥ k にわたる `f[i] * C(i,k)` の総和になる。

- 項数 n ≤ 2^22。
- 時間 O(n log n)、追加領域 O(n)。階乗と逆階乗で二項係数を分解し、畳み込みを 1 回行う。

## 多点評価

```cpp
vector<mint> eval(const vector<mint>& points) const
```

各点での値を入力順に返す。重複点と空列を許す。

- 入力は 2^22 項以下、点数は 2^22 未満。
- 項数と点数の和を N として時間 O(N log² N)、追加領域 O(N log N)。

根で係数を反転して逆数を求め、各節点では兄弟側の多項式との積の必要な部分だけを取り出す。巡回畳み込みで折り返す低次の項は使わない。補間でもこの多点評価を使い、積の木を共有する。

## 任意点の多項式補間

```cpp
fps interpolate(const vector<mint>& x, const vector<mint>& y)
```

全 i で f(x[i]) = y[i] を満たす次数 n 未満の多項式を、末尾の 0 を含む n 項で返す。空列同士なら空列。係数列 f の長さが n なら `interpolate(x, f.eval(x)) == f`。

- n = x.size() = y.size() < 2^22。x の要素は法 998244353 で相異なること。
- 時間 O(n log² n)、追加領域 O(n log n)。

各点の一次式の積を P とする。P の導関数を多点評価し、各葉に y[i] / P'(x[i]) を置く。分割統治で左右の値にそれぞれ反対側の部分木の積を掛けて足すと、根で補間多項式が得られる。

## 参考

[AtCoder Library](https://github.com/atcoder/ac-library) と [Nyaan's Library](https://github.com/NyaanNyaan/library) の畳み込みを速度比較に使用した。
