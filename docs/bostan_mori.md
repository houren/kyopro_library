# Bostan–Mori 法と線形漸化式

`#include "library/math/bostan_mori.cpp"`

`fps` は [形式的冪級数](formal_power_series.md)、`mint` は `fps::mint`（法 998244353）。添字は 0 始まり。

```cpp
// Fibonacci 数列の第 10 項。どちらも 55。
auto a = linear_recurrence({0, 1}, {1, 1}, 10);
auto b = bostan_mori({0, 1}, {1, -1, -1}, 10);
```

## 線形漸化式の第 k 項

```cpp
mint linear_recurrence(const fps& a, const fps& c, long long k)
```

初期値 a と係数 c を受け取り、第 k 項を返す。d = a.size() として、i ≥ d では `a[i] = c[0]*a[i-1] + ... + c[d-1]*a[i-d]`。例えば `linear_recurrence({1,2}, {3,4}, 2)` は 3×2 + 4×1 = 10。

- 1 ≤ d ≤ 2^22、c.size() = d、0 ≤ k ≤ LLONG_MAX。
- k < d なら O(1)。それ以外は時間 O(d log(d+1) log(k+2))、追加領域 O(d)。

分母を `{1, -c[0], ..., -c[d-1]}` とし、初期値の多項式と分母の積の先頭 d 項を分子に使う。

## 有理式の第 k 係数

```cpp
mint bostan_mori(fps f, fps g, long long k)
```

f(x) / g(x) を原点で展開した x の k 次の係数を返す。分子は空でも、分母以上の次数でもよい。

- f.size() ≤ 2^22、1 ≤ g.size() ≤ 2^22 + 1、g[0] ≠ 0、0 ≤ k ≤ LLONG_MAX。
- n を入力の長い方の項数として時間 O(n log(n+1) log(k+2))、追加領域 O(n)。

分子と分母に g(−x) を掛けると、分母には偶数次しか残らない。分子は k と偶奇が同じ項だけを残し、添字を半分にする。[NTT](number_theoretic_transform.md) のビット反転順では x と −x の評価値が隣り合うため、g(−x) の変換を省ける。分母の逆変換も半分の長さで済む。
