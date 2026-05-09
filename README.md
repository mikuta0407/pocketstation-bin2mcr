# bin2mcr

PocketStation / PS1 セーブデータ用の `.bin` ファイルを PCSX 互換の `.mcr` メモリーカードイメージに直接変換するツール。

## 使い方

```
bin2mcr FileID file.bin file.mcr
```

- `FileID` : セーブデータの識別子（20文字まで）  
  例: `BESNESP00000GAMETEST`
- `file.bin` : 入力バイナリファイル（`SC` マジックで始まる PS1 セーブ形式）
- `file.mcr` : 出力 MCR ファイル

## 概要

`bin2mcs`（`.bin` → `.mcs`）と `mcrtool`（`.mcs` → `.mcr`）の2段階を1コマンドで完結させたツール。

- BIN 読み込み・MCS ヘッダ生成部分は psdevkit 付属の **bin2mcs** をベースにしています。
- MCR イメージ生成部分は [taka-tuos/psdevkit](https://github.com/taka-tuos/psdevkit) 内の **mcrtool** および `mcr.h` をベースにしています。

## ビルド

```
gcc main.c -o bin2mcr
```

macOS で gcc の実態が clang なっている状態でもビルドできます。