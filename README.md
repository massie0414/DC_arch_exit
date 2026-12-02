# arch_exit sample (Dreamcast / KallistiOS)

KallistiOS（KOS）の `arch_set_exit_path()` と `arch_exit()` を使い、コントローラーで選んだ方法でプログラムを終了するサンプルです。
Dreamcast のプログラムが終わったあと、制御がどこへ移るか（BIOS メニュー、リブート、ローダー）を実際に試せます。

## 必要なもの

| ツール | 既定の場所 | 用途 |
|---|---|---|
| [DreamSDK](https://www.dreamsdk.org/)（KallistiOS と sh-elf ツールチェーンを含む） | `C:\DreamSDK` | ビルド |
| [Flycast](https://github.com/flyinghead/flycast) | `C:\flycast\flycast.exe` | エミュレーターでの実行 |

場所が違う場合は、`build.ps1` の `-DreamSdkPath` と `-FlycastPath` で指定できます。`run.bat` を使う場合は、ファイル内の `FLYCAST` を書き換えてください。

```powershell
.\build.ps1 -Target run -DreamSdkPath D:\DreamSDK -FlycastPath D:\flycast\flycast.exe
```

## ビルド

```powershell
.\build.bat
```

| コマンド | 動作 |
|---|---|
| `build.bat` / `build.bat all` | ビルドする |
| `build.bat clean` | 生成物を削除する |
| `build.bat rebuild` | clean してからビルドする |
| `build.bat run` | ビルドしてから Flycast で起動する |

成果物は `build\arch_exit_sample.elf` に出力されます。

`build.bat` は `build.ps1` を呼び、`build.ps1` は DreamSDK の Bash で `scripts/build-dreamsdk.sh` を実行します。このスクリプトが KOS の `environ.sh` を読み込んでから `make` を実行します。
DreamSDK Shell の中なら、`make` を直接実行してもビルドできます。

## 実行

```powershell
.\run.bat
```

ELF がまだなければ、先にビルドしてから Flycast で起動します。
実機で動かす場合は、dcload-ip や dcload-serial などのローダーで `build\arch_exit_sample.elf` を転送してください。

## 操作

| ボタン | Flycast キーボード（既定） | 動作 |
|---|---|---|
| A | X | `ARCH_EXIT_MENU`：BIOS メニューへ戻る |
| B | C | `ARCH_EXIT_REBOOT`：本体をリブートする |
| X | S | `ARCH_EXIT_RETURN`：ローダー（dcload など）へ戻る。KOS の既定値 |
| START | Enter | 今の設定のまま `arch_exit()` を呼ぶ |

A、B、X のどれかを押すと、終了経路を設定し、画面に表示してから 1 秒後に `arch_exit()` を呼びます。
A、B、X は押した時点で終了するため、START で終了するときの経路は常に既定値の `ARCH_EXIT_RETURN` です。

## コードの流れ（[src/main.c](src/main.c)）

1. `atexit()` で終了時のハンドラを登録する
2. BIOS フォントでメニューを描画し、毎フレームコントローラーを読む
3. ボタンが押されたら `arch_set_exit_path()` で終了経路を設定する
4. `arch_exit()` を呼ぶ

`arch_exit()` は内部で `exit(EXIT_SUCCESS)` を呼び出します。atexit ハンドラとデストラクタを実行し、KOS（各ドライバ）をシャットダウンしてから、設定した経路で制御を手放します。この関数から処理が戻ることはありません。

`printf()` の出力（atexit ハンドラのメッセージを含む）は、dcload ではホスト側のコンソールに、Flycast ではログに表示されます。

## 終了経路ごとの結果

### Flycast（BIOS ファイルなし／HLE BIOS）

| 経路 | 結果 |
|---|---|
| `ARCH_EXIT_MENU` | Flycast が終了する（HLE BIOS にはメニュー画面がないため） |
| `ARCH_EXIT_REBOOT` | 再起動し、サンプルが最初から立ち上がる |
| `ARCH_EXIT_RETURN` | 戻り先のローダーがないため、黒い画面のまま停止する |

### 実機、または BIOS（dc_boot.bin）を設定した Flycast

`ARCH_EXIT_MENU` を選ぶと、時計／VMU 管理のメニュー画面が表示されます。
`ARCH_EXIT_RETURN` は、dcload から起動していればローダーへ戻ります。

## ファイル構成

```
.
├── src/main.c                 サンプル本体
├── Makefile                   KOS 用 Makefile（KOS_BASE が必要）
├── build.bat                  ビルド用ラッパー（build.ps1 を呼ぶ）
├── build.ps1                  DreamSDK の Bash でビルドし、必要なら Flycast を起動する
├── run.bat                    Flycast で ELF を起動する
└── scripts/build-dreamsdk.sh  KOS の環境を読み込んで make を実行する
```
