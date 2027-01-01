# Binary Trie

[一覧](../library/README.md) · [実装](../library/data_structure/binary_trie.cpp) · [テスト](../test/binary_trie.cpp)

非負整数の多重集合を管理し、各要素に同じ値を XOR したときの最小値や順位に対応する。問い合わせごとにマスクを変えられる。

```cpp
binary_trie t(4);
t.add(2, 2);
t.add(7);
assert(t.xor_min(6) == 1 && t.kth(1, 6) == 4);
auto removed = t.erase(2, 3);
assert(removed == 2 && t.size() == 1);
```

## 構築と個数

```cpp
explicit binary_trie(int bits = 30);
long long size() const;
long long count(uint64_t x) const;
```

空の多重集合を作る。ビット幅 $B$ は 1 以上 64 以下。値とマスクは $[0,2^B)$ 。
`size` は重複込みの要素数、`count` は $x$ の個数を返す。構築と `size` は $O(1)$ 、`count` は $O(B)$ 時間。

## 更新

```cpp
void add(uint64_t x, long long n = 1);
long long erase(uint64_t x, long long n = 1);
```

`add` は $x$ の個数に $n$ を加える。更新後の個数は非負で、全要素数が `long long` に収まること。
`erase` は $n \ge 0$ 個まで削除して実際の削除数を返す。各償却 $O(B)$ 時間。
削除後も節点を再利用できるよう保持する。今までに追加した異なる値の数を $D$ として領域は $O(1+BD)$ 。番兵と根を含む節点数は `int` に収める。

## XOR 順の検索

```cpp
uint64_t kth(long long k, uint64_t mask = 0) const;
uint64_t xor_min(uint64_t x) const;
```

`kth` は各要素に `mask` を XOR した後の値を昇順に並べたときの 0 始まり第 $k$ 要素を返す。$0 \le k <$ `size()` 。
`xor_min(x)` は空でないときの `kth(0, x)` と同じ。各 $O(B)$ 時間。
