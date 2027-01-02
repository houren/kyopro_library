# 重心分解

[一覧](../library/README.md) · [実装](../library/tree/centroid_decomposition.cpp) · [テスト](../test/centroid_decomposition.cpp) · [全距離の頻度表](../verify/yosupo/frequency_table_of_tree_distance.cpp)

木のパスを数えるときに使う。重心を取り除いて残る各連結成分を「枝」と呼ぶ。今の重心で担当するのは次の 2 種類だけ。

- 重心自身と、どれかの枝の頂点を結ぶパス
- 異なる枝の頂点を結ぶパス

同じ枝の中は、その枝の分解に任せる。各パスは、両端を初めて別の枝に分けるか、片端を取り除く重心でちょうど 1 回数えられる。

## 例　距離がちょうど K の頂点対

```text
0 — 1 — 3 — 4
    |
    2
```

重心 1 の枝は {0}, {2}, {3, 4}。距離 2 のペアは (0, 2), (0, 3), (2, 3), (1, 4) の 4 組。最後の組は重心からの距離が 0 と 2 の組み合わせになる。

```cpp
long long count_pairs(const vector<vector<int>>& g, int k) {
    long long ans = 0;
    centroid_decomposition cd(g, [&](int, auto branches) {
        vector<int> freq{1};  // 距離 0 は重心自身
        for (auto branch : branches) {
            for (auto x : branch) {
                int need = k - x.dist;
                if (0 <= need && need < int(freq.size())) ans += freq[need];
            }
            if (int(freq.size()) <= branch.back().dist) freq.resize(branch.back().dist + 1);
            for (auto x : branch) ++freq[x.dist];
        }
    });
    return ans;
}
```

本番で書き換えるのは主に `visit` の中。今の枝の答えを全て調べてから、その枝の頂点を登録する。1 頂点ずつ調べてすぐ登録すると、同じ枝の 2 点を誤って数える。頻度表を毎回長さ $n$ で初期化すると合計 $O(n^2)$ になるので、上の例は必要な距離までだけ伸ばす。非負の $k$ に対し全体で $O(n\log(n+1))$ 時間。

## 全距離をまとめて求める場合

重心からの距離の頻度列を $A$ 、枝ごとの頻度列を $B_i$ とする。$A[0]=1$ 、$B_i[0]=0$ 。畳み込みを $*$ とすると、距離 $k>0$ の寄与は

$$
\frac{(A*A)[k]-\sum_i(B_i*B_i)[k]}{2}
$$

となる。枝が異なれば 2 点間の距離は重心からの距離の和。枝内の項を引いてから、順序の重複を 2 で割る。各枝の頻度列はその枝の最大距離で打ち切る。

[検証コード](../verify/yosupo/frequency_table_of_tree_distance.cpp) は 998244353 を超える個数も扱う。頻度列の合計を $S$ とし、片方の列のうち $S$ 倍すると法以上になる係数だけを直接かける。残りの畳み込みは各係数が法未満になる。検証問題の $n\le 200000$ では直接処理する係数は 1 列あたり高々 40 個。

## API

```cpp
struct centroid_decomposition {
    struct node { int v, parent, dist; };
    using branch = span<const node>;
    template<class G = vector<vector<int>>> explicit centroid_decomposition(const G& g);
    template<class F, class G = vector<vector<int>>> centroid_decomposition(const G& g, F visit);
    int parent(int v) const;
};
```

`g` は頂点番号 $[0,n)$ の無向木。各辺を両方向に 1 回ずつ含み、 $n$ は `int` に収まること。空なら何もしない。入力を変更せず、再帰を使わない。

`g.size()` で頂点数を取得でき、`for (int u : g[v])` で隣接頂点を列挙できる型を使う。[graph](graph.md) もそのまま渡せる。重み付きでも `dist` は辺数を表す。

- `visit(int c, span<const branch> branches)` を分解木の親から子の順で各頂点に 1 回呼ぶ。単独の頂点では枝は 0 本。各枝は空でなく、距離の昇順。各要素は元の頂点番号、重心に向かう隣の頂点、重心からの辺数を持つ。参照先の有効期間は呼び出し中のみ。
- `parent(v)` は分解木での親の重心を返す。分解木の根は -1。上の `node::parent` は元の木での隣接頂点なので区別する。

重心を外すと各枝の頂点数は元の半分以下になる。構築はコールバック内部の処理を除き $O(n\log(n+1))$ 時間、作業領域 $O(n)$ 。渡す頂点の延べ個数も $O(n\log(n+1))$ 。`parent` は $O(1)$ 時間。
