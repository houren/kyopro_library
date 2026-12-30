# 区間加算 Binary Indexed Tree

[一覧](../library/README.md) · [実装](../library/data_structure/range_add_binary_indexed_tree.cpp) · [テスト](../test/range_add_binary_indexed_tree.cpp)

差分と、差分に添字を掛けた値を 2 本の [BIT](binary_indexed_tree.md) で管理する。添字は 0 始まり、区間は半開区間。要素型 `T` は既定で `long long`。差分、符号反転、添字との積、累積和などの中間値も型の範囲に収める。

## コンストラクタ

```cpp
range_add_binary_indexed_tree<T> fw(int n = 0)
range_add_binary_indexed_tree<T> fw(const vector<T>& a)
```

長さ $n$ の零列、または配列 `a` から構築する。配列からは型を推論できる。

**制約** $0 \le n < 2^{31}-1$ 。`T{}` が加法の単位元であること。

**計算量** 時間・空間ともに $O(n)$ 。

## add

```cpp
void fw.add(int l, int r, T x)
```

区間 $[l,r)$ の各要素に $x$ を加算する。空区間への加算は無操作。

**制約** $0 \le l \le r \le n$ 。

**計算量** $O(\log(n+1))$ 。

## sum

```cpp
T fw.sum(int r) const
T fw.sum(int l, int r) const
```

区間 $[l,r)$ の和を返す。左端を省略すると $l = 0$ 。空区間の和は 0。

**制約** $0 \le l \le r \le n$ 。

**計算量** $O(\log(n+1))$ 。

## 使用例

```cpp
#include <bits/stdc++.h>
using namespace std;
#include "library/data_structure/range_add_binary_indexed_tree.cpp"

int main(){
    range_add_binary_indexed_tree fw(73);
    fw.add(0, 73, 2);
    fw.add(1, 3, -1);
    assert(fw.sum(73) == 144 && fw.sum(2) == 3);
}
```
