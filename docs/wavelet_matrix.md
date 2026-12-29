# Wavelet Matrix

[一覧](../library/README.md) · [実装](../library/wavelet_matrix.cpp) · [テスト](../test/wavelet_matrix.cpp)

整数列の任意の区間を Binary Trie として扱う。値が固定なら `wavelet_matrix`、各位置の変更先を事前に列挙できるなら `offline_wavelet_matrix` を使う。

## 最小例

リポジトリのルートを include パスに追加する。

```cpp
#include <bits/stdc++.h>
using namespace std;
#include "library/wavelet_matrix.cpp"

int main(){
    vector<int> a = {5, 2, 5, 1};
    wavelet_matrix<3> wm(a);
    cout << wm.range(0, 3).kth(0) << '\n';  // 2
}
```

## 構築

| 宣言 | 内容 |
| --- | --- |
| `wavelet_matrix<B> wm(a)` | 長さ N の整数列から構築 |
| `offline_wavelet_matrix<B> wm(a, updates)` | 初期値と変更候補の組 `(位置, 値)` から構築。重複可、順序は任意 |

キーは非負の B bit 整数（1 ≤ B ≤ 64、既定 30）。座標圧縮すると元の値の XOR 順は保存されない。
添字は 0 始まり。空列と空区間も扱える。

## 区間クエリ

`auto t = wm.range(l, r)` で `[l, r)` の view を取得する（0 ≤ l ≤ r ≤ N）。
`mask` の既定値は 0。比較する値を `y = a[i] ^ mask` とする。

| 操作 | 戻り値・動作 |
| --- | --- |
| `t.size()` | 有効な要素数 |
| `t.count(x)` | 値が x の要素数 |
| `t.kth(k, mask)` | y の昇順で 0 始まりの k 番目の y。空区間では呼べない |
| `t.count_less(x, mask)` | y < x の要素数 |
| `t.freq(lo, hi, mask)` | lo ≤ y < hi の要素数 |
| `t.visit(lo, hi, f, mask)` | lo ≤ y < hi の部分木ごとに `f(d, l, r)` を呼ぶ |
| `t.child(b)` | 次のビットが b の子。残りビット数が正で b は 0 または 1 |
| `t.descend(f)` | 各段で `f(left, right)` が選んだビットを連結し、値を返す |

個数は `long long`、値・値域の端点・マスクは `unsigned long long`。値域は lo ≤ hi とする。
以下の例は順に同じスコープで使う。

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

各 view は残りビット数 d と段内の半開区間 [l,r) を持つ。
`child(0)` と `child(1)` で次のビットを指定できる。子の値は残りの下位ビットのみ。
`size()` は有効要素数。`kth(k,mask)` は XOR 後の値を返す。k は 0 以上 size() 未満。
view は本体を参照するので本体の生存中に使う。
更新版では取得済みの view にも変更が反映される。

## descend で探索する

非空の view から始める。左右の子を受け取り、有効な要素がある側を選ぶ。左なら 0、右なら 1 を返す。
コールバックは上位ビットから順に `t.d` 回呼ばれる。途中の部分木から始めた場合、戻り値は残りの下位ビットのみ。葉からなら 0 を返す。

### Range kth largest

大きい順に 0 始まりで k 番目を求めるだけなら `t.kth(t.size()-1-k)` でよい。
同じ探索を自分で書くときは、大きい値が集まる右の子から数える。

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

## 段ごとにデータを載せる

同じ上位ビットを持つ要素は各段で連続し、その中では元の添字順を保つ。
段 B が元の順序、段 0 が葉。`for_each_layer` の order[j] はその段の j 番目の元添字。
order の参照はコールバック内でのみ有効。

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

`visit(lo,hi,f,mask=0)` は lo ≤ (a[i] XOR mask) < hi を満たす部分木を重複なく列挙する。
各部分木の中は添字順だが、複数の部分木をつないでも全体の添字順にはならない。
和・最小値など、部分木を任意の順で合成できる集計に向く。

### 重み付き kth

非負整数の重みを出現回数とみなし、小さい順に 0 始まりで k 番目を求める。
上で構築した累積和 `s` から左の子の重みを引く。この例では 2 が 7 個、5 が 7 個ある。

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

## 更新

| 操作 | 動作 |
| --- | --- |
| `wm.for_each_layer(f)` | 段 B から 0 まで `f(d, order)` を呼ぶ |
| `wm.for_each_point(p, f)` | 元の位置 p に対応する各段の位置 j で `f(d, j)` を呼ぶ |
| `dyn.get(p)` | 位置 p の現在値を返す（更新版のみ） |
| `dyn.set(p, x)` | 位置 p を初期値または登録済みの候補 x に変更（更新版のみ） |
| `dyn.set(p, x, f)` | 各段の旧位置と新位置で `f(d, j, on)` を呼ぶ。同じ値への更新では呼ばない |

重みだけを変更するなら静的版の各段に BIT やセグ木を置き、
`wm.for_each_point(p, f)` で各段の f(d,j) を呼んで更新する。

キーも変更する場合は各位置で取り得る値を事前に登録する。順序は任意で、初期値にはいつでも戻せる。
各候補を別の要素として並べ、現在の値だけを有効にする。未登録の値には変更できない。

```cpp
vector<pair<int,int>> updates = {{1, 6}, {1, 0}};
offline_wavelet_matrix<3> dyn(a, updates);
dyn.set(1, 6);
auto q = dyn.range(0, 3);
assert(q.kth(2) == 6);
```

追加データを併用する場合、order[j] が -1 の場所は無効なので単位元を置く。
下の例では重みの管理に ACL の Fenwick Tree を使う。この例だけファイルの先頭で `#include <atcoder/fenwicktree>` を追加する。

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

## 計算量

初期値を含む候補の延べ数を M、L = 1 + log₂(M+1) とする。コールバックの実行時間は除く。

| 操作 | 静的版 | 更新版 |
| --- | --- | --- |
| 構築 | O(BN) | O(ML + BM) |
| `range`、`child` | O(1) | O(1) |
| `descend` | O(B) | O(B + L) |
| `size`、`count` | O(1)、O(B) | O(L)、O(B + L) |
| `kth`、`count_less`、`freq`、`visit` | O(B) | O(BL) |
| `for_each_layer`、`for_each_point` | O(BN)、O(B) | O(BM)、O(B) |
| `get`、`set` | — | O(1)、O(BL) |

- 各段のビット列は 64 個ずつまとめて管理する。更新版では有効フラグの集計に Fenwick Tree を使う。
- `visit` は O(B) 個の区間を返す。
- 更新版の `descend` で毎段 `size()` を呼ぶと、合計 O(BL)。
- 64 bit で上端 2^64 は表現できない。全域は view 自体を使い、上端のない個数は size() から count_less を引く。
