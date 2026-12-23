# 西取水口と運河の淡水魚

管理人が釣り座から見分けられる、エルネ川とアストラ川の魚の美術設定。上流から冷たい水が差す流れの際、水草が受け止める浅い淀み、杭の陰、砂礫の浅瀬を描き分ける。北西ヨーロッパの淡水魚をモデルにした案で、作中での呼び名や全流域の分布は未定。下の数値は西取水口の場面用で、各種の標準体長や生息密度を表すものではない。

## 管理小屋から見える四種

### 1　ブラウントラウト　*Salmo trutta*

流れをさかのぼる向きで、大きな一尾が同じ場所にとどまる。虫が流れてきた一瞬だけ、口が水面を破る。背はオリーブ褐色、脇腹に蜜色を帯びた黒点と淡い縁取りの赤点。尾の切れ込みは浅く、小さな脂びれがある。冷涼で石の多い流れと昆虫食は[英国の The Wildlife Trusts の解説](https://www.wildlifetrusts.org/wildlife-explorer/freshwater-fish/brown-trout)を参考にした。

### 2　ローチ　*Rutilus rutilus*

石段の水草の外側に集まる銀色の群れ。背の青灰色に目が慣れると、向きを変えた一匹の銀鱗が光り、ほかの魚まで見つかる。目の赤と控えめな橙色のひれが目印。[オランダの RAVON による形態・生息環境](https://www.ravon.nl/vissen/blankvoorn/)と[英国の Canal & River Trust による運河での解説](https://canalrivertrust.org.uk/things-to-do/fishing/caring-for-our-fish/freshwater-fish-species/roach)を参考にした。

### 3　ヨーロピアンパーチ　*Perca fluviatilis*

魚籠を下げた桟橋の杭のそば。若い四尾がローチよりゆっくりと尾を振る。体高のある黄緑の魚体に、背から下へ細くなる濃い帯を六本。二つに分かれた背びれの前側には棘と黒斑を添える。縞の本数の幅と若魚の隠れ場は[RAVON の解説](https://www.ravon.nl/vissen/baars/)、赤みを帯びたひれは[The Wildlife Trusts の解説](https://www.wildlifetrusts.org/wildlife-explorer/freshwater-fish/perch)を参考にした。

### 4　ガジョン　*Gobio gobio*

流れが緩む砂礫の浅瀬で、水底に鼻先を寄せる。細長い砂色の体と、側線に沿って途切れながら続く青灰色の斑紋。口の両脇に短いひげが一本ずつ。砂利にまぎれて、尾を振ったときだけ居場所がわかる程度にする。[RAVON の形態資料](https://www.ravon.nl/vissen/riviergrondel/)と[Canal & River Trust による川床や口ひげの解説](https://canalrivertrust.org.uk/things-to-do/fishing/caring-for-our-fish/freshwater-fish-species/gudgeon)を参考にした。

## 配置と再現

表は小屋の釣り座に最初からいる魚。月ごとの[水質と試し釣り](../../source/fishery.hpp)では、下手の川底の状態に応じて堰の脇に鱒1尾とガジョン3尾までが加わる。曲がり、流入口、砂舟の下、水車の戻り水でも同じ原画を使う。5地点のカメラ付近で一枚の鱗の画像を共用する。

| 原画の段 | 識別子 | 尾数 | 造形上の全長 | 基準の鼻先の深さ | ビューアー引数 |
|---|---|---:|---:|---:|---|
| 上から1 | Trout | 1 | 61.5 cm | 26.9 cm | `--island 46` |
| 2 | Roach | 10 | 13.5〜19.8 cm | 11.6〜25.7 cm | `--island 47` |
| 3 | Perch | 4 | 16.4〜21.4 cm | 13.4〜18.4 cm | `--island 48` |
| 4 | Gudgeon | 6 | 13.4〜17.0 cm | 43.2〜45.9 cm | `--island 49` |

[配置と遊泳](../../source/backwater.hpp)・[魚体とひれの造形](../../source/backwater_set.hpp)・[水越しの描画](../../renderer/water.cuh)。時刻やカメラ位置によって水面の反射、屈折、水底に落ちる影が変わる。ビューアーの `--rivercheck` で魚種、UV、泳ぎと底の間隔を確認できる。

## 水草の際と砂舟の下の三種

[イトヨ](../../ecology/index.html#id=F08)は体長6.4〜7.8 cm。背の三本の棘、青みのある目、側面に並ぶ板が目印。[ブリーク](../../ecology/index.html#id=F09)は12.9〜16.5 cm。短い時間差で向きを変えるので、群れの中で銀色の面が順に返る。[ヨーロッパオオナマズ](../../ecology/index.html#id=F10)は1.31〜1.77 m。幅広い口と六本のひげ、背から腹にかけて薄くなる斑紋を持つ。泳ぎと隠れ場所は[体の造形と配置](../../source/visitor_set.hpp)、[日付と動き](../../source/visitors.hpp)を参照。

[追加の原画](visitors_v001/visitors.png)は GPT Image 2.6 Sunburst で制作。2048角の絵を実測し、上からナマズ、ブリーク、イトヨの順に、縦の境界を 1119 px と 1596 px に置いた。各帯の上下を40 pxずつ内側へ寄せ、遠くで隣の色が混ざるのを防ぐ。魚体の左右で背と腹を合わせ、尾が遅れて曲がるときも模様がずれないよう関節ごとに座標を持たせた。[送信原文](visitors_v001/visitors.png.prompt.txt)・[生成記録](visitors_v001/visitors_response.json)・[原画照合と段の対応](visitors_v001/provenance.json)。

追加の一枚も Mixed と BC7 では 1024 角の BC7、Standard では同寸法の PNG。ビューアーの資材番号は既存4種が620、追加3種が621。近くの群れを先読みし、遠景では縮小した絵と地色に移る。下記の4種の帯は変更しない。

## 最初の四種の原画と貼り方

[GPT Image 2.6 Sunburst の原画](originals/river_fish_v001.png)は 2048 × 2048 の不透明な PNG。各段は左が頭、右が尾の付け根、上が背、下が腹。左右の体側に同じ絵を貼り、ひれと目は形状と色で描く。端のにじみを避け、各段の横 2.8〜97.2%、縦 7〜93% を使用する。光の照り返しは水中で計算する。

通常の Mixed ビルドと BC7 ビルドでは描画用に 1024 × 1024 の BC7 一枚を共有し、Standard では同寸法の PNG を使う。静止 GLB では簡易配色を使う。[送信原文](originals/river_fish_v001.png.prompt.txt)と[生成情報・段の対応](provenance.json)を同じライブラリに保管する。
