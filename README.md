# PlatformIO IDE環境でM5Stackの開発をするための最小限の雛形

[M5Unified](https://github.com/m5stack/M5Unified)ベースでM5Stackアプリを開発するための雛形です。

## 始め方

1. `platformio.ini` でビルドターゲット（release/debug）を選ぶ
2. 使いたい機種の `[env:...]` セクションを `platformio.ini` に定義する
3. `src/main.cpp` にコードを書いてビルドする

## ファイル構成

```
├── platformio.ini          # プロジェクト設定（ここを編集する）
├── platformio-m5stack.ini  # 機種別ビルド設定（編集不要）
└── src/
    └── main.cpp            # アプリのコード
```

## 使い方

### 1. ビルドターゲットの設定

`platformio.ini` の `[build-target]` でビルドの種類を指定します。

```ini
[build-target]
extends = release ; リリースビルドの場合はこちらを有効にする
; extends = debug ; デバッグビルドの場合はこちらを有効にする
```

### 2. 環境の定義

`platformio.ini` に `[env:〈任意の名前〉]` セクションを追加し、`extends` に対象機種のセクション名を指定します。

```ini
[env:hello-m5stack-atoms3]
extends = m5stack-atoms3
```

サンプルとして `[env:hello-m5stack-atoms3]` が定義済みです。

#### 機種一覧

**Core シリーズ**

| 機種名             | セクション名       |
| :----------------- | :----------------- |
| M5Stack BASIC(4MB) | m5stack-basic-4MB  |
| M5Stack BASIC(16MB)| m5stack-basic-16MB |
| M5Stack Fire       | m5stack-fire       |
| M5Stack M5GO       | m5stack-m5go       |
| M5Stack CORE2      | m5stack-core2      |
| M5Stack CORES3     | m5stack-cores3     |

**Stick シリーズ**

| 機種名         | セクション名    |
| :------------- | :-------------- |
| M5StickC       | m5stick-c       |
| M5StickC Plus  | m5stick-c-plus  |
| M5StickC Plus2 | m5stick-c-plus2 |
| M5StickS3      | m5stick-s3      |

**ATOM シリーズ**

| 機種名         | セクション名         |
| :------------- | :------------------- |
| M5ATOM Matrix  | m5stack-atom-matrix  |
| M5ATOM Lite    | m5stack-atom-lite    |
| M5ATOM Echo    | m5stack-atom-echo    |
| M5ATOM U       | m5stack-atom-u       |
| M5ATOMS3       | m5stack-atoms3       |
| M5ATOMS3R      | m5stack-atoms3r      |
| M5ATOM EchoS3R | m5stack-atom-echos3r |
| M5ATOMS3 Lite  | m5stack-atoms3-lite  |
| M5ATOMS3 U     | m5stack-atoms3-u     |

**Stamp シリーズ**

| 機種名        | セクション名      |
| :------------ | :---------------- |
| M5StampS3     | m5stack-stamps3   |
| M5StampP4     | m5stack-stampp4   |
| M5Capsule     | m5stack-capsule   |
| M5Dial        | m5stack-dial      |
| M5Cardputer   | m5stack-cardputer |
| M5DinMeter    | m5stack-din-meter |

**Nano シリーズ**

| 機種名   | セクション名   |
| :------- | :------------- |
| M5NanoC6 | m5stack-nanoc6 |
| M5NanoH2 | m5stack-nanoh2 |

**Paper / Ink シリーズ**

| 機種名          | セクション名    |
| :-------------- | :-------------- |
| M5Stack Paper   | m5stack-paper   |
| M5Stack PaperS3 | m5stack-papers3 |
| M5Stack CoreInk | m5stack-coreink |

**その他**

| 機種名                | セクション名          |
| :-------------------- | :-------------------- |
| M5Stack Tab5          | m5stack-tab5          |
| M5Stack Chain DualKey | m5stack-chain-dualkey |

#### `build_flags` / `lib_deps` を追加する場合

`build_flags` や `lib_deps` を追加するときは、`extends` 元の設定を必ず先頭に継承してください。継承しないと元の設定が上書きされます。

```ini
[env:hello-m5stack-atoms3]
extends = m5stack-atoms3
build_flags =
    ${m5stack-atoms3.build_flags} ; これがないと元の設定が上書きされる
    -DUSE_NIMBLE
lib_deps =
    ${m5stack-atoms3.lib_deps}    ; これがないと元の設定が上書きされる
    h2zero/NimBLE-Arduino@1.4.3
```

### 3. コードを書く

`src/main.cpp` にコードを書きます。

```cpp
// clang-format off
#include <M5Unified.h>
// clang-format on

void setup(void)
{
    M5.begin();
    M5_LOGI("Hello, M5Stack!");
}

void loop(void)
{
    M5.update();
}
```
