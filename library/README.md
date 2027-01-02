# ライブラリ・リファレンス

| 分野 | リファレンス | 用途 | コード |
| --- | --- | --- | --- |
| 数学 | [Montgomery Modint](../docs/montgomery_modint.md) | 奇数を法とする四則演算と累乗 | [実装](math/montgomery_modint.cpp) · [テスト](../test/montgomery_modint.cpp) |
| 数学 | [数論変換（NTT）](../docs/number_theoretic_transform.md) | 法 998244353 の畳み込みと順逆変換 | [実装](math/number_theoretic_transform.cpp) · [テスト](../test/number_theoretic_transform.cpp) |
| 数学 | [形式的冪級数（FPS）](../docs/formal_power_series.md) | 逆数、対数、指数、累乗、多項式除算、Taylor Shift、多点評価・補間 | [実装](math/formal_power_series.cpp) · [テスト](../test/formal_power_series.cpp) |
| 数学 | [Berlekamp–Massey 法](../docs/berlekamp_massey.md) | 最短の線形漸化式の復元、第 k 項の推定（BMBM） | [実装](math/berlekamp_massey.cpp) · [テスト](../test/berlekamp_massey.cpp) |
| 数学 | [Bostan–Mori 法](../docs/bostan_mori.md) | 有理式の第 k 係数、線形漸化式の第 k 項 | [実装](math/bostan_mori.cpp) · [テスト](../test/bostan_mori.cpp) |
| 数学 | [行列積](../docs/matrix_mul.md) | 長方形行列の積 | [実装](math/matrix_mul.cpp) · [テスト](../test/matrix_mul.cpp) |
| 数学 | [組合せと順列](../docs/combination.md) | 階乗と逆階乗を前計算して組合せ・順列を取得 | [実装](math/combination.cpp) · [テスト](../test/combination.cpp) |
| 数学 | [Stern–Brocot 木](../docs/stern_brocot_tree.md) | 正の有理数の経路・祖先・最近共通祖先 | [実装](math/stern_brocot_tree.cpp) · [テスト](../test/stern_brocot_tree.cpp) |
| 数学 | [法 2^61−1 の演算](../docs/mod_2_61_minus_1.md) | 64 ビット整数の剰余と積 | [実装](math/mod_2_61_minus_1.cpp) · [テスト](../test/mod_2_61_minus_1.cpp) |
| 数学 | [素数表](../docs/prime_sieve.md) | 素数列挙と範囲内の素数判定 | [実装](math/prime_sieve.cpp) · [テスト](../test/prime_sieve.cpp) |
| 幾何 | [偏角ソート](../docs/argument_sort.md) | 整数座標の点を中心まわりの偏角順に並べる | [実装](geometry/argument_sort.cpp) · [テスト](../test/argument_sort.cpp) |
| 幾何 | [有向角](../docs/directed_angle.md) | 整数座標の 2 方向がなす反時計回りの角度 | [実装](geometry/directed_angle.cpp) · [テスト](../test/directed_angle.cpp) |
| データ構造 | [Binary Indexed Tree](../docs/binary_indexed_tree.md) | 線形構築、一点加算、区間和、累積和の下限探索 | [実装](data_structure/binary_indexed_tree.cpp) · [テスト](../test/binary_indexed_tree.cpp) |
| データ構造 | [区間加算 Binary Indexed Tree](../docs/range_add_binary_indexed_tree.md) | 線形構築、区間加算、区間和 | [実装](data_structure/range_add_binary_indexed_tree.cpp) · [テスト](../test/range_add_binary_indexed_tree.cpp) |
| データ構造 | [Sparse Table](../docs/sparse_table.md) | 静的な区間最小値などを定数時間で取得 | [実装](data_structure/sparse_table.cpp) · [テスト](../test/sparse_table.cpp) |
| データ構造 | [2 次元 Sparse Table](../docs/sparse_table_2d.md) | 静的な長方形の最小値などを定数時間で取得 | [実装](data_structure/sparse_table_2d.cpp) · [テスト](../test/sparse_table_2d.cpp) |
| データ構造 | [Undoable Union-Find](../docs/undoable_union_find.md) | 成分の併合・集約値の更新と巻き戻し | [実装](data_structure/undoable_union_find.cpp) · [テスト](../test/undoable_union_find.cpp) |
| データ構造 | [Wavelet Matrix](../docs/wavelet_matrix.md) | 区間の k 番目・頻度・XOR 順の検索、事前登録した値への更新 | [実装](data_structure/wavelet_matrix.cpp) · [テスト](../test/wavelet_matrix.cpp) |
| データ構造 | [SWAG](../docs/swag.md) | キュー全体の順序付き集約 | [実装](data_structure/swag.cpp) · [テスト](../test/swag.cpp) |
| データ構造 | [Binary Trie](../docs/binary_trie.md) | 多重集合の追加・削除と XOR 順の選択 | [実装](data_structure/binary_trie.cpp) · [テスト](../test/binary_trie.cpp) |
| データ構造 | [Union-Find](../docs/union_find.md) | 連結成分数と併合の成否を管理 | [実装](data_structure/union_find.cpp) · [テスト](../test/union_find.cpp) |
| データ構造 | [成分集約付き Union-Find](../docs/union_find_monoid.md) | 成分の併合と値の合成 | [実装](data_structure/union_find_monoid.cpp) · [テスト](../test/union_find_monoid.cpp) |
| アルゴリズム | [Mo のアルゴリズム](../docs/mo.md) | 静的区間クエリを端点の追加・削除で処理 | [実装](algorithm/mo.cpp) · [テスト](../test/mo.cpp) |
| 文字列 | [F₂ 上の Rolling Hash](../docs/rolling_hash_f2.md) | 区間のハッシュと要素ごとの XOR の合成 | [実装](string/rolling_hash_f2.cpp) · [テスト](../test/rolling_hash_f2.cpp) |
| グラフ | [隣接リスト](../docs/graph.md) | 重み付きの有向辺・無向辺の追加と辺番号の自動付与 | [実装](graph/graph.cpp) · [テスト](../test/graph.cpp) |
| グラフ | [Dijkstra 法](../docs/dijkstra.md) | 非負重みの単一始点最短路と経路・辺番号の復元 | [実装](graph/dijkstra.cpp) · [テスト](../test/dijkstra.cpp) |
| グラフ | [最大流](../docs/max_flow.md) | Dinic 法、FIFO Push–Relabel 法と自動切り替えによる最大流と最小カット | [実装](graph/max_flow.cpp) · [テスト](../test/max_flow.cpp) |
| グラフ | [下限制約付きフロー](../docs/lower_bound_flow.md) | 需要・供給を満たす実行可能流と追加の最大流 | [実装](graph/lower_bound_flow.cpp) · [テスト](../test/lower_bound_flow.cpp) |
| グラフ | [最小費用循環流](../docs/min_cost_circulation.md) | 上限付き最小費用最大流、下限・負費用・需要と供給に対応 | [実装](graph/min_cost_circulation.cpp) · [テスト](../test/min_cost_circulation.cpp) |
| グラフ | [全最小カットの構造](../docs/min_cut_structure.md) | 固定頂点、一意性、始点側に入る条件の依存関係 | [実装](graph/min_cut_structure.cpp) · [テスト](../test/min_cut_structure.cpp) |
| グラフ | [Pseudoflow](../docs/pseudoflow.md) | 流量を復元せず最小カット値と始点側の頂点集合を取得 | [実装](graph/pseudoflow.cpp) · [テスト](../test/pseudoflow.cpp) |
| グラフ | [Gomory–Hu Tree](../docs/gomory_hu_tree.md) | 無向グラフの全頂点対の最小カットを木で表現 | [実装](graph/gomory_hu_tree.cpp) · [テスト](../test/gomory_hu_tree.cpp) |
| グラフ | [Project Selection](../docs/project_selection.md) | 依存関係・一括報酬・共通費用を含む案件選択 | [実装](graph/project_selection.cpp) · [テスト](../test/project_selection.cpp) |
| グラフ | [Monge コスト最小化](../docs/monge_minimizer.md) | 多値変数の単項・二項コストの最小化と解の復元 | [実装](graph/monge_minimizer.cpp) · [テスト](../test/monge_minimizer.cpp) |
| グラフ | [二部グラフの最小頂点被覆](../docs/bipartite_min_cover.md) | 重み付き最小頂点被覆の復元 | [実装](graph/bipartite_min_cover.cpp) · [テスト](../test/bipartite_min_cover.cpp) |
| グラフ | [オフライン動的連結性](../docs/offline_dynamic_connectivity.md) | 無向辺の追加・削除と連結成分の集約 | [実装](graph/offline_dynamic_connectivity.cpp) · [テスト](../test/offline_dynamic_connectivity.cpp) |
| グラフ | [トポロジカルソート](../docs/topological_sort.md) | 有向グラフの順序付けと閉路判定 | [実装](graph/topological_sort.cpp) · [テスト](../test/topological_sort.cpp) |
| 木 | [重心分解](../docs/centroid_decomposition.md) | 分解木の親と、重心からの距離を枝ごとに取得 | [実装](tree/centroid_decomposition.cpp) · [テスト](../test/centroid_decomposition.cpp) |
| 木 | [木の直径](../docs/tree_diameter.md) | 重み付き・重みなしの木で直径とパスを取得 | [実装](tree/tree_diameter.cpp) · [テスト](../test/tree_diameter.cpp) |
| 木 | [Cartesian Tree](../docs/cartesian_tree.md) | 区間の最小値で左右に分割した木の構築 | [実装](tree/cartesian_tree.cpp) · [テスト](../test/cartesian_tree.cpp) |
| 木 | [全方位木 DP](../docs/rerooting.md) | 隣接順を保つ全方位木 DP、辺番号と頂点の処理を分離可能 | [実装](tree/rerooting.cpp) · [テスト](../test/rerooting.cpp) |
| 木 | [Euler Tour](../docs/euler_tour.md) | 一点更新、経路和、部分木和、入退場時刻 | [実装](tree/euler_tour.cpp) · [テスト](../test/euler_tour.cpp) |
| 木 | [Heavy-Light Decomposition](../docs/heavy_light_decomposition.md) | 一点更新、向きのある経路積、部分木積、経路の区間分解 | [実装](tree/heavy_light_decomposition.cpp) · [テスト](../test/heavy_light_decomposition.cpp) |
| 木 | [Lowest Common Ancestor](../docs/lowest_common_ancestor.md) | 最近共通祖先、距離、指定段数の祖先 | [実装](tree/lowest_common_ancestor.cpp) · [テスト](../test/lowest_common_ancestor.cpp) |

## Library Checker

| 対象 | 検証コード |
| --- | --- |
| NTT の畳み込み | [Convolution Mod](../verify/yosupo/convolution_mod.cpp) |
| 重心分解 | [Frequency Table of Tree Distance](../verify/yosupo/frequency_table_of_tree_distance.cpp) |
| 木の直径 | [Tree Diameter](../verify/yosupo/tree_diameter.cpp) |
| Dijkstra 法 | [Shortest Path](../verify/yosupo/shortest_path.cpp) |
| 多項式除算 | [Division Of Polynomials](../verify/yosupo/division_of_polynomials.cpp) |
| FPS の指数 | [Exp Of Formal Power Series](../verify/yosupo/exp_of_formal_power_series.cpp) |
| FPS の逆数 | [Inv Of Formal Power Series](../verify/yosupo/inv_of_formal_power_series.cpp) |
| FPS の対数 | [Log Of Formal Power Series](../verify/yosupo/log_of_formal_power_series.cpp) |
| 多点評価 | [Multipoint Evaluation](../verify/yosupo/multipoint_evaluation.cpp) |
| 任意点の多項式補間 | [Polynomial Interpolation](../verify/yosupo/polynomial_interpolation.cpp) |
| 多項式の平行移動 | [Polynomial Taylor Shift](../verify/yosupo/polynomial_taylor_shift.cpp) |
| 最短の線形漸化式 | [Find Linear Recurrence](../verify/yosupo/find_linear_recurrence.cpp) |
| FPS の累乗 | [Pow Of Formal Power Series](../verify/yosupo/pow_of_formal_power_series.cpp) |
| 線形漸化式の第 k 項 | [Kth Term of Linearly Recurrent Sequence](../verify/yosupo/kth_term_of_linearly_recurrent_sequence.cpp) |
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
| 最小費用循環流 | [Minimum Cost b-flow](../verify/yosupo/min_cost_b_flow.cpp) |
