# Sparse Table

[一覧](../library/README.md) · [実装](../library/data_structure/sparse_table.cpp) · [テスト](../test/sparse_table.cpp)

区間最小値・最大値・GCD など、静的な配列上の区間積を求める。以下では `op` と `e` 、要素型 `S` のコピーを定数時間とする。

## コンストラクタ / init

```cpp
sparse_table<S, op, e> st
sparse_table<S, op, e> st(const vector<S>& a)
void st.init(const vector<S>& a)
```

引数なしでは空列を持つ。配列を渡すと長さが 2 の冪の区間積を前計算する。`init` で再構築できる。

**制約** $0 \le n \le 2^{31}-1$ 。`op` は結合的かつ冪等で、`op(x, x) == x` が成り立つこと。`e()` は単位元を返す。

**計算量** 時間・空間ともに $O(n \log(n+1))$ 。

## prod

```cpp
S st.prod(int l, int r) const
```

0 始まりの半開区間 $[l,r)$ の積を返す。空区間では `e()` を返す。

**制約** $0 \le l \le r \le n$ 。

**計算量** $O(1)$ 。

## 使用例

```cpp
#include <bits/stdc++.h>
using namespace std;
#include "library/data_structure/sparse_table.cpp"

int minimum(int x, int y){ return min(x, y); }
int identity_value(){ return INT_MAX; }

int main(){
    vector<int> a = {5, 3, 2, 4};
    sparse_table<int, minimum, identity_value> st(a);
    assert(st.prod(1, 4) == 2);
    assert(st.prod(2, 2) == INT_MAX);
}
```
