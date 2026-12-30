# Binary Indexed Tree

[一覧](../library/README.md) · [実装](../library/data_structure/binary_indexed_tree.cpp) · [テスト](../test/binary_indexed_tree.cpp)

一点加算・区間和には ACL の `atcoder::fenwick_tree` が使える。配列からの線形構築や累積和の下限探索を使う場合はこの型、区間に加算する場合は [区間加算版](range_add_binary_indexed_tree.md) を使う。

添字は 0 始まり、区間は半開区間。要素型 `T` は既定で `long long`。和や差の中間値も含めて型の範囲に収める。

## コンストラクタ

```cpp
binary_indexed_tree<T> fw(int n = 0)
binary_indexed_tree<T> fw(const vector<T>& a)
```

長さ $n$ の零列、または配列 `a` から構築する。配列からは型を推論できる。

**制約** $0 \le n < 2^{31}-1$ 。`T{}` が加法の単位元であること。

**計算量** 時間・空間ともに $O(n)$ 。

## add

```cpp
void fw.add(int i, T x)
```

位置 $i$ に $x$ を加算する。

**制約** $0 \le i < n$ 。

**計算量** $O(\log n)$ 。

## sum

```cpp
T fw.sum(int r) const
T fw.sum(int l, int r) const
```

区間 $[l,r)$ の和を返す。左端を省略すると $l = 0$ 。空区間の和は 0。

**制約** $0 \le l \le r \le n$ 。

**計算量** $O(\log(n+1))$ 。

## lower_bound

```cpp
int fw.lower_bound(T w) const
```

`sum(i + 1) >= w` となる最小の添字 $i$ を返す。該当する要素がなければ $n$ 。空列や $w \le 0$ の場合は 0 を返す。

**制約** すべての要素が非負であること。

**計算量** $O(\log(n+1))$ 。

## 使用例

各位置の値を個数とみなし、先頭から 4 個目が属する位置を求める。

```cpp
#include <bits/stdc++.h>
using namespace std;
#include "library/data_structure/binary_indexed_tree.cpp"

int main(){
    binary_indexed_tree fw(4);
    fw.add(0, 3);
    fw.add(3, 5);
    assert(fw.sum(0, 3) == 3);
    assert(fw.lower_bound(4) == 3);
}
```
