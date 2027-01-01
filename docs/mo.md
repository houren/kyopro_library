# Mo のアルゴリズム

[一覧](../library/README.md) · [実装](../library/algorithm/mo.cpp) · [テスト](../test/mo.cpp)

静的な配列に対し、区間内の異なる値の数など、区間同士を併合しにくい量を端点の更新で求める。

```cpp
vector<int> a{2, 1, 2}, freq(3), ans(2);
mo m(a.size());
m.add(0, 3);
m.add(1, 1);
int distinct = 0;
m.build([&](int i) { distinct += ++freq[a[i]] == 1; },
        [&](int i) { distinct -= --freq[a[i]] == 0; },
        [&](int id) { ans[id] = distinct; });
assert(ans[0] == 2 && ans[1] == 0);
```

## 構築と登録

```cpp
explicit mo(int n);
int add(int l, int r);
```

長さ $n$ で初期化し、区間 $[l,r)$ を登録する。戻り値は 0 始まりの登録番号。空区間と重複を許す。
$0 \le l \le r \le n$ で、長さと登録数 $q$ は `int` に収まること。構築は $O(1)$ 、登録は償却 $O(1)$ 。

## 一括処理

```cpp
template<class AL, class AR, class EL, class ER, class Out>
void build(AL&& al, AR&& ar, EL&& el, ER&& er, Out&& out) const;
template<class Add, class Erase, class Out>
void build(Add&& insert, Erase&& erase, Out&& out) const;
```

毎回 $[0,0)$ から始める。`al(i), ar(i)` は左端・右端への添字 $i$ の追加、`el(i), er(i)` は左端・右端からの削除を行う。左右で同じ操作なら下の形式を使える。各区間に到達すると `out(id)` を一度呼ぶ。呼び出し順は登録順とは限らず、最後の区間の状態で終了する。再実行前には集計状態を空に戻す。

処理中は登録を変更しない。各操作を定数時間として $q>0$ なら時間 $O(q\log(q+1)+n\sqrt q)$ 、追加領域 $O(q)$ 。未登録なら何も呼ばず $O(1)$ 。
