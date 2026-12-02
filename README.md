# arch_exit sample (Dreamcast / KallistiOS)

KallistiOS の `arch_set_exit_path()` と `arch_exit()` を使って、コントローラーで選んだ方法でプログラムを終了するサンプルです。

## 操作

| ボタン | Flycast キーボード（既定） | 動作 |
|---|---|---|
| A | X | `ARCH_EXIT_MENU`：BIOS メニューへ戻る |
| B | C | `ARCH_EXIT_REBOOT`：本体をリブートする |
| X | S | `ARCH_EXIT_RETURN`：ローダー（dcload など）へ戻る。既定値 |
| START | Enter | 今の設定のまま `arch_exit()` を呼ぶ |

`arch_exit()` は `exit(EXIT_SUCCESS)` を呼び出します。atexit ハンドラとデストラクタを実行し、KOS をシャットダウンしてから、設定した経路で制御を手放します。この関数から処理が戻ることはありません。

## ビルド（C:\DreamSDK）

```powershell
.\build.bat
```

`build.bat clean`、`build.bat rebuild`、`build.bat run`（ビルドしてから Flycast で起動）も使えます。
成果物は `build\arch_exit_sample.elf` に出力されます。

## 実行（C:\flycast\flycast.exe）

```powershell
.\run.bat
```

## Flycast（BIOS ファイルなし／HLE BIOS）での動作

| 経路 | 結果 |
|---|---|
| ARCH_EXIT_MENU | Flycast が終了する（HLE BIOS にはメニュー画面がないため） |
| ARCH_EXIT_REBOOT | 再起動し、サンプルが最初から立ち上がる |
| ARCH_EXIT_RETURN | 戻り先のローダーがないため、黒い画面のまま停止する |

実機や、BIOS（dc_boot.bin）を設定した Flycast では、ARCH_EXIT_MENU を選ぶと時計／VMU 管理のメニュー画面が表示されます。
