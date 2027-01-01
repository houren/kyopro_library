# Stern–Brocot 木

[一覧](../library/README.md) · [実装](../library/math/stern_brocot_tree.cpp) · [テスト](../test/stern_brocot_tree.cpp)

根を $1/1$ とする Stern–Brocot 木を扱う。$1/10^{18}$ のように深い頂点も同じ方向の移動をまとめて表せる。

```cpp
using sb = stern_brocot_tree;
auto path = sb::encode(5, 2);
assert(path == sb::path({2, 1}));
assert(sb::decode(path) == sb::fraction(5, 2));
assert(sb::ancestor(2, 5, 2) == sb::fraction(3, 1));
assert(sb::lca(5, 2, 4, 1) == sb::fraction(3, 1));
```

以下は `stern_brocot_tree` の静的メンバ。`fraction` は分子・分母の組 `pair<long long,long long>` 、`path` は `vector<long long>` 。入力の分子と分母は正とし、既約でなくてもよい。返す分数は既約。入力の最大の分子・分母を $M$ とする。

## 経路

```cpp
static path encode(long long a, long long b);
static fraction decode(const path& p);
```

`encode` は $a/b$ への移動回数を右、左、右、左の順で返す。左から始まるときの先頭は 0。根は空。時間・領域は $O(\log(M+1))$ 。
`decode` は移動回数列から分数を復元する。各回数は非負で、結果の分子と分母は `long long` に収まること。時間 $O(1+|p|)$ 。

## 祖先

```cpp
static fraction lca(long long a, long long b, long long c, long long d);
static optional<fraction> ancestor(long long k, long long a, long long b);
```

`lca` は $a/b$ と $c/d$ の最近共通祖先を返す。
`ancestor` は根の深さを 0 として、根から $a/b$ への経路上の深さ $k \ge 0$ の頂点を返す。深さが足りなければ `nullopt` 。各時間・領域は $O(\log(M+1))$ 。
