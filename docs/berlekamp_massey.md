# Berlekamp–Massey 法と BMBM

`#include "library/math/berlekamp_massey.cpp"`

`fps` は [形式的冪級数](formal_power_series.md)、`mint` は `fps::mint`（法 998244353）。添字は 0 始まり。

```cpp
fps a{0, 1, 1, 2};
auto c = berlekamp_massey(a);  // {1, 1}
auto ans = kth_term(a, 10);    // 55
```

## 最短の線形漸化式

```cpp
fps berlekamp_massey(const fps& a)
```

長さ n の列に対し、すべての d ≤ i < n で `a[i] = c[0]*a[i-1] + ... + c[d-1]*a[i-d]` を満たす最短の係数列 c を一つ返す。d は c の長さ。空列と全零列では d = 0。末尾の 0 も次数に含むので取り除かない。

- n ≤ 2^22。
- 時間 O(n(d+1))、追加領域 O(d+1)。最悪時間は O(n²)。

## 第 k 項の推定

```cpp
mint kth_term(const fps& a, long long k)
```

k < n なら a[k] を返す。それ以外では先頭 n 項から上の漸化式を求め、[Bostan–Mori 法](bostan_mori.md) で第 k 項を計算する。全零列では 0 を返す。

- 1 ≤ n ≤ 2^22、0 ≤ k ≤ LLONG_MAX。
- 元の列が次数 D 以下の定係数線形漸化式に初めから従うなら、先頭 2D 項で以降の項が確定する。サンプルが不足すると、入力に一致しても将来の項が異なることがある。
- 既知の項は O(1)。それ以外は時間 O(n(d+1) + d log(d+1) log(k+2))、追加領域 O(d+1)。

複数の k を求める場合は `auto c = berlekamp_massey(a);` を一度だけ実行し、c が空なら 0、それ以外なら `linear_recurrence(a.pre(c.size()), c, k)` を使う。
