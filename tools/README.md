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

## pre-commit を有効にする

```sh
git config --local core.hooksPath .githooks
```

ライブラリ、テスト、ツール、フック、CI の変更を含むコミット前に `--staged` で検証する。
既存のフックを使っている場合は、上の設定を変更せずにそのフックから `python3 tools/verify.py --staged` を呼び出せる。
