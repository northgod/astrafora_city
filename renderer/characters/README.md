# アストラフォラの人物描画

[撮影手順と人物制御](../../../../../../tools/ScarletRenderer/character/README.md) ・ [撮影例と検査結果](../../../ScarletWizardCharacterModel/maker/reviews/r650/Review.md) ・ [店先の立ち位置](../../RESIDENTS.md)

市街の作業版に人物の描画を追加する。通常の市街ビルドと公開版の実行ファイルはそのまま使える。作業機用の試験実行ファイルはこのフォルダの `build_r01/AstraforaActors.exe`。映像はバッチ撮影で、通常の街歩きモードの人物操作には未対応。

## 再ビルド

親の ScarletEchoes 直下で、空いている市街ビルド番号を指定する。通常の市街ビルドと同じ SDK、Jolt、MSVC、CUDA を使う。今回の対象は sm_89。既に通常ビルドを終えた作業中のラウンドなら、人物用 Build.ps1 から実行できる。

```powershell
$ErrorActionPreference = 'Stop'
$city = 'stories/01_緋色の魔法遣い/06_3D/astrafora_city'
$run = 'build_rNNN'   # NNN は空いている 2〜3 桁の数字に変更
$janitor = 'tools/tmp-janitor/janitor.py'
$job = python -B $janitor begin $city $run --note '市街の人物描画' | ConvertFrom-Json
if ($LASTEXITCODE) { throw 'begin' }
try {
    $work = Split-Path $job.marker
    & "$city/Build.ps1" -Run $run
    & "$city/renderer/characters/Build.ps1" -Build $work
    $destination = "renderer/characters/$run"
    foreach ($file in @('phonon.dll','SteamAudio-LICENSE.txt','SteamAudio-THIRDPARTY.md','AstraforaActors.exe')) {
        $src = [IO.Path]::GetRelativePath((Resolve-Path $city).ProviderPath, (Join-Path $work $file))
        python -B $janitor keep $city $src --to "$destination/$file" --no-prompt
        if ($LASTEXITCODE) { throw $file }
    }
} finally {
    python -B $janitor end $city $run
}
```

保存先にも未使用の番号を選ぶ。人物開発側を別に配置している場合は `-CharacterRenderer` で `geometry.hpp` と `device.cuh` のあるフォルダを指定する。標準の市街ビルドだけを行う場合はこれらのファイルは不要。

## 接続箇所

- [link.py](link.py) は通常ビルドが用意したソースのコピーから、人物版のエントリーと光線処理を作る。挿入する場所が一意に決まらなければビルドを止める。市街側で `main.cpp` や `light.cu` を変更したらここを検査する。
- [stage.hpp](stage.hpp) が配置と姿勢を読み、足元の最低点から35 mm までの頂点を使い、静的な地表への高さを調べる。路面からの上下補正は人物全体に与え、走行で両足が離れる高さを保つ。段差で左右の足を独立に合わせる機能や、障害物の回避は未実装。
- [surface.cuh](surface.cuh) は人物の肌や服の色、輪郭と照明を扱う。市街と人物の交差距離を比較し、影、環境光の遮蔽、反射、霧を共通のカメラと時刻で計算する。旧来の静的 GLB 配置とは独立している。

## 撮影表

`AstraforaActors.exe --actors shots.txt 新規出力フォルダ 0.sca 1.sca` で呼ぶ。入力は [shoot.js](../../../../../../tools/ScarletRenderer/character/shoot.js) が組み立てる。撮影表は一行一画面、空白区切り。

```text
幅 標本数 夕暮れ 時刻 目XYZ 注視点XYZ 縦画角 人数  [資材番号 姿勢番号 足元XYZ 向き 地表補正]×人数
```

資材番号と姿勢番号は0始まり。地表補正は0か1。位置は市街座標の m、角度は度、時間は秒。街だけの比較には人数を0にする。同じ資材と姿勢を繰り返し指定しても歩行や布の時刻は進まない。
