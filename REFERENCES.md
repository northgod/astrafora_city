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
| 3merillon · [mote](https://github.com/3merillon/mote) | 描画の考え方を参照 | 西取水口から沈砂池の川底、住宅の詳細の読み込み |
| NVlabs · [nano-code2video](https://github.com/NVlabs/nanolize/tree/main/nano-skill/nano-code2video) | カット表と見比べ方を参照 | [住宅の遠景から近景へ](#nano-code2video) |
| Jorrit Rouwe ほか · [Jolt Physics](https://github.com/jrouwe/JoltPhysics) | 物理ライブラリをビルドして組み込み | 通学路の布、吊り看板、灯具、係留船 |
| Valve · [Steam Audio](https://github.com/ValveSoftware/steam-audio) | Windows 用 SDK を使用 | 窓口や工房を通り過ぎるときの音の方向 |

### nano-code2video

[制作スキルの原文](https://github.com/NVlabs/nanolize/blob/main/nano-skill/nano-code2video/SKILL.md)は、映像をコードで作るときの記述量と作業の往復を減らす手順を示す。[C++ の例](https://github.com/NVlabs/nanolize/blob/main/nano-skill/nano-code2video/references/cpp.md)では、生成した各フレームを直接エンコーダーに渡す。

**街での使い方**　同じ表からカメラを決め、共通の描画処理を使い、代表フレームを一枚に並べて構図を点検する考え方を採った。[住宅の比較撮影](source/stage_pages.hpp)では三つの住所と視点・高さ・寄り方を表にまとめた。建造では同じ窓の記述から常設の枠と細い桟を作り分ける。画素幅の判定と形状の復元は市街独自の実装。スキルやコードの組み込み、動画出力方式の変更は行っていない。

### mote

原典は WebGPU 上で密度場からガウス粒子を描く仕組み。[作者の README](https://github.com/3merillon/mote#readme)に原理、デモ、作者自身の動画へのリンクがある。

**街での使い方**　川底に近づいたときだけ小さな砂粒が見えるようにした。川床の起伏や大石は三角形で作り、見えている面に約125 mm から約1 mm まで8段階の粒を重ねる。水中を通る距離と画素の大きさで細部を減らす。[川底の CUDA 実装](renderer/riverbed.cuh)は市街側で書いたもの。mote のエンジンを取り込む手順はない。

**住宅への応用**　[README の What is new](https://github.com/3merillon/mote#what-is-new) で小区画の親子をまとめて切り替える仕組み、[性能改善の記録](https://github.com/3merillon/mote/blob/main/docs/performance-pass.md) で不要になった情報を解放して同じ形に戻す考え方を参照した。原典で家のような硬い輪郭の建造物は未実装。市街では壁・屋根・窓を常時残し、カメラに映る寸法に応じて住宅の詳細を一棟ずつ揃えてから切り替える。原典の密度場、ガウス粒子、GPU での再生成や補間は移植していない。[選択と撮影前の固定](source/stage_pages.hpp)、[三角形と BVH の分割](renderer/tree.cpp)、[CUDA への転送](renderer/light.cu) は独自実装。撮影計画からの一括確保は作者との制作上の判断。動作確認は[住宅の撮影と散策](README.md#住宅の撮影と散策)を参照。

**再訪したときの復元**　市街独自の[住宅の造形処理](source/housing.hpp)と[ビルド時の索引](source/room_catalogue.hpp)を組み合わせ、必要になった一棟の三角形と探索木を CPU で復元する。固定した乱数の開始値、探索順の保存、移動中の先読み、画面外の遮蔽検査も市街側の設計。詳細は[設計情報から住宅を復元する](README.md#設計情報から住宅を復元する)に記載した。

**織工町の庭**　上の省略の考え方を[住宅の庭](source/weavers_yards.hpp)にも適用した。荷車の車輪、物干しの布や鉢は離れても残す。寄ると糸巻きやつぎ布が見える。足跡の代わりに踏み固めた帯やわだちを残す処理は既存の[接地位置の記録](renderer/wear.hpp)を拡張し、[地表の色](renderer/patina.cuh)に重ねる市街独自のもの。街の座標に変換した家ごとの向きと幅を用いる。地形の侵食や車輪の物理シミュレーションは行わない。

**住宅を五地区へ広げる**　画面に残る大きさに合わせて形状を選ぶ方針を引き継いだ。[住宅の外形](source/quarter_shell.hpp)は三角形で常設し、[建具](renderer/quarter.cuh)の桟や鎧戸、扉の塗りと傷は建物ごとの座標と一画素の幅から描く。玄関の舗石は[織工町の接地処理](renderer/patina.cuh)を拡張。撮影の固定や退避ができる織工町の室内とは別の処理。外部のコードや図版を追加せず、既存の住所、明かりと材質の仕組みに結び付けた。[街区の設計](ARCHITECTURE_REFERENCES.md#三つの地区の住まい)も参照。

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
