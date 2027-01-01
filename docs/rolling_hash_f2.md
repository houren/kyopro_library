# F₂ 上の Rolling Hash

[一覧](../library/README.md) · [実装](../library/string/rolling_hash_f2.cpp) · [テスト](../test/rolling_hash_f2.cpp)

同じ長さの 2 列を要素ごとに XOR した列のハッシュを、両方のハッシュの XOR で得られる。

```cpp
rolling_hash_f2 a({1, 2, 3}), b({4, 5}), c({6, 6});
assert((a.prod(1, 3) ^ b.prod(0, 2)) == c.prod(0, 2));
```

## 構築

```cpp
explicit rolling_hash_f2(const vector<uint64_t>& a, uint64_t base = 123456789);
```

各整数をビット列が係数を表す多項式とみなす。加算は XOR、乗算は $x^{64}$ と `0x247f43cb7` が表す多項式の和を法とする。
長さ $n$ は `int` に収まり、`base` は 2 以上。比較する列では同じ基数を使う。
時間 $O(64n+1)$ 、領域 $O(n+1)$ 。

## 区間ハッシュ

```cpp
uint64_t prod(int l, int r) const;
```

$[l,r)$ の先頭を 0 乗として $\sum_{i=l}^{r-1} a_i\,base^{i-l}$ を返す。空区間は 0。
$0 \le l \le r \le n$ 。時間 $O(64)$ 。
長さはハッシュに含まれず、同じ長さでも衝突はあり得る。厳密な一致が必要なら元の列も確認する。
