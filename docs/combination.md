# 組合せと順列

[一覧](../library/README.md) · [実装](../library/math/combination.cpp) · [テスト](../test/combination.cpp)

多数の組合せや順列を求めるときに、階乗の逆元計算を構築時の 1 回にまとめる。

```cpp
#include "library/math/montgomery_modint.cpp"
#include "library/math/combination.cpp"

void example() {
    combination<montgomery_modint<>> c(200000);
    assert(c.comb(5, 2) == 10 && c.perm(5, 2) == 20);
}
```

## 構築

```cpp
template<class Mint> struct combination;
explicit combination(int n);
```

$0$ から $N$ までの階乗と逆階乗を前計算する。$N$ は構築時の引数 `n` 。
`Mint` は `montgomery_modint` や ACL の modint など、整数からの変換、乗算、`mod()` 、`inv()` を持つ型。法 $p$ は `int` に収まる素数で、使用中は変更しない。$0 \le N < p$ 。
時間 $O(N+\log p)$ 、領域 $O(N+1)$ 。

## 階乗

```cpp
Mint factorial(int n) const;
Mint inv_factorial(int n) const;
```

$n!$ とその逆元をそれぞれ返す。$0 \le n \le N$ 。各 $O(1)$ 時間。

## 組合せと順列

```cpp
Mint comb(int n, int k) const;
Mint perm(int n, int k) const;
```

$n$ 個から $k$ 個を選ぶ組合せ数と順列数をそれぞれ返す。$n \le N$ とし、$k < 0$ または $k > n$ なら 0 を返す。各 $O(1)$ 時間。
