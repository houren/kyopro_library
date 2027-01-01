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

## pre-commit を有効にする

```sh
git config --local core.hooksPath .githooks
```

ライブラリ、テスト、ツール、フック、CI の変更を含むコミット前に `--staged` で検証する。
既存のフックを使っている場合は、上の設定を変更せずにそのフックから `python3 tools/verify.py --staged` を呼び出せる。
