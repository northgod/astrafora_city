# 学園都市アストラフォラ　v012「店先の歳月」

『緋色の魔法遣い』の街を、石橋を渡る通学路から城外まで撮影できる3D制作プロジェクトです。建物の手入れ、運河の反射、朝霧や布の動きは専用ビューアーで確認できます。

## 街を歩く・撮る

この版のZIPを展開した場合は `Astrafora.exe` を起動します。食堂前から始まります。Gitから取得した場合は下の手順でビルドします。

| 操作 | 見えるもの |
|---|---|
| Page Down のあと 8、続けて 5 | 運河沿いの二軒から青い家の花箱へ |
| T、Shift + T | 朝霧、晴れ間、残照、宵灯りを順送り・逆送り |
| Y、−、Delete、Backspace | 再生停止、家ごとの補修跡、看板と足元の汚れ、建材の質感を切り替え |
| 左ドラッグ、ホイール、WASD、Q / E | 見回す、画角を変える、移動する、下降・上昇する |
| H、M、P、Esc | 操作案内、地図、撮影、終了 |

P で撮った写真は実行ファイルの隣の `Pictures/` に入ります。制作に使う写真は保管先へ複製してください。

## ソースから起動する

Windows、PowerShell 7、Visual Studio の C++ ツールセットと CMake、Ninja、CUDA Toolkit、Python 3 を使います。動作確認環境は RTX 4060 Laptop GPU、CUDA 12.8。CUDA のビルド指定は `sm_89` です。

リポジトリのルートで実行します。初回は固定版の [Jolt Physics](renderer/Physics/Jolt-LICENSE.txt) を取得し、SHA-256 を検査します。手元に同じ配布ファイルがあれば `-LocalArchive` にパスを指定できます。

```powershell
./Build.ps1 -Run build_r01
$exe = './tmp/build_r01/Astrafora.exe'
& $exe --check | Out-String
& $exe
```

番号を省略すると空いているビルド番号を選びます。過去のタグを確認するときは、版ごとに新しい作業先を用意するとビルドの混在を防げます。

### 運河の撮影と静止モデルの検査

```powershell
$test = './tmp/verify_r02'
New-Item -ItemType Directory -Path $test -ErrorAction Stop | Out-Null
& $exe --still 143 960 8 .662 "$test/canal.png" | Out-String
& $exe --glb "$test/Astrafora.glb" | Out-String
& $exe --atlas "$test/atlas.png" | Out-String
& $exe --ink "$test/ink.png" | Out-String
python -B renderer/verify_glb.py "$test/Astrafora.glb" "$test/atlas.png" "$test/ink.png"
```

最後の検査には NumPy と Pillow を使います。v009〜v012 の静止GLBは同じです。窓辺の擦れや敷石の濡れ方など、版ごとの違いは各版のレンダラーで再現します。

## 編集する場所

| ファイル | 役割 |
|---|---|
| [source/project.hpp](source/project.hpp) | 都市の組み立て |
| [source/owners.hpp](source/owners.hpp) | 主な店舗や運河沿いの家の手入れ |
| [source/cameras.hpp](source/cameras.hpp) | 撮影地点 |
| [renderer/](renderer/) | この市街版と組み合わせた Scarlet Renderer、CUDA、風と船の物理処理 |
| [resources/coordinates.json](resources/coordinates.json) | 都市設計 v001 の座標を当時のビルドと同じ内容で収録 |
| [resources/Housebook.csv](resources/Housebook.csv) | 近景508軒の建物台帳。外観を変えるときはソースを修正し台帳を出力し直す |

```powershell
python -B tools/house_scout.py resources/Housebook.csv --plan resources/coordinates.json --quay 2
```

## 履歴と保存

- Git のタグ `v001`〜`v012` は、保存されていた各版の市街ソースと対応するレンダラーから復元した履歴です。タグごとに座標を含みます。実行ファイルや試写の連番画像を取得せずに変更点を追えます。
- [release.json](release.json) に元の配布ファイルの照合値を記録しています。ビルド環境や日時が変わると実行ファイルのハッシュは変わる場合があります。
- `tmp/` はビルド、依存ライブラリ、試写、検査などの作業場所です。新しい試行には新しい番号を使います。
- `archive/` は端末の復元用ZIPを直近3版まで置く場所です。各ZIPにはタグに対応するソース、元のビューアー、静止GLB、ライセンス、照合用のハッシュを含めます。どちらのフォルダもGitの対象外です。
- タグを付けた版を保存するには `python -B tools/archive.py v012 <元のAstrafora.exe> <対応するAstrafora.glb>` を実行します。既存のZIPと内容が異なる場合や4本目になる場合は保存を止めます。自動削除は行いません。
