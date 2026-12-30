# 過去の実装

再検討用のスニペット集。仕様が曖昧なものや未完成の実装、解答テンプレートに依存するものも含む。
通常の検証・提出用展開の対象外。必要なものから [開発方針](../AGENTS.md) に沿って移行する。

[test/basic.cpp](test/basic.cpp) は移行時の参考用に残した基本操作のテスト。
このディレクトリで `g++ -std=c++23 -O2 test/basic.cpp -o a.out && ./a.out` で実行できる。

## 主な改名

| 以前のファイルと型 | 現在のファイル | 使用例 |
| --- | --- | --- |
| `BIT.cpp` / `BIT` | [binary_indexed_tree.cpp](../library/data_structure/binary_indexed_tree.cpp) | `binary_indexed_tree<int> fw(n);` |
| `BIT(RAQ).cpp` / `BIT` | [range_add_binary_indexed_tree.cpp](../library/data_structure/range_add_binary_indexed_tree.cpp) | `range_add_binary_indexed_tree<int> fw(n);` |
| `Segtree.cpp` / `segtree` | `segtree.cpp` | `segtree<int, op, e> seg(n);` |
| `unionfind.cpp` / `UnionFind` | `union_find.cpp` | `union_find uf(n);` |
| `LCA.cpp` / `LCA` | [lowest_common_ancestor.cpp](../library/tree/lowest_common_ancestor.cpp) | `lowest_common_ancestor tree(g);` |
| `euler_tour_tree.cpp` | [euler_tour.cpp](../library/tree/euler_tour.cpp) | `euler_tour tour(g);` |
