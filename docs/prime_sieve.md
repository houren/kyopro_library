# 素数表

[一覧](../library/README.md) · [実装](../library/math/prime_sieve.cpp) · [テスト](../test/prime_sieve.cpp)

篩で求めた素数列を使い、表の上限の 2 乗まで判定できる。

```cpp
prime_sieve s(10);
assert(s.primes() == vector<int>({2, 3, 5, 7}));
assert(s.is_prime(97) && !s.is_prime(100));
```

## 構築

```cpp
explicit prime_sieve(int n = 0);
void init(int n);
```

$0$ 以上 $n$ 以下の表を作る。`init` は素数列も作り直す。
$n \ge 0$ 。時間 $O(1+n\log\log(n+3))$ 、領域は過去最大の上限を $N$ として $O(N+1)$ 。

## 列挙と判定

```cpp
const vector<int>& primes() const;
bool is_prime(long long x) const;
```

`primes` は $n$ 以下の素数の昇順列を定数参照で返す。$n<2$ なら空。再構築すると内容が変わる。取得は $O(1)$ 時間。
`is_prime` は $x$ が素数かどうかを返す。$x<2$ は常に偽。$x \ge 2$ では $x\le n^2$ が必要。$x\le n$ では $O(1)$ 、それ以外では $\sqrt{x}$ 以下の素数の個数を $p$ として $O(p+1)$ 時間。
