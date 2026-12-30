# Wavelet Matrix

[一覧](../library/README.md) · [実装](../library/data_structure/wavelet_matrix.cpp) · [テスト](../test/wavelet_matrix.cpp) · [使用例](#使用例)

整数列の区間を Binary Trie として扱う。値を変更しない場合は `wavelet_matrix`、変更先が事前に分かる場合は `offline_wavelet_matrix` を使う。

`T` は入力配列の整数型、`B` はビット数（段数）、`F` は関数やラムダの型を表す。
クエリの値型 **`U` は 64 段以下なら `unsigned long long`、65 段以上なら `__uint128_t`** となる。

## コンストラクタ

```cpp
(1) wavelet_matrix wm(const vector<T>& a)
(2) offline_wavelet_matrix dyn(const vector<T>& a, const vector<pair<int, T>>& updates)
```

長さ $N$ の整数列 `a` から構築する。(2) では `updates` に変更クエリごとの組 `{位置, 変更後の値}` を渡す。登録順は任意で、重複も許す。構築時には変更を適用しない。

`wavelet_matrix wm(a);` のように山括弧ごと省くと、`a` の要素型から `B = numeric_limits<T>::digits` を推論する。符号ビットは含めない。
例えば `int` は 31 段、`long long` は 63 段、`__int128_t` は 127 段、`__uint128_t` は 128 段になる。

値域が狭い場合は `wavelet_matrix<20> wm(a);` や `offline_wavelet_matrix<20> dyn(a, updates);` のように段数を指定できる。
空の `<>` は指定できない。

**制約**

- $1 \le B \le 128$
- 初期値と変更後の値は $0$ 以上 $2^B$ 未満。
- 位置は $0$ 以上 $N$ 未満。添字と順位はすべて 0 始まり。

変更クエリの回数を $Q$ とし、 $L = 1 + \log_2(N+Q+1)$ とする。計算量はコールバックの実行時間を除く。

**計算量** (1) $O(BN)$ / (2) $O((N+Q)(B+L))$

## range

```cpp
view wm.range(int l, int r)
```

`a[l], ..., a[r-1]` を表す `view` を返す。更新後の値は取得済みの `view` にも反映される。本体の生存中に使う。

**制約** $0 \le l \le r \le N$

**計算量** $O(1)$

## 区間クエリ

以下では `auto t = wm.range(l, r);` とする。`mask` を指定すると、各値に XOR を適用した `y = a[i] ^ mask` に対してクエリを行う。元の配列は変化しない。

### size

```cpp
long long t.size()
```

有効な要素数を返す。空区間では 0 である。

**計算量** 静的版 $O(1)$ / 更新版 $O(L)$

### count

```cpp
long long t.count(U x)
```

値が `x` に等しい要素の個数を返す。

**計算量** 静的版 $O(B)$ / 更新版 $O(B+L)$

### kth

```cpp
U t.kth(long long k, U mask = 0)
```

`y` を昇順に並べたときの `k` 番目の値を返す。重複も数える。`t.kth(0)` は最小値である。

**制約** `0 <= k < t.size()`

**計算量** 静的版 $O(B)$ / 更新版 $O(BL)$

### count_less

```cpp
long long t.count_less(U x, U mask = 0)
```

`y < x` を満たす要素の個数を返す。

**計算量** 静的版 $O(B)$ / 更新版 $O(BL)$

### freq

```cpp
long long t.freq(U lo, U hi, U mask = 0)
```

`lo <= y < hi` を満たす要素の個数を返す。上限を設けない場合は `t.size() - t.count_less(lo, mask)` を使える。

**制約** `lo <= hi`

**計算量** 静的版 $O(B)$ / 更新版 $O(BL)$

### child

```cpp
view t.child(int b)
```

次のビットが `b` の子を返す。子では残りの下位ビットだけを扱う。例えば 3 ビットの値 `5 = 0b101` は `t.child(1)` では `1 = 0b01` になる。

`t.d` は残りのビット数、`[t.l, t.r)` は段 `t.d` での区間である。根は段 `B`、葉は段 0 である。

**制約** `t.d > 0`、`b` は 0 または 1

**計算量** $O(1)$

### descend

```cpp
U t.descend(F&& f)
```

各段で `int f(view left, view right)` を呼び、選んだビットを上位から連結した値を返す。左に進むなら 0、右なら 1 を返す。葉では `f` を呼ばず 0 を返す。

**制約** `t.size() > 0`。各段で有効な要素がある子を選ぶこと。

**計算量** 静的版 $O(B)$ / 更新版 $O(B+L)$

更新版で毎段 `size()` を呼ぶ場合は合計 $O(BL)$ となる。

### visit

```cpp
void t.visit(U lo, U hi, F f, U mask = 0)
```

`lo <= y < hi` を満たす要素を重複なく部分木に分け、各部分木について `void f(int d, int l, int r)` を呼ぶ。`[l, r)` は段 `d` での区間である。該当する要素がなければ呼ばない。

**制約** `lo <= hi`

**計算量** 静的版 $O(B)$ / 更新版 $O(BL)$

`f` の呼び出しは $O(B)$ 回である。

## 各段へのデータ追加

### for_each_layer

```cpp
void wm.for_each_layer(F f)
```

段 `B` から 0 まで順に `void f(int d, const vector<int>& order)` を呼ぶ。
`order[j]` は段 `d` の位置 `j` に対応する元の添字である。更新版では無効な候補に `-1` が入る。`order` の参照は呼び出し中のみ有効である。

**計算量** 静的版 $O(BN)$ / 更新版 $O(B(N+Q))$

### for_each_point

```cpp
void wm.for_each_point(int p, F f)
```

`a[p]` の現在値が各段で占める位置 `j` について `void f(int d, int j)` を呼ぶ。値を変えずに重みだけを更新するときに使える。

**制約** $0 \le p < N$

**計算量** $O(B)$

## 更新版専用の操作

### get

```cpp
U dyn.get(int p)
```

`a[p]` の現在値を返す。

**制約** $0 \le p < N$

**計算量** $O(1)$

### set

```cpp
(1) void dyn.set(int p, U x)
(2) void dyn.set(int p, U x, F f)
```

`a[p]` に `x` を代入する。(2) は各段の位置の変化を `void f(int d, int j, bool on)` に通知する。旧位置では `on = false`、新位置では `on = true` である。同じ値を代入した場合は呼ばない。

**制約**

- $0 \le p < N$
- `x` は `a[p]` の初期値または `{p, x}` として登録した値。

**計算量** $O(BL)$

## 使用例

```cpp
#include <bits/stdc++.h>
using namespace std;
#include "library/data_structure/wavelet_matrix.cpp"

int main(){
    vector<int> a = {5, 2, 5, 1};
    wavelet_matrix wm(a);
    cout << wm.range(0, 3).kth(0) << '\n';  // 2
}
```

以下の例は同じスコープで順に実行できる。

```cpp
vector<int> a = {5, 2, 5, 1};
wavelet_matrix<3> wm(a);
auto t = wm.range(0, 3);  // {5,2,5}
t.count(5);              // 2
t.kth(0);                // 2 (0-indexed)
t.kth(0, 4);             // min(a[i] ^ 4) = 1
t.count_less(4);         // 1
t.freq(1, 3, 4);         // 1 <= (a[i] ^ 4) < 3 が 2 個
```

### Range kth largest

大きい順に k 番目の値は `t.kth(t.size()-1-k)` でも求められる。`descend` では右の子から数える。

```cpp
auto kth_largest = [](auto v, long long k){
    assert(0 <= k && k < v.size());
    return v.descend([&](auto, auto right){
        long long n = right.size();
        if(k < n) return 1;
        k -= n;
        return 0;
    });
};
assert(kth_largest(t, 0) == 5);
assert(kth_largest(t, 2) == 2);
```

### 値域内の重みの和

各段に累積和を載せ、`visit` で得た区間の和を足す。各部分木の中では元の添字順が保たれるが、部分木をまたぐ順序は保証されない。

```cpp
vector<long long> w = {3, 7, 4, 2};
vector<vector<long long>> s(4); // B+1 段
wm.for_each_layer([&](int d, const vector<int>& order){
    s[d].assign(order.size()+1, 0);
    for(int j=0; j<(int)order.size(); ++j)
        s[d][j+1] = s[d][j] + w[order[j]];
});
long long ans = 0;
t.visit(2, 6, [&](int d, int l, int r){
    ans += s[d][r] - s[d][l];
}); // 3+7+4 = 14
```

### 重み付き kth

非負整数の重みを出現回数とみなし、小さい順に k 番目を求める。左の子の重みの合計を上の累積和から求める。

```cpp
auto weighted_kth = [&](auto v, long long k){
    assert(0 <= k && k < s[v.d][v.r] - s[v.d][v.l]);
    return v.descend([&](auto left, auto){
        long long sum = s[left.d][left.r] - s[left.d][left.l];
        if(k < sum) return 0;
        k -= sum;
        return 1;
    });
};
assert(weighted_kth(t, 6) == 2);
assert(weighted_kth(t, 7) == 5);
```

### 値の変更

```cpp
vector<pair<int,int>> updates = {{1, 6}, {1, 0}};
offline_wavelet_matrix<3> dyn(a, updates);
assert(dyn.get(1) == 2);
dyn.set(1, 6);
auto q = dyn.range(0, 3);
assert(q.kth(2) == 6);
```

### 値の変更に合わせて重みを移す

この例のみ ACL の `#include <atcoder/fenwicktree>` を先頭に追加する。無効な候補の重みは 0 とする。

```cpp
vector<atcoder::fenwick_tree<long long>> fw(4);
dyn.for_each_layer([&](int d, const vector<int>& order){
    fw[d] = atcoder::fenwick_tree<long long>(order.size());
    for(int j=0; j<(int)order.size(); ++j)
        if(order[j] >= 0) fw[d].add(j, w[order[j]]);
});
int p = 1;
dyn.set(p, 0, [&](int d, int j, bool on){
    fw[d].add(j, on ? w[p] : -w[p]);
});
long long total = 0;
dyn.range(0, 3).visit(2, 6, [&](int d, int l, int r){
    total += fw[d].sum(l,r);
}); // 3+4 = 7
```
