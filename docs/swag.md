# SWAG

[一覧](../library/README.md) · [実装](../library/data_structure/swag.cpp) · [テスト](../test/swag.cpp)

右端に追加し左端から削除する区間の積を維持する。最小値に限らず、逆元のない演算や順序を変えられない演算も扱える。

```cpp
int zero() { return 0; }

void example() {
    swag<int, plus<int>{}, zero> q;
    q.push(2);
    q.push(3);
    q.push(4);
    assert(q.prod() == 9);
    int sum = q.prod(1);
    assert(sum == 7);
}
```

## 構築と状態

```cpp
template<class S, auto op, auto e> struct swag;
swag();
int size() const;
bool empty() const;
void clear();
```

空のキューを作る。`op` は結合的で `e()` は両側単位元を返す。演算とコピーを定数時間とする。
`size` は要素数、`empty` は空かどうかを返す。ここまでは $O(1)$ 時間。
`clear` は全要素を削除し、添字を 0 に戻す。現在の要素数を $n$ として $O(n+1)$ 時間。確保領域は過去の最大要素数に比例する。

## 追加と削除

```cpp
void push(S value);
void pop();
```

末尾に 1 要素を追加、または先頭の 1 要素を削除する。`pop` は空でないときだけ使う。初期化または最後の `clear` 以降の追加回数を `int` に収める。各償却 $O(1)$ 時間。

## 集約

```cpp
S prod() const;
S prod(int l);
```

引数なしでは先頭から末尾まで順に合成した値を $O(1)$ 時間で返す。空なら `e()` 。
引数ありでは追加順の添字が $l$ 未満の要素を削除してから積を返す。最後の `clear` 以降の削除数以上、追加数以下の $l$ を渡す。今回の削除数を $d$ として償却 $O(d+1)$ 時間。
