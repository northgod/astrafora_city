# 学園都市アストラフォラ　v011「水やりのあと」

『緋色の魔法遣い』の市街ソースと、同じ版の Scarlet Renderer を当時の制作ファイルから復元しました。都市設計 v001 の座標を収録しています。

ZIPを展開した場合は Astrafora.exe を起動します。花屋の足元から始まります。Y で動きを止め、Delete で花鉢の周りに残った水やりの跡を見比べられます。 T で時刻を切り替え、左ドラッグと WASD で移動、P で撮影します。

## ビルド

Windows、PowerShell 7、Visual Studio C++、CUDA Toolkit、Python 3 を使用します。
CMake と Ninja も必要です。初回に固定版の [Jolt Physics](renderer/Physics/Jolt-LICENSE.txt) を取得します。

```powershell
./Build.ps1 -Run build_r01
$exe = './tmp/build_r01/Astrafora.exe'
& $exe --check | Out-String
& $exe --glb './tmp/build_r01/Astrafora.glb' | Out-String
& $exe
```

ビルドと試写は tmp/、端末の復元用ZIPは archive/ に置きます。復元用ZIPは直近3版まで。両フォルダともGitの管理対象外です。

[release.json](release.json) は元の配布ファイルの照合値です。再ビルドした実行ファイルのハッシュは環境や日時によって異なる場合があります。
