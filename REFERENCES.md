# アストラフォラ立体化　技術の出典とクレジット

[市街の制作記録へ](README.md)　／　[X の投稿](#x-の投稿)　／　[GitHub のリポジトリ](#github-のリポジトリ)　／　[比較調査](#比較調査で読んだソース)　／　[建築史・都市設計の出典](ARCHITECTURE_REFERENCES.md)

2026年12月22日整理。アストラフォラの制作会話で共有されたリンク、制作記録、ソースと取得スクリプト、Git の履歴から原典を特定できたものを収録した。見出しと「街での使い方」は制作側の要約。リンクは投稿単位または配布元に直接つないでいる。

## X の投稿

どちらも制作中に作者から紹介された投稿。今回の整理では X 上の本文を直接再確認できなかった。以下には、紹介を受けて何を検討し、どこに反映したかを記した。投稿者の発言や画像の転載は含まない。

### 街のためにレンダラーを書く

[おのふみ（@onofumi_AI）の投稿](https://x.com/onofumi_AI/status/2131894163415421082)　投稿 ID `2131894163415421082`

自分たちで描画の仕組みを組み、画面を見ながらコードで絵作りを変えていくという開発方針のきっかけ。紹介例の湖畔の夕景については[投稿へのリンクを掲載した紹介記事](https://top101.site/gpt-6-3-astra/lakeside-dusk-metal-renderer/)でも照合できる。

**街での使い方**　C++ で建物や撮影地点を組み、CUDA で光、空、水面、材質を描く。夕方の店明かりと川面の反射を同じ時刻、同じ視点から何度も確かめられる。 [ビューアー](renderer/main.cpp)・[描画処理](renderer/light.cu)

### 大量の樹木を描く

[カナさん（@kanaworks_ai）の投稿](https://x.com/kanaworks_ai/status/2127178787620307256)　投稿 ID `2127178787620307256`

木や植栽が増えたとき、遠くからどう見えるかに合わせて形状の負担を減らす検討のきっかけ。

**街での使い方**　遠くの葉群は隙間や面の向きを記録したパターンを使い、近づくと枝や葉の立体を見せる。通学路で **Shift + B** を押すと樹冠を比較できる。枝先のしなり、影と映り込みの整合、建築の装飾に同じ発想を広げる検討は、この街での発展。 [葉群のパターン](source/flora.hpp)・[枝の動き](renderer/flex.hpp)・[葉と樹皮の光](renderer/plant_light.cuh)

## GitHub のリポジトリ

| 作者・原典 | 関わり方 | 街で確かめられる場所 |
|---|---|---|
| 3merillon · [mote](https://github.com/3merillon/mote) | 描画の考え方を参照 | 西取水口から沈砂池の川底 |
| Jorrit Rouwe ほか · [Jolt Physics](https://github.com/jrouwe/JoltPhysics) | 物理ライブラリをビルドして組み込み | 通学路の布、吊り看板、灯具、係留船 |
| Valve · [Steam Audio](https://github.com/ValveSoftware/steam-audio) | Windows 用 SDK を使用 | 窓口や工房を通り過ぎるときの音の方向 |

### mote

原典は WebGPU 上で密度場からガウス粒子を描く仕組み。[作者の README](https://github.com/3merillon/mote#readme)に原理、デモ、作者自身の動画へのリンクがある。

**街での使い方**　川底に近づいたときだけ小さな砂粒が見えるようにした。川床の起伏や大石は三角形で作り、見えている面に約125 mm から約1 mm まで8段階の粒を重ねる。水中を通る距離と画素の大きさで細部を減らす。[川底の CUDA 実装](renderer/riverbed.cuh)は市街側で書いたもの。mote のエンジンを取り込む手順はない。

### Jolt Physics

[取得するコミット `cf16769`](https://github.com/jrouwe/JoltPhysics/tree/cf16769bb0ede9c45d57d06068ff0689e9702f5c)　／　[取得と照合](renderer/FetchJolt.ps1)　／　[ビルド設定](renderer/Physics/CMakeLists.txt)　／　[同梱ライセンス](renderer/Physics/Jolt-LICENSE.txt)

**街での使い方**　柔らかな布の変形と、吊り具や船のように形を保って揺れる物の運動を[風の計算](renderer/Physics/Wind.cpp)で求める。市街側でその記録を再利用し、風の強弱に合わせて再生する。川面のさざ波や水中の濁りはレンダラー側が受け持つ。

### Steam Audio

[採用版 v4.8.1](https://github.com/ValveSoftware/steam-audio/releases/tag/v4.8.1)　／　[公式 C API ガイド](https://valvesoftware.github.io/steam-audio/doc/capi/guide.html)　／　[SDK とライセンスの取得・照合](tools/steam_audio.py)

**街での使い方**　ヘッドホン再生時に、音源の方向によって左右の耳への届き方を変える頭部伝達関数（HRTF）を使う。音源の位置や時刻、建物の遮蔽、屋内外の扱いは市街側で制御している。[耳の向きと SDK の接続](renderer/spatial.hpp)・[音源と時刻](renderer/sound.hpp)・[建物の音響](renderer/acoustics.hpp)

配布時には各ライブラリのライセンスと第三者表記を引き続き同梱する。このページは制作経緯を追うための索引。

## 比較調査で読んだソース

水面や建物の音を設計するときに比較した実装。下の五件は市街のビルドに追加する依存先には含めていない。

| 原典 | 調べたこと |
|---|---|
| カナさん · [minamo](https://github.com/kanaworksai-hue/minamo/blob/main/README.ja.md) | カメラが水上から水中に入るときの水際の見せ方と光の減衰。[仕組みの解説](https://github.com/kanaworksai-hue/minamo/blob/main/docs/HOW_IT_WORKS.md)・[水面のマテリアル](https://github.com/kanaworksai-hue/minamo/blob/main/src/ocean/waterMaterial.js) |
| カナさん · [beach-sandbox](https://github.com/kanaworksai-hue/beach-sandbox/blob/main/README.ja.md) | 浅い流れが砂を動かし、変わった砂地の形がまた流れに影響する仕組み。 |
| turanszkij ほか · [Wicked Engine](https://github.com/turanszkij/WickedEngine) | [海面のシェーダー](https://github.com/turanszkij/WickedEngine/blob/master/WickedEngine/shaders/oceanSurfacePS.hlsl)と[粗さ・屈折処理に関する変更](https://github.com/turanszkij/WickedEngine/commit/e40725ae3140f138f1eb4234b5a5cc72d018fd27)。 |
| emilje · [godot-water-shader](https://github.com/emilje/godot-water-shader) | 波の形と、波頭や物との境目に生じてしばらく残る泡。 |
| id Software · [DOOM 3 の音源位置の計算](https://github.com/id-Software/DOOM-3/blob/master/neo/sound/snd_world.cpp#L676-L828) | 壁で隔てられた場所から音が届くとき、開口部をたどり、聞き手に近い開口に仮の音源を置く処理。 |

## 折羽印書所の考証

[建築の出典集「折羽印書所の考証」](ARCHITECTURE_REFERENCES.md#折羽印書所の考証)に、印刷所の図、製本史、工房で対応する視点をまとめた。
