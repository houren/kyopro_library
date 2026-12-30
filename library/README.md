# ライブラリ・リファレンス

| 分野 | リファレンス | 用途 | コード |
| --- | --- | --- | --- |
| 幾何 | [偏角ソート](../docs/argument_sort.md) | 整数座標の点を中心まわりの偏角順に並べる | [実装](geometry/argument_sort.cpp) · [テスト](../test/argument_sort.cpp) |
| データ構造 | [Binary Indexed Tree](../docs/binary_indexed_tree.md) | 線形構築、一点加算、区間和、累積和の下限探索 | [実装](data_structure/binary_indexed_tree.cpp) · [テスト](../test/binary_indexed_tree.cpp) |
| データ構造 | [区間加算 Binary Indexed Tree](../docs/range_add_binary_indexed_tree.md) | 線形構築、区間加算、区間和 | [実装](data_structure/range_add_binary_indexed_tree.cpp) · [テスト](../test/range_add_binary_indexed_tree.cpp) |
| データ構造 | [Sparse Table](../docs/sparse_table.md) | 静的な区間最小値などを定数時間で取得 | [実装](data_structure/sparse_table.cpp) · [テスト](../test/sparse_table.cpp) |
| データ構造 | [Wavelet Matrix](../docs/wavelet_matrix.md) | 区間の k 番目・頻度・XOR 順の検索、事前登録した値への更新 | [実装](data_structure/wavelet_matrix.cpp) · [テスト](../test/wavelet_matrix.cpp) |
| 木 | [Euler Tour](../docs/euler_tour.md) | 一点更新、経路和、部分木和、入退場時刻 | [実装](tree/euler_tour.cpp) · [テスト](../test/euler_tour.cpp) |
| 木 | [Heavy-Light Decomposition](../docs/heavy_light_decomposition.md) | 一点更新、向きのある経路積、部分木積、経路の区間分解 | [実装](tree/heavy_light_decomposition.cpp) · [テスト](../test/heavy_light_decomposition.cpp) |
| 木 | [Lowest Common Ancestor](../docs/lowest_common_ancestor.md) | 最近共通祖先、距離、指定段数の祖先 | [実装](tree/lowest_common_ancestor.cpp) · [テスト](../test/lowest_common_ancestor.cpp) |

## Library Checker

| 対象 | 検証コード |
| --- | --- |
| 偏角ソート | [Sort Points by Argument](../verify/yosupo/sort_points_by_argument.cpp) |
| BIT の一点加算と区間和 | [Point Add Range Sum](../verify/yosupo/point_add_range_sum.cpp) |
| BIT の累積和の下限探索 | [Predecessor Problem](../verify/yosupo/predecessor_problem.cpp) |
| 区間の k 番目 | [Range Kth Smallest](../verify/yosupo/range_kth_smallest.cpp) |
| 区間の頻度 | [Static Range Frequency](../verify/yosupo/static_range_frequency.cpp) |
| 一点更新と区間の頻度 | [Point Set Range Frequency](../verify/yosupo/point_set_range_frequency.cpp) |
| 区間の異なる値の個数 | [Static Range Count Distinct](../verify/yosupo/static_range_count_distinct.cpp) |
| 各段の累積和と矩形和 | [Rectangle Sum](../verify/yosupo/rectangle_sum.cpp) |
| Sparse Table の区間最小値 | [Static RMQ](../verify/yosupo/staticrmq.cpp) |
| Euler Tour と BIT による部分木和 | [Vertex Add Subtree Sum](../verify/yosupo/vertex_add_subtree_sum.cpp) |
| Euler Tour の経路和 | [Vertex Add Path Sum](../verify/yosupo/vertex_add_path_sum.cpp) |
| HLD の経路順の関数合成 | [Vertex Set Path Composite](../verify/yosupo/vertex_set_path_composite.cpp) |
| 最近共通祖先 | [Lowest Common Ancestor](../verify/yosupo/lca.cpp) |
