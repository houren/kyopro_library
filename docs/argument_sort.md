# 偏角ソート

[一覧](../library/README.md) · [実装](../library/geometry/argument_sort.cpp) · [テスト](../test/argument_sort.cpp)

```cpp
vector<int> argument_sort(const vector<pair<long long, long long>>& points,
                          long long center_x = 0, long long center_y = 0)
```

中心 `(center_x, center_y)` から各点への方向を、正の x 軸を起点として反時計回りに並べ、元の 0 始まりの添字を返す。中心と一致する点は除く。同じ方向の点は入力順を保つ。対象の点がなければ空配列を返す。

外積を整数で比較するため、`atan2` を使う場合に丸めで区別できない方向も正しく並べられる。中心からの座標差は絶対値が $2 \times 10^9$ 以下で、外積は `long long` に収まる。

**制約**

- 点と中心の各座標の絶対値は $10^9$ 以下。
- 点の個数 $N$ は `int` の最大値以下。

**計算量** 時間 $O(N \log N)$ 、追加領域 $O(N)$ 。

## 使用例

```cpp
#include <bits/stdc++.h>
using namespace std;
#include "library/geometry/argument_sort.cpp"

int main(){
    vector<pair<long long, long long>> points = {{1, 0}, {0, -1}, {0, 0}, {0, 1}};
    auto order = argument_sort(points); // {0, 3, 1}
    assert((order == vector<int>{0, 3, 1}));
}
```
