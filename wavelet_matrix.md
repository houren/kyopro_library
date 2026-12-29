# Wavelet Matrix

[library/wavelet_matrix.cpp](library/wavelet_matrix.cpp) を C++23 で使う。
他のスニペットと同様に `#include <bits/stdc++.h>` と `using namespace std;` を前提とする。
キーは非負の B bit 整数 (1 ≤ B ≤ 64、既定 30)。負数を含む大小比較だけなら座標圧縮できる。圧縮すると元の値の XOR 順は保存されない。

## 区間を Binary Trie として扱う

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

重みが非負整数なら、各値を重みの回数だけ並べた列での k 番目も求まる。

```cpp
auto weighted_kth = [&](auto v, long long k){
    assert(0 <= k && k < s[v.d][v.r] - s[v.d][v.l]);
    unsigned long long x = 0;
    while(v.d){
        auto z = v.child(0);
        long long cnt = s[z.d][z.r] - s[z.d][z.l];
        if(k < cnt) v = z;
        else {
            k -= cnt;
            x |= 1ULL << (v.d-1);
            v = v.child(1);
        }
    }
    return x;
};
// weighted_kth(t, 7) == 5
```

## 更新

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

- 静的版は構築 O(BN)、標準クエリ O(B)。
- 更新版は初期値を含む候補の延べ数を M として構築 O(M log M + BM)、更新・標準クエリ O(B log(M+1))。有効フラグは 64 個ずつまとめて Fenwick Tree で管理する。
- visit は O(B) 個の区間を返す。各段の追加データの構築・更新・集計コストは別途かかる。
- 64 bit で上端 2^64 は表現できない。全域は view 自体を使い、上端のない個数は size() から count_less を引く。
