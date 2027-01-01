# 木の直径

[一覧](../library/README.md) · [実装](../library/tree/tree_diameter.cpp) · [テスト](../test/tree_diameter.cpp) · [Tree Diameter](../verify/yosupo/tree_diameter.cpp)

```cpp
vector<vector<int>> g{{1}, {0, 2, 3}, {1}, {1}};
auto [len, path] = tree_diameter(g);
assert(len == 2 && path.size() == 3);
```

```cpp
pair<int, vector<int>> tree_diameter(const vector<vector<int>>& g);
template<class T>
pair<T, vector<int>> tree_diameter(const vector<vector<pair<int, T>>>& g);
```

木の最遠 2 点間の距離と、両端を含むパスの頂点列を返す。最遠対が複数あれば任意の 1 つを返す。直径が 0 なら 1 頂点だけのパスを許す。

頂点数は $1\le n\le\mathrm{INT\_MAX}$ 、頂点番号は $[0,n)$ 。無向木の各辺を両方向に 1 回ずつ登録する。重みなしは各辺の長さを 1 とする。重み付きは隣接リストの要素を `{行き先, 重み}` とし、重みは非負、距離は `T` に収まること。

頂点 0 から最遠の頂点を探し、そこからもう一度木を走査する。非再帰で時間・領域ともに $O(n)$ 。
