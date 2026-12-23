# 近景素材のビルドと保管

v051 から開発用の標準は Mixed です。素材見本帳 01 の120枚に続き、現在の開発版は淡水魚の体側用に2枚を読み込みます。従来の壁材や空の全素材、静止 GLB の画像には適用しません。

## 保管場所

市街のテクスチャ制作には、作者の指定により GPT Image 2.6 を個別の確認なしで使えます。生成時はプロジェクトの中継経路と予算の指定に従います。

- [淡水魚のライブラリ](../resources/river_fish/README.md)には従来の4種の原画を `originals/`、追加3種の原画と生成記録を `visitors_v001/` に保存します。それぞれの帯と対応する魚は各台帳に記載しています。実行ファイルの資材番号は620と621です。近景用に原画から1024角の縮小段付きBC7を作り、Standardのみ同寸のPNGで組み込みます。

- 開発用の原画は `resources/weaves_v001/originals/` と `resources/kitchen/originals/` に置き、各親フォルダの `provenance.json` で追跡します。Git の同じパスで版を追い、更新していない原画を版ごとのフォルダにコピーしません。原画を変更したときは原画・派生素材・台帳を一緒に記録します。
- Git のタグには原画を含めます。別の端末で必要になったら、同じタグを新規チェックアウトします。複製先の Git と原画の SHA-256 を確認してから、復元 ZIP の省略を有効にします。
- 制作用の ZIP は、実行ファイルに内蔵した描画データと `provenance.json` で再ビルドできます。原画の編集・異なる方式への再圧縮・見本帳の閲覧は Git 側で行います。原画を含む Git のバックアップは初回と素材更新時に確認します。
- `Lib/swatch_cache_r01/` は端末で繰り返し使う変換キャッシュです。正式な復元には使いません。再利用時に SHA-256 を照合し、圧縮済みの各段は実行ファイル内の RCDATA に直接取り込みます。
- `Lib/texture_env_r01/` は圧縮専用の Python 環境です。市街の一次ビルドを整理した後も使えます。`Lib/` は Git と復元 ZIP の対象外です。

## ビルドを選ぶ

市街リポジトリ直下で実行します。Standard は ImageMagick 7、圧縮はさらに Python 3.11 以降の環境に `ispc_texcomp==1.0.1` が必要です。圧縮用の Python は `-TexturePython` で指定できます。通常の Python は他の制作ツール用に維持します。CUDA 12.8、RTX 4060 Laptop GPU で検証しています。

```powershell
# 圧縮環境の初回準備。python が 3.11 未満なら先頭のコマンドに 3.11 以降の実行パスを指定
python -m venv Lib/texture_env_r01
./Lib/texture_env_r01/Scripts/python.exe -m pip install --only-binary=:all: ispc_texcomp==1.0.1

# 通常は最初の1行だけ実行。2行目以降は画質比較用
./Build.ps1
./Build.ps1 -TextureMode Standard
./Build.ps1 -TextureMode BC7
```

| モード | 内容 |
|---|---|
| Auto（既定） | 開発環境では Mixed、原画フォルダがなく同梱 EXE がある復元用 ZIP では Restore |
| Standard | 従来の JPEG・PNG を内蔵し実行時に展開する比較基準 |
| Mixed | 看板、透過と黒抜き、背表紙、皿、蓋絵、台帳、魚の体側は BC7。その他は BC1 |
| BC7 | 見本帳と体側の全122枚を BC7 で収録 |
| Restore | ZIP 直下の実行ファイルから同じ版の検証済み素材を再利用。画像変換の依存関係は不要 |

`Ctrl + M` は追加素材の有無の比較です。圧縮方式はビルド単位で選び、複数の形式を同じ EXE に重ねて入れません。BC では縮小画像も格納するため、VRAM は減っても EXE は大きくなります。

## 復元 ZIP の有効化

v051 以降の正式版では従来のハッシュ類に加えて `release.json` のトップレベルに次を設定します。mode はビルド先の `swatches.json` に一致させます。

```json
{ "swatches": { "mode": "mixed", "library": "git" } }
```

`tools/archive.py` はこの指定のあるタグに限り、見本帳フォルダから台帳のみを収録し、厨房の原画2枚（`resources/kitchen/originals/`）も Git 側に残します。厨房の描画用 JPEG は再ビルドに使うため ZIP に含めます。淡水魚の原画と送信原文は該当するライブラリがある版で Git に残し、台帳と実行ファイルを ZIP に収めます。追加3種の原画・送信原文はタグ内で SHA-256 を照合します。実行ファイル、モード、見本帳120枚、各版で必要な魚の描画素材が照合できなければ ZIP 作成は停止します。設定のない旧タグは従来どおり原画を含めて検証します。通常の Git 管理に除外は追加しません。

展開した ZIP ではルートの `./Build.ps1` で再構築できます。元の EXE が必須です。Jolt・Steam Audio など従来のビルド依存は別途必要です。再ビルドした EXE はリンク時刻などの差があり得るため、素材と撮影結果で再現性を確認します。

内蔵素材の検査には `python -B tools/test_swatch_bundle.py <検査するAstrafora.exeのパス>` を使います。見本帳は `--swatchproof`、`--swatchpairs`、`--swatchbench`、魚の体側は `--shoalviews` と従来の西取水口の水中カットで比較します。
