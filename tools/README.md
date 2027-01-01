# ツール

Python 3.9 以上を使用。以下のコマンドはリポジトリのルートで実行する。

## 提出用に展開する

`main.cpp` に `#include "library/geometry/argument_sort.cpp"` と書き、次を実行する。

```sh
python3 tools/expand.py main.cpp -o combined.cpp
```

自作ライブラリを依存先まで一度ずつ展開し、標準ヘッダと ACL の include は残す。
自作の include は条件分岐の外に、1 行ずつ書く。

- `-o` を省くと標準出力に書き出す。
- `--no-repo-link` でリポジトリ URL のコメントを省く。

## 検証する

`test/*.cpp` を通常版と展開版の両方でコンパイルして実行する。既定は `g++ -std=c++23`。コンパイラは環境変数 `CXX` で変更できる。

```sh
python3 tools/verify.py             # 全テスト
python3 tools/verify.py wavelet     # ファイル名に wavelet を含むテスト
python3 tools/verify.py --sanitize  # CI と同じ未定義動作検査付き
python3 tools/verify.py --staged    # ステージ済みの内容を検証
```

## 最大流・最小カットの計測

[ベンチマークの使い方と入力一覧](bench_flow.md)

```sh
python3 tools/bench_flow.py --cases anti_dinic anti_fifo tributaries
python3 tools/test_bench_flow.py
```

## Library Checker で検証する

Linux / WSL で Git、GCC、Python の仮想環境を使う。初回は次を実行する。

```sh
python3 -m venv .venv
. .venv/bin/activate
python -m pip install -r verify/requirements.txt
sh tools/verify_external.sh
```

次回からは仮想環境を有効にして `sh tools/verify_external.sh` を実行する。
competitive-verifier が GitHub から公式問題リポジトリを取得・更新し、テストデータを生成して公式チェッカーで判定する。
検証結果を `.competitive-verifier/result.json` に保存し、解答・依存ファイル・テストデータのハッシュが一致する成功済みの検証を省く。
取得済みのデータだけで検証する場合は `sh tools/verify_external.sh --no-download` を使う。

問題を追加するときは `verify/yosupo/<問題名>.cpp` の先頭に次の形式で URL を書き、解答を実装する。

```cpp
// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/range_kth_smallest
```

検出対象は Git 管理下のファイル。新規ファイルは `git add -N verify/yosupo/<問題名>.cpp` で検出対象にできる。
[一覧](../library/README.md) に検証コードへのリンクを追加する。
GitHub Actions では外部検証を 2 並列で実行し、各ジョブのサマリーに結果を表示する。

## 最小費用流を比較する

指定流量を送る費用を ACL の `mcf_graph` と [Cost Scaling の試作](bench_mcf.cpp) で比較する。`scaling` は FIFO 順の局所更新、`global` は同じ処理に Global Relabel を加えたもの。`--acl` は `atcoder/` の親ディレクトリを指定する。

```sh
python3 tools/bench_mcf.py --acl .. --repeat 3
python3 tools/bench_mcf.py --cases small_flow sparse --seed 42
python3 tools/bench_mcf.py --cases sparse_100 sparse_250 sparse_500 sparse_1000 sparse_2500
```

GCC の C++23、`-O2`、容量・費用は `long long`。既定のシードは 5489。各試行で実行順を入れ替え、構築から費用取得までの中央値と最小・最大値をミリ秒で出す。入力生成、検証、入出力を除く。各プロセスの制限は 60 秒。

| ケース | 入力 |
| --- | --- |
| `small_flow` / `sparse` | 左右各 1 万頂点、各左頂点から 10 辺の同じ二部グラフで 10 組 / 1 万組を選ぶ |
| `sparse_100` など | 同じ二部グラフで末尾に指定した組数を選ぶ。上記コマンドの 5 通りを追加指定できる |
| `dense` | 左右各 1,000 頂点の完全二部グラフで完全マッチングを求める |
| `transport` | 各供給地と各需要地の量が 1,000 の輸送問題。輸送路にも容量制約がある |
| `random` / `bulk` | 1 万頂点の有向グラフに 100 本の経路を確保し、全容量と要求量を 1 倍 / 100 万倍にする |
| `grid` | 200 × 200 格子の左端から右端に単位容量で 200 流す |

試作は実行可能な入力専用。非負の整数費用を使い、自己ループは生成しない。費用を頂点数 $n$ に対して $n+1$ 倍し、許容誤差を毎回 4 で割って切り上げ、1 まで下げる。最後に全残余辺の被約費用が $-1$ 以上であれば、単純閉路の費用は $-n$ 以上かつ $n+1$ の倍数なので負閉路はない。これに加え、容量制約、流量収支、費用の再計算、両方式の費用一致を検査する。計測前に小規模 1,000 件を全探索と照合する。

### Global Relabel

各フェーズで局所的な価格更新が $n$ 回に達すると、次の余剰頂点を処理する前に不足頂点を起点とする逆向きの多点最短路を求める。流量と FIFO の順序は変えない。遠くの不足頂点まで繰り返し局所更新する負担を減らせる一方、毎回の探索に時間がかかる。

残余辺 $u \to v$ の被約費用を $r=c+p(u)-p(v)$ とする。辺長は $r<0$ なら 0、それ以外は $\lfloor r/\varepsilon\rfloor+1$ とする。これは $p(v)$ を固定したとき、辺を使えるようにするために $p(u)$ を何回 $\varepsilon$ ずつ下げる必要があるかを表す。

全余剰頂点が確定した距離と $n$ の小さい方で距離を打ち切り、未到達点にも打ち切り値を使う。得られた距離 $d$ に対し $p(u)$ を $\varepsilon d(u)$ だけ下げる。打ち切り後も $d(u)-d(v)$ は辺長以下なので、更新後の被約費用は $-\varepsilon$ 以上に保たれる。整数距離をバケットに入れるため、1 回の更新は $O(n+m)$ 時間。参考は [Király・Kovács の Global Update の説明](https://arxiv.org/pdf/1207.6381#page=22)。

## pre-commit を有効にする

```sh
git config --local core.hooksPath .githooks
```

ライブラリ、テスト、ツール、フック、CI の変更を含むコミット前に `--staged` で検証する。
既存のフックを使っている場合は、上の設定を変更せずにそのフックから `python3 tools/verify.py --staged` を呼び出せる。
