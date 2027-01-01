# 有向角

[一覧](../library/README.md) · [実装](../library/geometry/directed_angle.cpp) · [テスト](../test/directed_angle.cpp)

中心から見た 2 点の偏角差を度数法で返す。外積と内積を整数で計算してから角度に変換するため、近い偏角同士の引き算を避けられる。

```cpp
auto a = directed_angle({2, 1}, {1, 0}, 1, 1);
assert(abs(a - 270) < 1e-12L);
```

## 角度の取得

```cpp
long double directed_angle(pair<long long, long long> p, pair<long long, long long> q,
                           long long center_x = 0, long long center_y = 0);
```

中心から `p` への方向を始点に、`q` への方向まで反時計回りに回す角度を $[0,360)$ の近似値で返す。同方向は 0、逆方向は 180。
中心を含む全座標の絶対値は $10^9$ 以下。両点とも中心と異なること。時間・領域は $O(1)$ 。厳密な順序が必要なときは [偏角ソート](argument_sort.md) を使う。
