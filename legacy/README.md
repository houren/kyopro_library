# 過去の実装

再検討用のスニペット集。仕様が曖昧なものや未完成の実装、解答テンプレートに依存するものも含む。
通常の検証・提出用展開の対象外。必要なものから [開発方針](../AGENTS.md) に沿って移行する。

[test/basic.cpp](test/basic.cpp) は旧セグメント木の基本操作のテスト。
このディレクトリで `g++ -std=c++23 -O2 test/basic.cpp -o a.out && ./a.out` で実行できる。

## 主な改名

| 以前のファイルと型 | 現在のファイル | 使用例 |
| --- | --- | --- |
| `BIT.cpp` / `BIT` | [binary_indexed_tree.cpp](../library/data_structure/binary_indexed_tree.cpp) | `binary_indexed_tree<int> fw(n);` |
| `BIT(RAQ).cpp` / `BIT` | [range_add_binary_indexed_tree.cpp](../library/data_structure/range_add_binary_indexed_tree.cpp) | `range_add_binary_indexed_tree<int> fw(n);` |
| `Segtree.cpp` / `segtree` | `segtree.cpp` | `segtree<int, op, e> seg(n);` |
| `unionfind.cpp` / `UnionFind` | [union_find.cpp](../library/data_structure/union_find.cpp) | `union_find uf(n);` |
| `LCA.cpp` / `LCA` | [lowest_common_ancestor.cpp](../library/tree/lowest_common_ancestor.cpp) | `lowest_common_ancestor tree(g);` |
| `euler_tour_tree.cpp` | [euler_tour.cpp](../library/tree/euler_tour.cpp) | `euler_tour tour(g);` |

## 移行時の主な変更

同名の実装とテストは [一覧](../library/README.md) から参照できる。

| 旧ファイル | 移行先と注意点 |
| --- | --- |
| `topo_sort.cpp` | [topological_sort](../docs/topological_sort.md) は閉路を `nullopt` で表す。空グラフの結果は空の順列。 |
| `cartesian_tree.cpp` | [cartesian_tree](../docs/cartesian_tree.md) は比較関数を構築時に渡す。同値では左を優先する。 |
| `hld.cpp` / `euler_segtree.cpp` | [Heavy-Light Decomposition](../docs/heavy_light_decomposition.md) で辺の値を子に持たせ、`edge = true` を指定する。経路更新には `path` を使う。 |
| `rerooting.cpp` | [rerooting](../docs/rerooting.md) は隣接順に合成する。辺を渡る処理に両端の番号を渡せる。 |
| `union_find.cpp` / `union_find_monoid.cpp` | 成分数は `count()` で取得する。[成分集約版](../docs/union_find_monoid.md) の演算は可換とする。 |
| `undoable_union_find.cpp` | [undoable_union_find](../docs/undoable_union_find.md) の `snapshot()` で履歴位置を記録し、`rollback(pos)` で戻す。併合失敗も 1 操作。 |
| `offline_dynamic_connectivity.cpp` | [offline_dynamic_connectivity](../docs/offline_dynamic_connectivity.md) の問い合わせ登録は回答の添字を返す。削除時は辺が存在すること。 |
| `sparse_table_2d.cpp` | [sparse_table_2d](../docs/sparse_table_2d.md) は第 3 テンプレート引数に単位元を返す関数を取る。 |
| `swag.cpp` | [swag](../docs/swag.md) は結合的な演算を扱う。`prod(l)` は従来どおり左端を進める。 |
| `binary_trie.cpp` | [binary_trie](../docs/binary_trie.md) の値は符号なし、個数は `long long` 。`kth` の結果は XOR 後の値。 |
| `max_flow.cpp` / `preflow_push.cpp` | [max_flow](../docs/max_flow.md) は今回追加した流量を返す。辺ごとの累積流量は `get_edge(i)` で取得する。 |
| `mcomb.cpp` | [combination](../docs/combination.md) の型引数で modint、コンストラクタで上限を指定する。 |
| `degree_sort.cpp` | 角度の取得には [directed_angle](../docs/directed_angle.md)、方向の並べ替えには [argument_sort](../docs/argument_sort.md) を使う。 |
| `stern_brocot_tree.cpp` | [stern_brocot_tree](../docs/stern_brocot_tree.md) の経路は根からの移動回数。指定した深さの祖先がなければ `nullopt` 。 |
| `prime_number.cpp` | 素数表は [prime_sieve](../docs/prime_sieve.md) に移行。残った試作コードは未完成で、停止しない処理を含む。 |
| `mod_2_61_minus_1.cpp` | [mod_2_61_minus_1](../docs/mod_2_61_minus_1.md) の `reduce` と `mul` を使う。 |
| `rolling_hash_f2.cpp` | [rolling_hash_f2](../docs/rolling_hash_f2.md) は列ごとに構築し、`prod(l, r)` で区間を指定する。 |

## ACL で扱える操作

以下の旧ファイルは参考用。提出時は対応する ACL のヘッダを読み込む。

| 旧ファイル | ヘッダ | 操作 |
| --- | --- | --- |
| `segtree.cpp` | `<atcoder/segtree>` | `atcoder::segtree<S, op, e>` |
| `lazy_segtree.cpp` | `<atcoder/lazysegtree>` | `atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>` |
| `crt.cpp` | `<atcoder/math>` | `atcoder::crt(r, m)` |
| `floor_sum.cpp` | `<atcoder/math>` | `atcoder::floor_sum(n, m, a, b)` |
| `mpow.cpp` | `<atcoder/math>` | `atcoder::pow_mod(x, y, mod)` |
| `lcp_array.cpp` | `<atcoder/string>` | `atcoder::lcp_array(s, sa)` と `atcoder::z_algorithm(s)` |
| `min_cost_flow.cpp` | `<atcoder/mincostflow>` | 旧版の増加路探索は未実装。`atcoder::mcf_graph<Cap, Cost>` の `flow(s, t, limit)` は流量と費用の組を返す。 |
