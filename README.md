# 学園都市アストラフォラ　v051「原画と街の質感」

『緋色の魔法遣い』の街を、石橋を渡る通学路から城外まで撮影できる3D制作プロジェクトです。建物の手入れ、運河の反射、朝霧や布の動きは専用ビューアーで確認できます。

## v051　原画と街の質感

[開発ライブラリと復元 ZIP の手順](tools/TEXTURE_LIBRARY.md) に従い、Git には編集用原画を保管し、復元 ZIP からは EXE に内蔵した描画素材を再利用します。開発時は Mixed が標準です。初回に専用の Python 環境を用意します。ZIP 展開後に同じ方式で再ビルドする場合は同梱 EXE と台帳を保持してください。

見本帳 01 のうち、金線や文字、透過を含む29枚は BC7、木目や塗壁など91枚は BC1 です。GPU に残っている素材を重ねて読み込まないようにし、BC7 の不透明素材はアルファ値を固定します。厨房の既存 JPEG、環境音と静止 GLB は従来どおりです。

v050 の撮影コマンドで30構図を比較し、`--swatchproof` で全120枚の読み出しを検証しました。RTX 4060 Laptop GPU での追加素材のデータ量は厨房 15.67 MiB、商店街 19.17 MiB、高台 0 MiB。縮小段も同梱するため EXE は大きくなります。画質比較は `-TextureMode Standard` と同じ構図で行います。

## v050　筆の跡、暮らしの跡

起動時から新しい質感が有効です。厨房は `--chop`、商店街は `--market` で入れます。**Ctrl + M** で同じカメラのまま追加素材を入切できます。パン台に残った打ち粉、談話室の本の背、喫茶店の猫の絵と周囲の剥げを見比べてください。器や看板の輪郭、金具、風による揺れは元の造形を使います。静止 GLB と環境音は v049 と同一です。

[素材見本帳 01](resources/weaves_v001/index.html) の120枚をビューアーに内蔵。69枚に使用先を割り当て、残る51枚は未建造の場所などに備え、差し替え用に収録しました。配置先と素材の ID は次の通りです。

<details><summary>差し替え先の ID 一覧</summary>

- 厨房（18枚）　`beech` `huck` `scullery` `iron` `tin` `quarry` `drain` `endgrain` `plate` `crock` `cloth` `breadflour` `preserve` `cork` `lidmarks` `crate` `banneton` `basin`
- 寮内（14枚）　`lockplate` `blotter` `lamp` `ledger` `vellum` `spines` `rush` `wainscot` `ticking` `coverlet` `sewing` `baize` `post` `parquet`
- 商店街・運河（25枚）　`ochre` `rose` `woad` `daub` `halftimber` `shingle` `dockwood` `potsalt` `lead` `oilcloth` `scaleiron` `ring` `soil` `flood` `coffee` `cats` `sign_loaf` `sign_miru` `sign_anvil` `sign_scales` `sign_stew` `sign_folio` `sign_vial` `sign_petals` `sign_astral`
- 植栽（12枚）　`bark` `alder_bark` `plane_bark` `linden` `plane` `oakleaf` `alder` `fall` `ivy` `poppy` `violet` `daisy`

</details>

`--swatch 使用先ID 素材ID` を先頭につけると、その起動中だけ使用先の UV に別の絵を載せられます。元画像に変更はありません。抜き絵と地模様など、縦横比や用途が違う素材同士では絵が伸びたり切れたりします。出力先には未使用の名前を指定してください。

```powershell
./Astrafora.exe --chop
./Astrafora.exe --swatch beech baize --chop
./Astrafora.exe --swatch sign_loaf pole --still 73 800 4 .39 tmp/pole_r01.png
./Astrafora.exe --swatchproof tmp/swatches_r01.png
./Astrafora.exe --swatchpairs 1280 12 tmp/pairs_r01
./Astrafora.exe --swatchbench tmp/bench_r01
```

ビルド時は Python 3 と ImageMagick 7（`magick`）を PATH に通します。`renderer/Build.ps1` から `tools/bake_swatches.py` を呼び、描画用素材の SHA-256 を見本帳の台帳と照合し、512 または 1024 px に縮小して埋め込みます。原画は保持します。実行時は場所と距離で読み込みを絞り、画面上の大きさに応じて縮小画像を使います。

検証端末は RTX 4060 Laptop GPU。960×540 のプレビューで各条件の最初の5フレームを除いた29フレームを計測。追加素材を切った状態から入れた状態への描画時間の中央値は、厨房全景で 4.521 → 4.626 ms、パン屋の看板で 6.943 → 7.005 ms、喫茶店のカップで 6.099 → 6.235 ms。初回の展開や移動時の読み込み時間を含みません。追加画像の GPU 使用量は厨房で約 99 MiB、商店街で約 93 MiB、高台の遠景で 0。30構図の比較では高台の画像が全画素一致し、厨房10構図でも自動読み込みと全読込の画像が一致しました。

## アストラフォラ観光ガイド

[第一巻の表紙](guide/site/index.html)　／　[街の図書室](guide/library/index.html)　／　[収録内容と原版の保管](guide/README.md)

Git で取得したフォルダの `guide/site/index.html` をブラウザーで開くと、オフラインで街を歩けます。三寮の通学路、七枚の復元図、朝もやと宵の比較、星空を巡る一日と、写真・映像355点。制作端末では図書室から撮影当時の観測帖にも戻れます。ガイドは市街モデルの復元用 ZIP には入りません。

## 六人の仕事台

[観光ガイド・三通りの配置を比較](guide/library/ignis_v049/index.html#layout)　／　[映像と動く平面図](guide/library/ignis_v049/index.html#walk)　／　[20秒の映像](guide/library/ignis_v049/pair/Tables.mp4)　／　[設計と検証](tools/ignis/README.md)

二台の作業台は一台あたり4.28 × 1.36 m。パン台は独立しています。**Ctrl + F12** を繰り返すと、炉の側から見た盛り付け、定点の仕込み、拭き上げ後、盛り付けの順に切り替わります。**Ctrl + F6** をもう一度押すと、スープの寸胴の注ぎ口へ寄ります。

同じカメラで違う配置を見るには、起動時に次のどれかを指定します。省略時は `pair`。配置を変える場合は起動し直します。撮影条件ファイルに配置は含まれないので、撮影したときと同じ配置で読み込んでください。

```powershell
./Astrafora.exe --benches pair --chop
./Astrafora.exe --benches apart --chop
./Astrafora.exe --benches row --chop
```

上から順に、長辺を寄せた普段の配置、掃除のために二列に離した配置、短辺を寄せて長い一列にした配置です。

**Ctrl + F9** または `Astrafora.exe --drain` で炉前の排水溝へ。石床に残った水気が、窓と炉の光を拾います。掃除のあとの一景です。水が流れるアニメーションはありません。

## 朝食の撮影

以前の設計は [v048「水を掃く朝」](guide/library/ignis_v048/index.html) と [v047「一番鍋の朝」](guide/library/ignis_v047/index.html) に収録しています。

[調理器具と料理の絵](resources/kitchen/README.md)

寮母室の緑の灯りがともる午前4時21分、同じ寮の食堂で。**Ctrl + D** または `Astrafora.exe --kitchen` で三つの配膳口の前から厨房へ入り、野菜のスープ、燕麦粥、蜂蜜パンの順に寄ります。**WASD** で自由移動。鍋に近づくと、煮立つ音の向きが分かります。

| キー | 起動時の引数 | 見えるもの |
| --- | --- | --- |
| Ctrl + F5 | | 4時21分。仕込みの火、吊った道具と貯蔵棚 |
| Ctrl + F6 | `--pot` | 4時21分。二つの寸胴。再度押すと注ぎ口へ |
| Ctrl + F7 | `--firstbatch` | 7時1分。明るくなった窓と盛り付け |
| Ctrl + F8 | `--cold` | 2時。火も湯気も消えた同じ場所 |
| Ctrl + F9 | `--drain` | 炉前の排水溝と濡れた石 |
| Ctrl + F10 | | 窓辺の野菜洗いと食器用の流し |
| Ctrl + F11 | | 返却口と洗い場の仕切り |
| Ctrl + F12 | `--chop` で仕込みへ | 三つの配膳口と仕事台。繰り返し押して朝の作業を比較 |

煮込み、湯気、薪の火と音は時刻に連動します。作業台と配膳口の道具は時刻で切り替わります。人物や器を運ぶ動作、台の移動アニメーションはありません。料理やパンは置き道具です。献立、仕込みの時間、パンがひとつ欠けている情景は今回の美術案です。荷揚げ口の先と人物は未制作です。静止 GLB には道具と料理の表面までを収めました。

## 五本目の鍵

[イグニス寮の寮母室を訪ねる](guide/library/ignis_v046/index.html)　／　[映像と動く平面図](guide/library/ignis_v046/index.html#walk)　／　[24秒の映像](guide/library/ignis_v046/Watch.mp4)　／　[設計・撮影手順](tools/ignis/README.md)

`Astrafora.exe --duty` で夜明け前の広間へ。朝日の戸から寮母室を通り、鍵掛けの前で足を止め、机の上をのぞいたら、二枚目の戸を開けてＥ棟へ向かう廊下に出ます。**Ctrl + Y** で最初から。**WASD** で自由移動に移り、戸から少し離れた正面で **Space** を押すと開閉できます。

| キー | 起動時の引数 | 見えるもの |
| --- | --- | --- |
| Ctrl + F1 |  | 閉じた扉と、左右に分かれる廊下 |
| Ctrl + F2 | `--matron` | 4時21分。緑の卓上灯と奥の書架 |
| Ctrl + F3 | `--register` | 10時15分。同じ位置から見る昼の鍵掛け |
| Ctrl + F4 | `--nightwindow` | 住棟の廊下から小窓の内側へ |

## 窓に星が灯るころ

[観光ガイド別冊・21組の比較](guide/library/guild_v045/index.html)　／　[窓から窓へ・12秒](guide/library/guild_v045/Lit.mp4)　／　[光を動かす工房](guide/library/guild_v045/index.html#test)　／　[72枚の見本帖](guide/library/guild_v045/index.html#weaves)　／　[素材の使い分けと検証記録](resources/guild/README.md)

`Astrafora.exe --craft` で星の計器店の昼の窓へ。**Ctrl + Shift + V** で次の構図、**Ctrl + Shift + C** で今回の筆致の入切、**Y** で時間を動かせます。窓の奥の灯りは店の生活時間に従います。

| 写真 | 見どころ |
|---|---|
| 01〜04 | 計器店の昼と夕方、鍛冶場の薔薇、商工会の大窓 |
| 05〜07 | 白猫喫茶の同じレースを雨の前、雨の中、雨上がりに見る |
| 08〜12 | こてを返した漆喰、窓台の下の雨筋、塗り直し、煙突の煤 |
| 13〜15 | 銅の魚鱗葺き、桟橋の塗り板、水際の苔 |
| 16〜21 | 蜂蜜の瓶、金の箔押し、水門図、天球儀から通学路へ |

## 雨のあと、靴のあと

[商店街の写真帖・16組の比較](guide/library/market_v044/index.html)　／　[パン屋の軒先・12秒](guide/library/market_v044/Steps.mp4)　／　[6枚の絵と検証記録](resources/market/README.md)

`Astrafora.exe --market` で蜂蜜パンの店の扉の前から始めます。**Ctrl + Shift + F11** で16の撮影位置を巡り、**Ctrl + Shift + F12** で追加の筆致を入れたり外したりできます。**Y** で時間を動かせます。

| 写真 | 見どころ |
|---|---|
| 01〜04 | パン屋の赤い塗り、食堂の敷居、鍛冶場の木肌、白猫喫茶の取っ手 |
| 05〜08 | 留め具の緑青。続く3枚はパン屋の雨樋を同じ光で、降る前、雨の中、雨上がりの順に |
| 09〜11 | 鉢のそばの石畳。晴れ間、通り雨のあと、窓明かりが差すころ |
| 12〜16 | パン屋の窓、星の計器店、食堂の蹴板、花屋の雨宿り、通りの夕景 |

154軒の商店の客足や手入れに合わせて擦れと汚れを描きます。銅の縦樋43本のうち、通学路の14本は屋根からの排水量で濡れ方も変わります。新しい層は専用ビューアーの近景で見え、離れると高解像度の画像を解放します。

## 水面から星の川へ

[観光ガイド別冊・13組の比較](guide/library/air_v043/index.html)　／　[運河から星空へ・16秒](guide/library/air_v043/Light.mp4)　／　[24枚の素材と検証記録](resources/air/README.md)

`Astrafora.exe --hues` で灯りが水に映る運河へ。撮影位置は静止した状態で開きます。**Y** で風や水面を動かせます。**Ctrl + Shift + 0**（数字列）で水と空の筆致を入れたり外したりできます。旗の絵はそのままです。

| Ctrl + Shift と同時に押すキー | 視点 | キー | 視点 |
|---|---|---|---|
| F1 | 午後の川面 | F6 | 月の海、望遠 |
| F2 | 夕灯りの運河 | F7 | アズライト寮の双蛇 |
| F3 | 石橋と積雲 | F8 | クロノス寮の月と猫 |
| F4 | 杏色の夕雲 | F9 | イグニス寮の翼ある獅子 |
| F5 | 北の星の川 | F10 | 談話室の帳面 |

三寮のテクスチャは、カメラの位置、画角、出力画素数に合わせて高精細な段を読み込みます。新しい旗2枚は静止GLBにも収録。水面、雲、星雲、月は専用ビューアーの光と天候に合わせて描きます。画像生成やネット接続は再生時には不要です。

## 翼ある獅子をさがして

[観光ガイド別冊を開く](guide/library/ignis_v042/index.html)　／　[素材と貼り方](resources/ignis/README.md)　／　[撮影条件と検証](tools/ignis/README.md#翼ある獅子の織物-v042)

正面の盾から丸卓の帳面まで、イグニス寮に22枚の絵を使いました。前庭の横棒の下で布が風を受ける様子は `--weave` で起動できます。以下は数字列のキーを使う撮影用の固定視点です。散策へは Ctrl + 6、革装の第三巻へは Ctrl + 5 で移れます。

| Ctrl + Shift と同時に押すキー | 場所 | キー | 場所 |
|---|---|---|---|
| 1 | 前庭の寮旗 | 5 | 稽古と蜂蜜パンの貼り紙 |
| 2 | 玄関の金獅子 | 6 | 四人の卓に残る紺の帳面 |
| 3 | 緑の廊下の縦旗 | 7 | 木の扉にある小さな星 |
| 4 | 暖炉の緋布 | 8 | 花壇のそばの掲示板 |

絵は実行ファイルと静止GLBの両方に埋め込みました。ビルドには `resources/ignis/*.jpg` と Windows SDK の `rc.exe` を使います。原画の生成やネット接続は描画時に不要です。

## 夕暮れ、四人の卓

**Ctrl + 6** で、緑の廊下から談話室まで31.5秒の散歩を始めます。手前の椅子に誰かが稽古帯を掛けたまま。夕食の鐘が鳴るまでに、もう一局指せるでしょうか。

| 操作 | 起動引数 | 見どころ |
|---|---|---|
| Ctrl + 6 | `--lounge` | 緑の廊下、木の扉、四人の席へ。WASDか左ドラッグで途中から手動へ |
| Ctrl + 7 | `--lobbydoor` | 廊下から閉じた扉を見る。扉のそばで Space を押して出入り |
| Ctrl + 8 | `--loungeview` | 17時51分の談話室。窓枠の影と、暖炉の上の獅子 |
| Ctrl + 9 | `--promise` | 第30話を想定した手の届く距離。卓に残るカップの輪 |
| Ctrl + 0 | `--hearth` | 21時39分、火の照り返しを見ながら、薪がはぜる音を待つ |

[観光ガイド別冊・映像と連動する見取り図](guide/library/ignis_v041/index.html) ／ [印刷版](guide/library/ignis_v041/Lounge.pdf) ／ [配置・撮影と検証記録](tools/ignis/README.md#夕暮れ四人の卓-v041) ／ [室内の造形](source/common_set.hpp)

## 夕方の稽古へ

**Ctrl + 1** で、アルヴィナの部屋から第10話の訓練場まで歩きます。窓に見える学園を背にして廊下に出たら、階段を一つ下りて、寮母室の裏から玄関へ。外出簿の横に、前庭に沿って進む緑の廊下ができました。外から玄関を入った人にとって左が訓練場、右が大食堂です。

| 操作 | 起動引数 | 見どころ |
|---|---|---|
| Ctrl + 1 | `--practice` | 夕方の連続撮影。約2分で鏡の奥の更衣室まで。WASDか左ドラッグでその場から手動へ |
| Ctrl + 2 | `--junction` | 受付横から緑の廊下へ。朝の景色。両扉に近づき、Spaceで開閉 |
| Ctrl + 3 | `--mirror` | 奥の金の輪から、鏡に映る背後の扉を見る |
| Ctrl + 4 | `--reverse` | 夕日の帯を横切るように扉を振り返る構図 |
| Ctrl + 5 | `--volume` | 午後に借りた二冊。窓辺の台に金の星を押した革装丁の第三巻 |

入口から正面の鏡に向かって右に抜け、赤い敷物に沿って左へ。板壁の切れ目を右に折れると更衣室です。第三巻の有無は、第10話のどのカットを撮るかで切り替えます。通常の移動や朝の場面では台の上に花瓶だけが残ります。

[間取り、試写と印刷用の図面、検証記録](tools/ignis/README.md#夕方の稽古へ-v040) ／ [訓練場の造形](source/practice_set.hpp) ／ [通れる範囲](source/practice_plan.hpp) ／ [撮影・動線と視線の検証](source/practice_walk.hpp)

## 玄関をひらく朝

**Ctrl + E** で、アルの窓から朝の通学路へ。4階の私室を出て、階段と渡り廊下を通り、外出簿を横目に玄関の扉を開けます。敷物に朝の光が差し、前庭の水音が近づきます。噴水の前で一度振り向き、坂を抜けて石段を下ります。最後は道の中央を歩いて蜂蜜パンの店まで行けます。全編約2分4秒。扉を見たいときは試写の57秒から、噴水は1分7秒から。

| ビューアー | 起動引数 | 見どころ |
|---|---|---|
| Ctrl + E | `--morning` | 朝7時21分の通学。WASDか左ドラッグでその場から手動へ |
| Ctrl + P | `--porch` | 玄関の内側。Spaceで両扉を開閉。閉じるときは敷居の上で止まると、離れるのを待つ |
| Ctrl + Q | `--encounter` | 第4話の石段。欄干の黒猫と目が合う位置に立つ。普段の石段に戻るにはCtrl + EかHome |
| Ctrl + F | `--ignis` | 夕方の歓迎会。広間から食堂へ折れ、バルコニーへ |
| Ctrl + U ／ Ctrl + N |  | 同寸のアルとレティシアの部屋。双方の個室から玄関、前庭へも歩ける |

玄関正面には四人が立ち話をしても人の流れを塞がない場所を空けました。噴水、腰掛け、掲示板、外出簿と時刻は今回の演出案です。第4話の黒猫は、設定画の金の瞳と鈴の意匠を立体にした静止ポーズです。自動の通学には現れません。人物、猫の歩行や跳躍、鳴き声、鈴の音、カメラの足音は入れていません。

手動移動の範囲は寮内の既存経路、前庭の中央部、石段、パン屋までの道の中央です。敷地全体の衝突判定は未実装です。静的GLBは閉じた扉と前庭の造形を収録し、動く水面と光、音、撮影時だけの黒猫は専用ビューアーで表示します。通常の天候ファイルには扉と黒猫の状態を保存しないため、この二つを含むカットは上のキーか専用の撮影コマンドで呼び出します。

[試写と音の比較、検証記録](tools/ignis/README.md#市街版-v039-で撮影する) ／ [玄関と前庭](source/ignis_court.hpp) ／ [黒猫](source/ignis_cat.hpp) ／ [撮影経路](source/departure.hpp)

## イグニス寮　ふたつの鍵と帰り道

**Ctrl + F** でアルヴィナの私室から第5話の歓迎会へ。窓の向こうに学園が見えます。無記名の扉を出て、4階から3階へ20段。渡り廊下を抜けて寮母室の裏から獅子の玄関に回り、先輩に出会う場所で折り返します。大食堂を左へ曲がり、暖炉を過ぎたところでバルコニーへ出ます。約98秒。最後はそのまま自由に歩けます。

| 操作 | できること |
|---|---|
| Ctrl + U ／ Ctrl + N | アルヴィナ ／ レティシアの私室で手動開始。朝7時21分、扉の内側の同じ位置と画角 |
| Ctrl + F | 夕方6時29分ごろから自動で撮影。途中で移動や視線の操作をすると、その場で手動へ |
| WASD ／ Shift ／ 左ドラッグ | 水平移動 ／ 早歩き ／ 視線。階段は目の高さを滑らかに補間 |
| Space | 二人の扉の近くで開閉。廊下側へ開くので、戸板の進路に立っていたら少し離れる |
| Ctrl + H ／ Ctrl + O ／ Ctrl + M | ヘッドホンとステレオの切替 ／ 反射と遮蔽の切替 ／ 消音切替 |
| Home | 寮内の操作を終えて全景へ。従来の通学路や白猫喫茶にも切替可能 |

5棟とも26室 × 4層。壁の中心から中心まで3.6 × 5.6 mの個室が520室あり、500人で暮らす想定なら各階で1室を転室や修繕に使えます。全員が同じ広さの部屋で、家柄による区分はありません。二人の窓、扉、壁、寝台の寸法を共通にし、アルは机の書き付けと緑の鞄、レティシアは天蓋と礼装の箱で描き分けました。

[間取り・混雑の検討と試写の作り方](tools/ignis/README.md) ／ [壁と家具](source/ignis_set.hpp) ／ [通れる範囲](source/ignis.hpp) ／ [撮影経路と検証](source/ignis_study.hpp)

**撮影できる範囲**　E棟の隣り合う二室と、そこから廊下・階段・玄関を経て食堂とバルコニーまで。v039で前庭と石段、v040で訓練場と更衣室、v041で談話室、v046で寮母室から住棟側の廊下まで、v047で食堂から厨房までをつなぎました。v048では厨房の作業台を組み直し、二筋の排水溝に向かって石床を傾けました。ほかの個室、寮母の私室、浴室などは今後の範囲です。人物と靴音は入れていません。個室の鏡は金属調の仮表現です。談話室の炎は形と光が揺れます。静止GLBは扉を閉じた形状で、時刻・音・開閉・移動はビューアーで扱います。

## 白猫喫茶の朝

**Ctrl + I** で、通学路から店の奥へ進む18秒のカットを再生します。緑の扉の白猫が目印です。天球図の前を過ぎたら、窓の外の小鳥と、手前のカップの音を聴き比べてください。再生後もそのまま店内を移動できます。

| 操作 | 白猫喫茶での動き |
|---|---|
| Ctrl + I | 朝6時17分ごろ、通りから自動で入店。消音から始めた場合はヘッドホン用の立体音響を選択 |
| Ctrl + K | 扉の前から手動で開始。Space で開け、正面を向いたまま W を押すと店内に入ります |
| Space | 扉の正面で開閉。内側からは入口の敷物の奥まで一歩離れると開けられます |
| W A S D、左ドラッグ | 前後左右に移動、視線を変更。Shift を押しながら移動すると低速。ホイールで画角変更 |
| Ctrl + O ／ Ctrl + H | 建物の影響 ／ ヘッドホン立体音響を個別に切替 |
| Ctrl + L ／ Home | 入店カットを再生 ／ 店内の移動制限を解除して屋外の初期視点に戻る |

この移動モードは店先の踊り場と客席側の通路に限ります。調理場、カウンター内、上階、街全体を対象とした衝突判定は含みません。扉と窓は同じ室内を映し、店内からは実際の街路を描きます。自動撮影中に移動や左ドラッグを始めると、そこから手動に移ります。通常の自由撮影中に店の前を通るだけでは開閉しません。音声装置がない環境では、手動の移動か書き出した動画を使ってください。

### 見取り図と音

| 再生位置 | 画と音 |
|---|---|
| 0〜4秒 | 入口の外で小鳥が鳴き、1.43秒に小鈴。3.83秒ごろ敷居を越えます |
| 4〜8秒 | 敷物の上を進み、5.71秒に閉まり始めた扉が7.06秒で閉じます |
| 8〜12秒 | カウンターのポットの脇で8.93秒に茶器が鳴ります |
| 12〜18秒 | 店内から振り返ると、13.5秒に外の小鳥、15.25秒に窓際のカップが聞こえます |

- [室内の座標と動線](source/visit.hpp)は店の正面左の扉と各窓を共通の面で扱います。間口9.94 mの1階に、奥行き約5.42 m、高さ約3.26 mの範囲を割り当てました。外観の台帳を維持し、奥の残りと上階は未設計です。カウンター、天球図、三卓と入口の意匠は今回の美術案です。物語の確定設定には加えていません。
- [客席と扉](source/parlour.hpp)はこの住所専用です。[室内の描画](renderer/parlour.cuh)では近くの物による陰り、灯りの反射、窓から差す光を扱います。室内の日差しは演出用に方向を決め、明るさには空の時計を使います。作り込んだ室内と動く扉はビューアー用です。市街の静止GLBには収録していません。
- [室内の反射](renderer/sound.hpp)は、聞き手から床・天井・左右壁・窓・棚までの往復距離で近似しています。敷物に立つと床の反射が和らぎ、戸口を開けると入口側の反射が弱まります。材質は聴感に合わせた設定です。音源ごとに反射経路を追う計算や建材の実測値は使っていません。
- 既存の小鈴、陶器、小鳥、風を使いました。撮影者の足音は付けていません。食器音は客の気配を示す音で、人物や食器を動かす芝居は含みません。閉店後の試験では小鈴と食器を止め、消灯した窓際から通りを見ます。

### 入店カットの書き出し

ビルド手順で `$exe` を用意し、未使用の出力先を指定します。映像・音声・見取り図は同じ撮影時刻を使います。比較ページには48 kHzのステレオ音声2本と432コマ分のカメラ位置、画角、扉の開きを埋め込みます。映像の付いたページを渡すときは `visit.mp4` も同じ場所に置きます。

```powershell
$out = './tmp/salon_r01'
$frames = './tmp/visitfilm_r01'
& $exe --visitcheck | Out-String
if ($LASTEXITCODE) { throw 'Visit check failed' }
& $exe --visitwav $out | Out-String
if ($LASTEXITCODE) { throw 'Visit audio failed' }
& $exe --visitfilm 1280 10 $frames | Out-String
if ($LASTEXITCODE) { throw 'Visit film failed' }
ffmpeg -n -nostdin -v error -framerate 24 -i "$frames/%d.png" -i "$out/visit_city.wav" -i "$out/visit_direct.wav" -map 0:v:0 -map 1:a:0 -map 2:a:0 -c:v libx264 -pix_fmt yuv420p -crf 15 -c:a aac -b:a 256k -metadata:s:a:0 "handler_name=City HRTF" -metadata:s:a:1 "handler_name=Direct HRTF" -disposition:a:0 default -disposition:a:1 0 -movflags +faststart "$out/visit.mp4"
if ($LASTEXITCODE) { throw 'Visit encode failed' }
python -B -X utf8 tools/headphones.py --visit $out "$out/index.html"
if ($LASTEXITCODE) { throw 'Visit comparison failed' }
```

構図を試す場合は `--visitquick 896 5 tmp/inside_r01` で1秒ごとの18枚に加え、昼のカウンター、夕方と閉店後の窓辺、客席側とカウンター側からの室内を確認できます。

## 扉の向こう、石橋の下

ヘッドホンを着けて **Ctrl + J** を押すと、白猫喫茶の前に立ちます。窓の隣の緑の扉が開くのを待ってみてください。12秒のあいだに、室内の同じテーブルで同じカップを三度置きます。二度目だけ、開いた入口を通って音が届きます。

| 操作 | 変化 |
|---|---|
| Ctrl + J | 12秒ずつ、白猫喫茶 → 天球儀工房の角 → 石橋の下の順に試聴。押すたびに次の場所へ移ります。消音中から始めるとヘッドホン用の立体音響を選びます |
| Ctrl + L | 直前の試聴を同じ時刻・視点・音でやり直します |
| Ctrl + O | 位置や発音の時刻を保ったまま建物の遮蔽、入口からの回り込み、橋と室内の響きを切り替えます。初期状態は有効です |
| Ctrl + H | 方向を耳に伝える処理を切り替えます。通常ステレオでも建物の影響が残ります |
| Ctrl + M | 消音。三つの試聴中はその場で終了します |

音響の処理は自由移動でも有効です。通常の撮影で店の前を通っても、カップや小鈴は鳴りません。**Ctrl + B → Ctrl + T** で従来の店先試聴を含む通学路を歩くと、小鈴に合わせて扉が開き、室内のカップが一度、小さく聞こえます。来客の間隔は撮影者の位置と独立しています。営業時間外は鳴りません。撮影者の靴音は引き続きありません。

### 三つの聞きどころ

| 時間 | 場所 | 何を比べるか |
|---|---|---|
| 1.20、5.58、9.35秒 | 白猫喫茶 | 定点でカップを比較。4.24秒に鈴と開扉が始まり、7.72秒までに閉じます |
| 1.05、5.06、9.44秒 | 天球儀工房の角 | 正面から離れて側壁の裏へ回り、再び戻ります。小鳥の位置は固定です |
| 1.42、5.56、9.49秒 | 石橋の下 | 南側のアーチを通り抜けます。水の音に重なる短い反射、橋を出たときに戻る風を聴きます |

試聴ではきっかけを比べやすい間隔に揃えました。カップは [既存のカップと受け皿](renderer/foley.hpp) の一つ目、鈴は [店先の候補](resources/sound/shopfront_v002/試聴.html) です。新たな音素材の生成や追加の課金はありません。

### 音が届く経路

- [建物の位置と形](renderer/acoustics.hpp) は描画用の台帳にある14,566棟から取ります。壁の向きに合わせた箱を階層化し、音源から耳までの線分が箱を横切る長さに応じて音量と高域を抑えます。同じ室内の2点の間には壁を置きません。外壁の角を一つ回れるときは、両側の経路がほかの建物に遮られないか確かめ、角から届く成分を近似します。
- 白猫喫茶の入口では、扉の開きに応じて音の届く方向が実際の入口へ移ります。[映像](renderer/light.cu) では木の扉と金具に当たる視線を蝶番の周りで回転させ、開いた部分からは隣の窓と共通の室内を描きます。静止GLBには動作を含めません。扉は正面側の近景用で、室内へ歩いて入る機能や人物の動きはありません。
- 石橋は [描画用の二つのアーチ](source/project.hpp) と同じ寸法を使い、橋床と中央の橋脚を区別します。南の橋台の中にあった水音をアーチ下の水面へ移しました。[初期反射と残響](renderer/sound.hpp) は頭上までの距離と橋の端からの位置に合わせて変化します。風と雨の音も橋の下や屋内では弱まります。
- 建物の判定範囲は台帳の外壁から軒高までです。屋根や小物の形、複数の角を回る音、全ての扉や窓、壁材別の吸音は扱いません。反射は演出用の近似で、二つの耳への方向処理にはv035と共通のSteam Audioを使います。遮蔽なしの比較にも距離減衰・街路の短い響き・新しい水音の位置は残します。

### 映像と音の書き出し

ビルド手順で `$exe` を用意し、新しい出力先を選びます。検査は出力装置へ無音を流します。作成した `index.html` は音声を埋め込んでいるので単体で試聴できます。6本のWAVは48 kHzステレオ。両方ともヘッドホン用の立体音響で、同じ時刻・同じ音源を使い、建物と橋の効果だけを切り替えます。

```powershell
$d = './tmp/echo_r01'
$film = './tmp/echo_film_r01'
& $exe --echocheck | Out-String
if ($LASTEXITCODE) { throw 'Echo check failed' }
& $exe --echoes $d | Out-String
if ($LASTEXITCODE) { throw 'Echo audio failed' }
python -B -X utf8 tools/headphones.py --echoes $d "$d/index.html"
if ($LASTEXITCODE) { throw 'Echo comparison failed' }
```

映像も付けるときは以下を実行します。事前に構図だけを見る場合は `--echoquick 640 3` と別の出力先で1秒ごとの画像を確認できます。

```powershell
& $exe --echofilm 960 7 $film | Out-String
if ($LASTEXITCODE) { throw 'Echo film failed' }
foreach ($id in 'cafe','corner','arch') {
    ffmpeg -n -nostdin -v error -framerate 24 -i "$film/$id/%d.png" -i "$d/$($id)_city.wav" -i "$d/$($id)_direct.wav" -map 0:v:0 -map 1:a:0 -map 2:a:0 -c:v libx264 -threads 3 -preset medium -pix_fmt yuv420p -crf 15 -c:a aac -b:a 256k -metadata:s:a:0 "handler_name=City HRTF" -metadata:s:a:1 "handler_name=Direct HRTF" -disposition:a:0 default -disposition:a:1 0 -movflags +faststart "$d/$id.mp4"
    if ($LASTEXITCODE) { throw "Echo movie failed ($id)" }
}
```

## 耳を澄ます通学路

ヘッドホンを着け、起動後に **Ctrl + H → Ctrl + B → Ctrl + T** の順に押します。寮から橋へ向かい、12秒ごろに蜂蜜パンが木の台に置かれ、19.3秒ごろに白猫喫茶の鈴が二度鳴ります。カメラに足音は付きません。

| 操作 | 聴き方 |
|---|---|
| Ctrl + H | ヘッドホン用の立体音響と通常ステレオを切り替えます。消音中は音が入ります。再生中は約60ミリ秒かけて切り替わります |
| Ctrl + B | 看板の木枠・鉄輪と入口の鈴の試聴を切り替えます。通常の環境音には含めません |
| Ctrl + T | 今の聴き方と店先の試聴設定を引き継いで、朝の通学路を初めから歩きます |
| Ctrl + M | 消音と再生を切り替えます。消音時に店先の試聴を終了し、立体音響の選択は保持します |

初期状態は通常ステレオを選択して消音。立体音響ではカメラの位置を耳に、レンズの向きを顔の向きにします。小鳥や看板、木の台、入口の鈴など最大24音と、パン窯、岸辺の水音を個別に処理します。距離で音量と高域を落とし、[Steam Audio の頭部伝達関数（HRTF）](https://valvesoftware.github.io/steam-audio/doc/capi/guide.html)で方向に応じた左右の耳への届き方を計算します。風と雨は周囲に広がる音として維持します。

前後や上下の聞こえ方には耳の形や機器による個人差があります。比較時は機器側の仮想サラウンドを切ってください。顔の向きはビューアーの操作に連動します。街路の短い反響は従来と共通です。v035の比較用書き出しでは建物の遮蔽を使いません。v036では上の三場面で遮蔽と反射を聴き比べられます。

### 同じ時刻での聴き比べ

ビルド後、実行ファイルを `$exe` に指定し、未使用のフォルダ名で実行します。`--headcheck` は出力装置へ無音を送ります。`--headphones` は通常ステレオと立体音響を同じ位置・時刻で録り分けます。試聴ページには6本のWAVを埋め込みます。通常版と立体音響版は同じ音声時計の同じサンプルから再生し、音量を交差させます。外部通信は不要です。

```powershell
$d = './tmp/headstudy_r01'
& $exe --headcheck | Out-String
if ($LASTEXITCODE) { throw 'Headphone check failed' }
& $exe --headphones $d | Out-String
if ($LASTEXITCODE) { throw 'Headphone export failed' }
python -B -X utf8 ./tools/headphones.py $d "$d/index.html"
if ($LASTEXITCODE) { throw 'Headphone page failed' }
```

`index.html` を開き、再生しながら画面上部で聴き方を切り替えます。時刻のボタンを押すと、その音の少し前から聴けます。方角と店先の比較では、音の名前と位置を隠して耳だけで試すこともできます。

- **蜂蜜パンの通学路** は店先の試聴を入れた24秒。既存の通学路の映像があれば下の手順で添えられます。
- **音の方角と距離** は18秒。同じ木の音と小鳥の声を2秒ずつ、正面、右、背後、左、斜め上、斜め下の順に耳から3 mで鳴らします。続けて正面の1 m、4 m、12 mを比べます。
- **店先の三つの音** は12秒。比較用に風と発音時刻を固定します。木枠が1.52秒、鉄輪が6.27秒、小鈴が9.03秒です。

映像を添える場合は、[通学路の環境音](#通学路の環境音)の `--walkfilm` から作った24秒の通学路の動画を `$picture` に指定します。前の動画の映像のみを再利用し、音声トラックを立体音響、通常ステレオの順に付けます。ページ内では動画の音を消してWAVを再生します。

```powershell
ffmpeg -n -nostdin -v error -i $picture -i "$d/walk_hrtf.wav" -i "$d/walk_stereo.wav" -map 0:v:0 -map 1:a:0 -map 2:a:0 -c:v copy -c:a aac -b:a 256k -metadata:s:a:0 "handler_name=Headphones (Steam Audio)" -metadata:s:a:1 "handler_name=Stereo" -disposition:a:0 default -disposition:a:1 0 -movflags +faststart "$d/walk.mp4"
if ($LASTEXITCODE) { throw 'Headphone movie failed' }
```

## 店先の音を聴き比べる

[耳だけで聴く](resources/sound/shopfront_v002/試聴.html)を開くと、三つの音を A・B・C の順不同で再生できます。その下で同じ通りを同じ風で通る12秒を聴き比べられます。メモはページを閉じるまで手元にだけ残ります。

| 操作 | 聞こえるもの |
|---|---|
| Ctrl + B | 店先の試聴を開始。消音中なら環境音も入ります。もう一度押すと試聴だけが終わり、直前の音の余韻を残して通りに戻ります |
| Ctrl + B を入れてから Ctrl + T | 同じ朝を初めから約24秒歩きます。19.3秒付近で白猫喫茶の入口の小鈴が二度鳴ります。看板はその場所に風が吹いたときにだけ聞こえます |
| Ctrl + M | すべての音を切ると試聴も終了します。もう一度押すと通常の環境音に戻ります |

通常の通りでは、窓越しの食器音と、同じ素材を流用していたパン屋の瓶の音を止めました。従来の看板のきしみとカップ4音は[音素材の一覧](resources/sound/index.html)に残しています。店内を歩ける段階で、カップを受け皿に置く音、珈琲を淹れる音、厨房の音を改めて検討します。

試聴時は蜂蜜パンの店の木枠と白猫喫茶の鉄輪に別々の風の値を使います。白猫喫茶の入口は扉の上端に音を置き、店から5〜14 mで距離による減衰を強めます。営業時間は旧版の食器音の時刻を仮に引き継ぎ、5時06分を過ぎてから18時24分まで。一度の来客に鈴の二打をまとめ、初回以後は実時間で70〜160秒ごとに来客の機会を設けます。時計やカメラを止めても音の時間は進みます。v036で扉が開くようになりました。来客の姿はまだありません。

[編集記録](resources/sound/shopfront_v002/edits/index.json)で素材の由来と切り出し位置を確認できます。[ビルド時の処理](tools/shop_sounds.py)で3点の照合値を確かめてモノラルにまとめ、試聴用に実行ファイルへ埋め込みます。通常の撮影には使いません。原音と編集版はステレオのまま保持します。

## 雨を運ぶ風

微風では蜂蜜パンの店の縞庇がほんの少し膨らみます。通りに風が入ると三角旗の先が持ち上がり、白猫喫茶の吊り看板が遅れて傾きます。運河には細かい波が立ち、その下に大きなうねりが残ります。風が弱まっても舟はしばらく揺れます。

| ビューアー操作 | 確認できること |
|---|---|
| Ctrl + R | 縞庇、三角旗、白猫喫茶の看板、舳先のもやい綱、石橋と水面の順に移動。各カットで同じ雨の32分30秒に空を固定し、風と水の時計を1.25秒から再生します。選んだ風のモードを引き継ぎます |
| Ctrl + G | 自然風 → 微風 → 強風 → 旧版 → 自然風。初期設定の自然風は、通学路の雨と日周再生の両方で天候に追随します。微風と強風は、雨量や光を保って比較するための設定です。左上の数値は視点付近の相対的な強さ（0〜100）です |
| Y | 風と水の時計を停止／再開。止めて Ctrl + G を押すと、同一の瞬間を比較できます |
| Ctrl + M | 風、雨、岸辺の音を切替。看板の試聴は Ctrl + B。初期状態は消音です。撮影カメラの靴音はありません |
| Shift + ↑ | Ctrl + R の直後なら、1回で実時間、2回で1秒につき気象1分に進めます。雨雲の動きと風の変化を一緒に確認できます |
| Shift + P ／ Shift + M | 気象の撮影記録を保存／呼び出し。新しい記録には風のモードを含めます。旧版の記録は従来の6秒周期で開きます |

[地上の風](renderer/squall.hpp)は雲と同じ西から東へ、空のシードに応じて強弱を変えながら通りを渡ります。雲量と降水強度はその場所の気象格子から読みます。雲の縁から風が強まることも、降雨中に風だけが弱まることもあります。空の時刻と風の秒数を分けているので、雲を固定したまま風を待てます。

旗や庇の固定端、看板の支点を保ち、Jolt であらかじめ計算した動きの振幅と再生位置を調整します。街路樹は根元を固定し、鉢植えの近景モデルは通学路の風を共有します。雨の傾き、庇から離れる雫、煙突の煙にも反映します。水面の細かい波、大きな波、係留船の順に風への反応を遅らせます。水の蓄積、排水、路面を流れる落ち葉は従来の気象計算を使います。建物ごとの風の通り道や渦は未計算です。

風音と波音には既存の合成音を使います。集音位置の風と、店や水辺で音を生む風を分けました。雨は日周再生を離れた雨天の構図でも聞こえます。

### 風を撮影する

ビルドした実行ファイルを `$exe` として、市街リポジトリ直下で実行します。出力先は未使用の名前にします。

```powershell
& $exe --gustcheck ./tmp/gustcheck_r01 | Out-String
& $exe --gustfilm 0 192 1152 6 ./tmp/gust_front_r01 | Out-String
if ($LASTEXITCODE) { throw 'Wind film failed' }
ffmpeg -n -framerate 24 -i ./tmp/gust_front_r01/%d.png -f s16le -ar 48000 -ac 2 -i ./tmp/gust_front_r01/street.s16le -c:v libx264 -crf 16 -pix_fmt yuv420p -c:a aac -b:a 256k -movflags +faststart ./tmp/gust_front_r01/front.mp4
```

[撮影と検証](renderer/gust_study.hpp)の `--gustfilm` は風モード、1カットのコマ数、横幅、サンプル数、出力先を受け取ります。24 fps の5カット分のPNG、各カット冒頭の撮影記録、48 kHz・16ビットのステレオ音声を出力します。0 は気象6分30秒から40分間の雲の通過を追います。1（微風）と2（強風）は同じ雨と同じ時計での比較用です。3 は従来の揺れです。比較には両方を96コマ、幅864、5サンプルで撮影しました。

## 通学路の環境音

秋の朝、アルが毎日食べている蜂蜜パンを売る店の前を通ります。撮影者の靴音は入りません。三枚目の板にひとつめのパンが載ると、パンの薄皮が冷める音がかすかに聞こえます。

[通学路の音ライブラリ](resources/sound/index.html)から、合成音35点とElevenLabsの編集版13点を場所・音の名前・制作元で探せます。[音素材の追加方針と出典](resources/sound/README.md)も参照してください。

**音素材の候補**　[原音と編集版を聴く](resources/sound/morning_v001/試聴.html)　／　[生成条件](resources/sound/morning_v001/manifest.json)　／　[切り出し位置・音量調整・照合値](resources/sound/morning_v001/edits/index.json)

ElevenLabsで煉瓦窯の薪、朝のクロウタドリ、湿った石畳を踏む革靴を個別に作りました。3本の原音は44.1 kHzのステレオMP3です。編集用のWAVは原音から48 kHz・24ビットに変換し、薪の強い破裂音を抑え、鳥はひと節にまとめました。革靴は4歩の指定に対して、8歩と末尾に短い接地音が入りました。最後の音は単発素材から外し、8歩を各0.46秒で切り出しました。人物や左右の足への割り当ては未定です。この朝の10点はビューアーも本編の書き出しも読み込みません。

| 操作 | 聞きどころ |
|---|---|
| Ctrl + T | 音を入れて「蜂蜜パンの通学路」を最初から再生。約24秒で白猫喫茶の先に着きます |
| Ctrl + M | 音の入／切。起動時は消音。カメラを手で動かしても、店や水辺に音が残ります |
| Y | カメラと街の時計を停止／再開。立ち止まっている間もその場の環境音は続きます |
| Shift + T | 一日の八つの構図を順に呼び出します。音を入れたまま二つ目の窯、三つ目の煙突、八つ目の深夜を聴き比べられます |
| H | 案内の表示／非表示 |

**二つの朝**　通学路は朝6時6分15秒ごろからの等速の一続きの撮影です。看板の下を通り、布が擦れたあとに、パンが木に触れる柔らかな音。白猫喫茶の前を過ぎて石橋へ向かいます。「煙突の向こう」は前作「朝の窯」の6カットに音を付けた28秒です。窯に火を入れる前から夕方まで時間を縮めています。薪がはぜるのは火のある間だけ。朝の売り台の近くで聞こえるかすかな音は焼きたての皮が冷める音です。

**音の設計**　アルが毎日食べることは作者の説明によります。訪れる時刻、足取り、音色、手元の芝居は試案です。[効果音](renderer/foley.hpp)は手元の計算で作り、[音の位置と響き](renderer/sound.hpp)はステレオの左右の音量差と時間差、距離による減衰、高音の吸収、通りの短い反響で表現しました。窯の火と板の品出しは[店の時刻表](renderer/baking.hpp)、風雨は日周再生中の気象を参照します。鳥は時刻に応じて鳴らす演出です。従来の `--sound` は遮蔽を含めず、v036のビューアーで建物の遮蔽を適用します。

[通学路のカメラ](renderer/footway.hpp)は街の音を聴く位置と向きを決めます。通学路の移動撮影、手動飛行、自動経路、舟、WAVの書き出しで、カメラの移動に伴う靴音は発生しません。街の音が鳴る時刻や場所もカメラの移動から独立しています。v031の足取りを含む音は旧タグから再現できます。移動操作で散歩を外れたら Ctrl + T で最初から再生できます。背面に回ると音を絞り、散歩中の自動移動を止めます。音声デバイスが使えないときも画面は動きます。自由視点での効果音の進み方は実時間で、撮影記録には音の位相は入りません。作品として同じ音を繰り返すときは、下の手順でWAVを使ってください。静止GLBは従来どおりです。

### 音付きで撮影する

ビルド手順で `$exe` を用意し、出力先は毎回別の空き名を選びます。`--sound` は通常の `walk.wav` と `oven.wav`、比較用の `street_base.wav` と `street.wav` を書き出します。下の例では4本のWAV、映像と[鑑賞ページ](tools/listen.html)を同じフォルダにまとめます。元の動画がある場合は `--bakefilm` による再撮影を省き、その動画の映像トラックをそのまま使えます。

```powershell
$d = './tmp/sound_r01'
$walk = './tmp/walk_film_r01'
$oven = './tmp/oven_film_r01'
& $exe --soundcheck | Out-String
if ($LASTEXITCODE) { throw 'Sound check failed' }
& $exe --sound $d | Out-String
if ($LASTEXITCODE) { throw 'WAV failed' }
& $exe --walkfilm 1280 12 $walk | Out-String
if ($LASTEXITCODE) { throw 'Walk failed' }
& $exe --bakefilm 1152 8 $oven | Out-String
if ($LASTEXITCODE) { throw 'Oven failed' }
ffmpeg -n -nostdin -v error -framerate 24 -i "$walk/%d.png" -i "$d/walk.wav" -c:v libx264 -threads 4 -preset medium -crf 15 -pix_fmt yuv420p -c:a aac -b:a 256k -movflags +faststart "$d/蜂蜜パンの通学路.mp4"
if ($LASTEXITCODE) { throw 'Walk mix failed' }
ffmpeg -n -nostdin -v error -framerate 24 -i "$oven/%d.png" -i "$d/oven.wav" -c:v libx264 -threads 4 -preset medium -crf 16 -pix_fmt yuv420p -c:a aac -b:a 256k -movflags +faststart "$d/煙突の向こう.mp4"
if ($LASTEXITCODE) { throw 'Oven mix failed' }
Copy-Item -LiteralPath "$walk/96.png" -Destination "$d/lane.png"
Copy-Item -LiteralPath "$oven/252.png" -Destination "$d/flue.png"
Copy-Item -LiteralPath ./tools/listen.html -Destination "$d/朝の音をたどる.html"
```

`--walkquick 640 4 ./tmp/walk_test_r01` なら、散歩の各秒を1枚ずつ試写できます。`--sound` は映像を描かずにその日の天気と店の時刻表から音を再構成します。WAVは48 kHz、16ビット、2チャンネルです。この書き出しにはレンダラーの合成音だけを使います。

## 蜂蜜パンの朝

イグニス寮から石橋へ向かう通学路、煮込み食堂の向かいにある一軒です。秋のある朝、白い花越しに窯の火が見えます。屋根から煙が引くころに生地を入れ、やがて四枚の板が蜂蜜パンでいっぱいになります。売れたあとには、丸く残った粉とわずかなパンくず。夕方の最後のひとつまで同じ一日をたどれます。

| 操作 | 見えるもの |
|---|---|
| Shift + T | 初回は秋の翌朝4時15分に移って停止。押すたびに窯、煙突、蜂蜜パン、通学路、客足が引いた台、夕方、深夜へ。各カットで基準日の時刻と天候を復元 |
| Y | 再生と停止。湯気の動きをゆっくり見るには停止中に Shift + Space を3回押して実時間に設定し、Y で再生 |
| Shift + Delete | 日周再生で、時刻とカメラを保ったまま店の営みを切り替え。停止中の比較がおすすめ |
| Shift + F4 | 日付、時刻、空を保ったまま店先へ。Shift + ← ／ → で前日・翌日を比較 |
| Shift + P ／ Shift + M | 撮影条件を記録 ／ 呼び出し。店舗を有効にした記録は `ASTRAFORA_RAIN_030`。v029の記録は従来の店頭を復元 |

**美術案**　都市設計案の「蜂蜜パンの店」と、建築史案「手すりを見上げてから、振り返る」を手掛かりにしました。二階の手すりにある四つ葉が、店の粉の型と瓶のラベルにも使われたら、という提案です。窯の位置、品ぞろえ、火入れの時刻、売れ方も今回の演出です。原稿・設定資料と他のパン屋には手を加えていません。

**一日の組み立て**　[窯の熱と品出し](renderer/baking.hpp)は、暦日から三回の火入れと買われる順を再構成します。熱の目安は0〜1。1分ごとに煉瓦が吸収する熱を計算し、0.84に達したら薪を焚くのをやめます。生地が受け取った熱の積算値が25になると焼き上がります。朝は冷えた窯から始め、二番窯と三番窯には余熱を持ち越します。熱量と時間は演出のための調整値です。煙は火入れ、湯気は板ごとの焼き上がりからの経過時間に合わせています。[煙と湯気](renderer/oven.cuh)は風下に曲がる立体の濃淡を手前の物体まで描き、湯気の見え方に湿度を使います。流体の物理計算は行いません。

**店先と室内**　[主店舗の品物](source/project.hpp)は台の36個、棚の42個、瓶の21枠、長パン10本を区別します。瓶は3色を6本ずつ。販売数に応じて既存の三角形を品物単位で描画対象から外し、影や反射にも同じ状態を使います。品物を手に取る人物や補充動作は省略しているため、早回しでは品物が一つずつ出入りします。[窯と作業台](source/rooms.hpp)はこの一軒の窓から見る専用の室内です。近くの室内、パンの焼き色や粉、炎、煙、湯気、在庫の変化はレンダラーで見る表現です。静止GLBの店先は従来の満載の状態です。

### 通学路の店を撮る

[鑑賞ページ](tools/bakebook.html)では八つの景色と同条件の新旧比較、売り台の20時点、28秒の映像を選べます。売り台の棒は撮影順で、間隔は不等です。棒の高さは四枚の板の蜂蜜パンだけを数えたものです。左右キーで移動できます。単独のHTMLは写真を含みません。下のビルド手順で `$exe` を設定してから、毎回未使用の出力先で撮影してください。

```powershell
$d = './tmp/oven_book_r01'
$f = './tmp/oven_film_r01'
& $exe --bakebook 1440 18 $d | Out-String
if ($LASTEXITCODE) { throw 'Bakery plates failed' }
& $exe --bakefilm 1152 8 $f | Out-String
if ($LASTEXITCODE) { throw 'Bakery film failed' }
ffmpeg -n -nostdin -hide_banner -loglevel error -framerate 24 -start_number 0 -i "$f/%d.png" -an -c:v libx264 -threads 4 -preset medium -crf 16 -pix_fmt yuv420p -movflags +faststart "$d/朝の窯.mp4"
if ($LASTEXITCODE) { throw 'Encoding failed' }
Copy-Item -LiteralPath ./tools/bakebook.html -Destination "$d/蜂蜜パンの朝.html"
```

[撮影・検査用コマンド](renderer/bakery_study.hpp)の `--bakequick 800 6 ./tmp/oven_quick_r01` は八つの構図だけを試写します。映像は6カット、毎秒24コマ。1秒ごとに撮影記録を残します。例として `& $exe --rainshot "$f/336.rain" 1152 8 ./tmp/rolls_r01.png` で移動撮影の最初のコマを再現できます。

## 街が眠るころ

秋の17時30分、通学運河の上から西を向いて始まります。夕暮れには、窓と街灯の光が両方とも川面に伸びます。食堂が閉まり、最後の家が眠ると、川面にはランタンと街灯の筋が残ります。起動時は2分で一昼夜。太陽と月の時計で、雨と路面の乾燥も日をまたいで進みます。

| 見どころ | 操作 |
|---|---|
| 運河に映る街灯 | Shift + F1 で運河へ。17時30分から Shift + . を7回押すと翌日0時30分 |
| 医務室の夜番 | Shift + F11 で西側の窓へ。二階の一窓に当直の灯りが残る |
| パン屋の仕込み | Shift + F4 で店先へ。午前4時前後に窓の奥が明るくなる。上階はまだ暗い |
| 雨上がりの路面 | Shift + C で喫茶店前から。わだち、食堂、雨樋などを順に巡る |
| 一週間の朝 | Y で止め、Shift + ← ／ → で時刻を保ったまま前日／翌日へ。再開は Y |
| 雲の条件 | Shift + X で別の空へ。Shift + U で初期水蒸気量を切り替え、0% で晴天 |
| 短い降雨の撮影 | 日周再生中に Shift + F12 で従来の気象時計の位置に固定。再度押すと暦から天候を復元 |

**夜番の根拠と演出案**　原作第22話には、門衛が医務室へ急報し、看護師が担架を持って駆けつける場面があります。夜勤の有無や部屋の指定はありません。今回は、この医務室に一人が残っているという仮定で、[医務室棟](source/buildings.hpp)の西面、中央から一つ南にある二階の尖頭窓を選びました。新しい建物や人物は加えていません。

[店と家の時刻](renderer/orbits.hpp)は、業種、家、階、窓の位置から決めます。日付による小さなずれがあります。深夜に全戸へ割り当てていた弱い室内灯と、建物ごとの終夜点灯を外しました。近くの室内、遠くの略画、窓から落ちる光、ガラスと水面の反射にも反映しています。消灯後も空や街灯の反射は残ります。雲底への照り返しと街の上空の霞は、時間帯に合わせて街全体で弱めます。個々の光を追跡して合計する計算は省きました。

### 晴れ間まで残る水

- [連続気象](renderer/forecast.hpp)は同じ空番号と撮影条件から同じ天候を復元します。日付の区切りをまたいで、11時間ごとに雨雲が通る機会をつくります。各3区間のうち少なくとも1区間を雨の降らない時間にする簡略モデルです。雨の中心時刻、幅、強さ、進行方向の傾きは毎回変わります。長期の降り続きや気温、植生の季節変化は対象外です。
- 街全体は幅50 mの格子で96 × 96区画、パン屋前の14.5 × 42 mは12.5 cmごとに116 × 336区画。6分ごとに雨量を積算し、中間を補間します。石の内部と表面にある水を分け、屋根からの流入、路肩への流れ、排水、わだちに残る水を計算します。広域の雨は地点ごと、精細な一区画の降水は通りの中央で代表します。
- 太陽高度と雲を通った光を使って水分を減らします。通りの建物の影は両側の軒高から近似します。運河付近の地面に残った水分と湿度の指標で朝霧の濃さを調整します。連続気象中の落ち葉は従来の短い撮影履歴の配置を保ち、濡れと浮き具合をその時の水量に合わせます。長期間の落ち葉の移動や、人が掃く様子は未実装です。
- 連続気象の撮影記録は `ASTRAFORA_RAIN_029`。空番号、湿度、日付、時刻、気象固定の有無、カメラなどを保存します。v028の記録は当時の消灯と天候のまま開きます。旧記録から連続気象へ移るには日周再生中に Shift + F12 を押します。

### 夜景帖と定点撮影

[夜景帖](tools/watchbook.html)では、宵から朝までの5地点、同じ午前2時45分での灯りの比較、午前6時15分の七つの朝を見られます。グラフはパン屋前の雨量と、表面と石の内部の水量の合計が0.05 mmを超えた区画の割合です。雨の目盛は短時間の表示で上端5 mm/h、週間表示で12 mm/h、面積の上端は100%です。定点映像は秋の17時30分から翌日11時30分の直前まで。視点の変更時も再生位置を保ちます。

次の例は未使用の出力先を指定し、ビルド済みの `$exe` を使います。映像の圧縮には FFmpeg を使用します。

```powershell
& $exe --watchcheck ./tmp/watchcheck_r05 | Out-String
if ($LASTEXITCODE) { throw 'Calendar tests failed' }
& $exe --watchbook 1440 18 ./tmp/watchbook_r01 | Out-String
if ($LASTEXITCODE) { throw 'Night plates failed' }
$d = './tmp/watchbook_r01'
$source = './tmp/watchcheck_r05/week.csv'
if (Test-Path -LiteralPath "$d/夜景帖.html") { throw 'Output exists' }
if (Test-Path -LiteralPath "$d/week.js") { throw 'Output exists' }
$rows = @(Import-Csv -LiteralPath $source | ForEach-Object { '['+$_.rain_mm_h+','+$_.damp_fraction+']' })
if ($rows.Count -ne 1681) { throw 'Incomplete calendar' }
[IO.File]::WriteAllText((Join-Path (Resolve-Path $d) 'week.js'), 'window.week=['+($rows -join ',')+'];')
Copy-Item -LiteralPath ./tools/watchbook.html -Destination "$d/夜景帖.html"
& $exe --watchfilm 0 648 1152 8 ./tmp/watchwater_r01 | Out-String
if ($LASTEXITCODE) { throw 'Night film failed' }
ffmpeg -n -nostdin -hide_banner -loglevel error -framerate 24 -start_number 0 -i ./tmp/watchwater_r01/%d.png -an -c:v libx264 -threads 4 -preset medium -crf 16 -pix_fmt yuv420p -movflags +faststart ./tmp/watchbook_r01/water.mp4
if ($LASTEXITCODE) { throw 'Encoding failed' }
& $exe --watchfilm 7 648 1056 6 ./tmp/watchtower_r01 | Out-String
if ($LASTEXITCODE) { throw 'Night film failed' }
ffmpeg -n -nostdin -hide_banner -loglevel error -framerate 24 -start_number 0 -i ./tmp/watchtower_r01/%d.png -an -c:v libx264 -threads 4 -preset medium -crf 16 -pix_fmt yuv420p -movflags +faststart ./tmp/watchbook_r01/tower.mp4
if ($LASTEXITCODE) { throw 'Encoding failed' }
& $exe --watchfilm 8 648 1056 6 ./tmp/watchstone_r01 | Out-String
if ($LASTEXITCODE) { throw 'Night film failed' }
ffmpeg -n -nostdin -hide_banner -loglevel error -framerate 24 -start_number 0 -i ./tmp/watchstone_r01/%d.png -an -c:v libx264 -threads 4 -preset medium -crf 16 -pix_fmt yuv420p -movflags +faststart ./tmp/watchbook_r01/stone.mp4
if ($LASTEXITCODE) { throw 'Encoding failed' }
& $exe --day 183.6211 2.75 7
& $exe --recall ./tmp/watchbook_r01/3_1695.rain
```

`--watchquick` は5時刻と灯りの比較を試写します。`--watchfilm` の引数は視点、総コマ数、横幅、サンプル数、新規の出力先です。夜景帖の時計は24 fps、648コマの27秒映像に合わせてあります。五つの時刻を並べた見本は、夜景帖のURLの末尾に `#plate` を付けて読み込むと表示できます。

## 二度目の夜明け（v028）

秋の17時30分、西向きの運河から始まります。窓明かりが川に伸びたら **Shift + F5** で東へ。19時半ごろ、山の上に丸い月が昇ります。**Shift + F3** で南を望むと、月は時計塔の上を通っていきます。日付を一日進めて同じ場所を見ると、月はまだ低いところにいます。

最初の速さでは2分で一昼夜。別のウィンドウを操作している間も日周再生が続きます。**Y** で止めるか、ビューアーを最小化すると休止します。描画が長く止まったときの経過時間は1コマ0.14秒までです。

| キー | 日周再生の操作 |
|---|---|
| Y ／ H | 再生と停止 ／ 操作表示の切り替え |
| Shift + Space | 毎秒12分 → 毎秒30分 → 毎秒5分 → 実時間の順に切り替え |
| Shift + , ／ Shift + . | 1時間戻す／進める。日付をまたいで停止 |
| Shift + ← ／ Shift + → | 時刻を保って前日／翌日へ移って停止 |
| Shift + Page Up ／ Page Down | 季節の基準日を切り替えて停止。月齢もその日の値に変わる |
| Shift + F1 ／ F2 ／ F3 | 運河から西へ ／ 石橋から東へ ／ 時計塔の上の南天 |
| Shift + F4 ／ F5 ／ F6 | パン屋の朝 ／ 東の稜線 ／ 学園の庭 |
| Shift + F10 | 中央時計塔の南面に寄る。四面の針は同じ時刻を示す |
| Shift + F8 ／ F9 | 現在地から月／太陽へ向いて停止。地平線の下なら視点を保つ |
| Shift + F7 | 夜空の撮影と日周再生を切り替える。日周再生に戻ったら Y で再開 |
| Shift + Home ／ Insert | 天体観測用の視点を巡る ／ 星見を使う。星座線は暗くなると見える |
| P ／ Shift + P ／ Shift + M | 写真と撮影記録を保存 ／ 記録だけ保存 ／ 記録を呼び出す |

**Shift + F1〜F6** と **Shift + F10** は日周再生中の時刻と天候を保ちます。従来の撮影モードから使うと秋の17時30分で停止します。**T** で手動の光に移り、**Shift + Y** で従来の星空の選択に移ります。

### 光と暮らしの仮設定

- [太陽と月の計算](renderer/orbits.hpp) は既存の真北、北緯51度、地方平均太陽時、1年365.2422日の撮影用暦を使います。日付0の正午を春分、秋の基準日182.6211を終える夜を満月の目安としました。月の周期を年始に巻き戻さないよう、日周再生では通算の日付を保存します。
- [NASAの地球資料](https://science.nasa.gov/earth/facts/)を参考に地軸の傾きを23.4度、[月軌道の解説](https://eclipse.gsfc.nasa.gov/help/moonorbit.html)を参考に軌道傾斜を5.1度とし、[国立天文台の月の満ち欠け](https://eco.mtk.nao.ac.jp/koyomi/wiki/B7EEA4CECBFEA4C1B7E7A4B1.html)にある平均周期29.530589日を採用しました。軌道は円で、交点は固定です。軌道の離心率、日月食、視差、大気差、潮汐は扱いません。
- [月面](renderer/firmament.cuh) の明暗境界は太陽の向きと球面の法線から決まります。模様は月の軸を基準にしました。画面で読めるよう太陽の見かけの直径を約1.38度、月を約2.18度に広げています。窓と水面も同じ空と雲を参照します。
- 夜明けには運河沿いの霧を増やします。主な影は一度に一方向です。日が沈んで直射光が消えてから、明るい月が出ているときだけ月の影が濃くなります。地平線すれすれでは影の計算に使う光の傾きに下限があります。
- [窓の灯り](renderer/window.cuh) は店の種類や家ごとに変わります。パン屋は4時ごろに仕込み、食堂は23時台まで営業する想定で、v028では一部の家は明かりを残します。v029では深夜に消灯します。中央時計塔の長短針は[既存の立体](source/buildings.hpp)を回します。静止GLBの針は従来の位置です。
- v028では上空の雲は通算日時で移流し、濃さも変わります。局所的な降雨・路面の水・乾燥・落ち葉は従来の0〜120分の履歴を使い、v028の起動時は空1450、水蒸気64%、84分の状態で固定しています。数日分の降雨や気温、季節による植生の変化は計算していません。風と水面は実時間で動きます。

### 日月観測帖と連続48時間の撮影

`--day 日付 時刻 視点` は指定の瞬間を停止して開きます。時刻は0以上24未満の十進数、視点はF1〜F6とF10の順に0〜6、医務室は7、喫茶店の足元は8、屋根の海は9です。v029の通学路の視点3はパン屋の正面を向きます。以下の撮影コマンドはv028の構図と灯りを保ちます。`--daybook` は7地点各36時刻の街と、雲を外した8月相の拡大を撮影します。時刻を選ぶと[日月観測帖](tools/daybook.html)の金と青の点が太陽と月の高度を示します。`--dayquick` は7地点各8枚と8月相を試写します。

`--dayfilm 視点 枚数 幅 サンプル数 出力先` は秋の午前4時から48時間を固定カメラで撮影します。下の例では24 fpsの映像1秒が街の1時間です。時刻を合わせて映像を切り替えられるよう、4本とも同じ長さで作ります。日周再生を続けるにはビューアーを使います。

下のビルド手順で `$exe` を設定し、未使用の出力先を指定します。動画の圧縮には FFmpeg を使います。

```powershell
& $exe --daybook 1280 14 ./tmp/daybook_r01 | Out-String
if ($LASTEXITCODE) { throw 'Day plates failed' }
Copy-Item -LiteralPath ./tools/daybook.html -Destination ./tmp/daybook_r01/日月観測帖.html
& $exe --dayfilm 0 1152 1152 9 ./tmp/daywater_r01 | Out-String
if ($LASTEXITCODE) { throw 'Day film failed' }
ffmpeg -n -nostdin -hide_banner -loglevel error -framerate 24 -start_number 0 -i ./tmp/daywater_r01/%d.png -an -c:v libx264 -threads 4 -preset medium -crf 16 -pix_fmt yuv420p -movflags +faststart ./tmp/daybook_r01/water.mp4
if ($LASTEXITCODE) { throw 'Encoding failed' }
& $exe --dayfilm 2 1152 1152 8 ./tmp/daysouth_r01 | Out-String
if ($LASTEXITCODE) { throw 'Day film failed' }
ffmpeg -n -nostdin -hide_banner -loglevel error -framerate 24 -start_number 0 -i ./tmp/daysouth_r01/%d.png -an -c:v libx264 -threads 4 -preset medium -crf 16 -pix_fmt yuv420p -movflags +faststart ./tmp/daybook_r01/south.mp4
if ($LASTEXITCODE) { throw 'Encoding failed' }
& $exe --dayfilm 4 1152 1152 8 ./tmp/dayrise_r01 | Out-String
if ($LASTEXITCODE) { throw 'Day film failed' }
ffmpeg -n -nostdin -hide_banner -loglevel error -framerate 24 -start_number 0 -i ./tmp/dayrise_r01/%d.png -an -c:v libx264 -threads 4 -preset medium -crf 16 -pix_fmt yuv420p -movflags +faststart ./tmp/daybook_r01/rise.mp4
if ($LASTEXITCODE) { throw 'Encoding failed' }
& $exe --dayfilm 6 1152 960 5 ./tmp/dayclock_r01 | Out-String
if ($LASTEXITCODE) { throw 'Day film failed' }
ffmpeg -n -nostdin -hide_banner -loglevel error -framerate 24 -start_number 0 -i ./tmp/dayclock_r01/%d.png -an -c:v libx264 -threads 4 -preset medium -crf 16 -pix_fmt yuv420p -movflags +faststart ./tmp/daybook_r01/clock.mp4
if ($LASTEXITCODE) { throw 'Encoding failed' }
& $exe --day 182.6211 19.5 4
& $exe --recall ./tmp/daybook_r01/6_11.rain
```

## 北のひとつ星（v027）

秋の基準日に **Shift + F6** と **Shift + End** で、学園の庭から22時の北天を見上げます。正面の尖塔を目でたどっていくと、白く光る星が一つあります。星表番号35444です。**Shift + Insert** で「星見」を使うと、その星を軸に回る星時計の輪郭と針が淡く現れます。もう一度押すと肉眼に戻ります。

**Y** で時間を止めたまま「星見」を使えます。約0.85秒で現れ、約0.6秒で消えます。途中で押すとその濃さから逆向きに動きます。街の上では空の霞に合わせて線を弱め、雲が覆うと星と一緒に隠します。**P** で撮った一枚、**Shift + P** の撮影記録には、その瞬間の線の濃さも残ります。

[星の描画](renderer/firmament.cuh) では淡い星の光の芯を14％、明るい星の芯を最大29％細くしました。明るい星ほど光条を短くし、瞬きの振幅を以前の53％に抑えました。軸星だけには前版の大きな星の光条を使い、瞬きの振幅は以前の16％です。天体の位置、日周運動、季節、旧星図の4点は共通です。

### 同じ夜を別の場所から見る

**Shift + Home** で、北の丘から南天 → 南天の拡大 → 高台から北天 → 学園の庭 → 南の石橋の順に巡ります。**Shift + End** は季節の基準日22時に合わせます。高台から北天を見て一度視点を進めると、軸星と周囲の星が画面上の同じ位置に残り、学園の屋根と窓の灯りが手前に現れます。

広い4視点の縦画角を75度、仰角を約32.4度に統一しました。南天の拡大は32度です。**Shift + Enter** の旧撮影視点には元の画角を残し、ホイールによるズームと撮影記録の画角もそのまま使えます。

### 星時計と四つの空白

北の丘から **Shift + Home** で南天の拡大へ移り、**Shift + Page Up／Down** で夏に合わせます。帆柱の根元を「星見」で探し、**Shift + Backspace** を押すと、古い星図に記された星が戻ります。星見を解いても星そのものの有無を見比べられます。

| キー | 天体観測中の操作 |
|---|---|
| Y ／ H | 再生と停止 ／ 操作案内の表示 |
| Shift + Home | 観測を開始。観測中は時刻と天候を保って次の視点へ |
| Shift + Page Up ／ Page Down | 時刻を保ったまま一つ前／次の季節の基準日へ移って停止 |
| Shift + , ／ Shift + . | 星の時計を1時間戻す／進める。日付をまたいで停止 |
| Shift + End | その季節の基準日22時に戻して停止 |
| Shift + Space | 夜空の撮影中は実時間の1秒で星の時計が5分進む早回しと、等速の切り替え |
| Shift + Insert | 星見を使う／解く。星座線は雲や建物に隠れ、水面と窓には映らない |
| Shift + Backspace | 時間を止めて現在／旧星図の復元を切り替える。星座線を消したままでも使える |
| Shift + P ／ Shift + M ／ P | 撮影条件を記録／呼び出し／写真を保存 |

v027の夜空の撮影では「街明かり」、街から照らされる雲、空番号1450、水蒸気45%、気象時計84分で固定。星は早回しで、風と水面は通常の速さです。気象を進めるには **Shift + ↑／↓**。**Shift + 0** は気象と風の見どころ、**Shift + End** は星の基準時刻に作用します。v025の視点に移る **Shift + Enter** や雲の光を選ぶ **Shift + Tab** も使えます。

### 観測のための仮設定

原作第42話に「星見」による天体観測の記録があります。ここではオルドアルカヌムの旧星図を学園の天文部が照合する場面を想定しました。以下は撮影用の美術案です。消失の原因や年代は未定です。

| 季節 | 南天の星座 | 旧星図にある星 | 星図に描かれたもの |
|---|---|---:|---|
| 春 | 双葉の杖 | 35405 | 冬を越した杖に芽吹いた左の葉先 |
| 夏 | 渡し舟 | 35414 | エルネ川の渡し守が目印にした帆柱の根元 |
| 秋 | 渡り鳥 | 35423 | 北の森から群れを導く一羽 |
| 冬 | 手提げ灯 | 35432 | 橋を渡る人のために残した灯の底の金の鋲 |
| 通年 | 星時計 | 35444 | 天の北極の目印。現在も旧星図と同じ位置にある |

[天球と星座](renderer/sidereal.hpp) は市街測量の真北と東を使い、北緯51度、1日24時間、1年365.2422日と仮定しました。地球の[緯度と天の北極の関係（国立天文台）](https://eco.mtk.nao.ac.jp/koyomi/wiki/C5B7CAB8B9D2CBA12FB0DEC5D9A4CEB7E8C4EA.html)と[恒星時（米海軍天文台）](https://aa.usno.navy.mil/data/siderealtime)を参考にしています。地方平均太陽時で約23時間56分4秒後に同じ星が同じ方向に戻り、同時刻で季節を一つ進めると天球が90度回ります。日付0の22時が既存の星の向きです。基準日は年を四等分した撮影上の位相で、小数部を含みます。

[星表と描画](renderer/firmament.cuh) は従来の18,380点の番号を維持し、地平線の下も含む35,401点と5星座45点を登録します。現在は計35,446点のうち4点を除外。v024「深遠」で消える星は別の0番で、旧星図の復元時には「深遠」の異変も抑えます。運河、窓、直接見上げた空に同じ回転を使い、都市の灯りと雲、地平線の霞は地上の方角に固定します。星座線を切っても、4点の在否は時代で変わります。

v027の星の時計は夜の撮影用です。日の出・日没、季節による植生や気温、月、惑星、歳差は扱いません。旧星図では星の光だけを昔に戻し、地上の建物や天候はそろえています。望遠鏡の造形や光学系は今後の題材です。静止GLBに天球は入りません。

### 観測帖を作る

下のビルド手順で `$exe` を設定してください。各出力先は未使用の番号にします。星図だけを見る場合は、最初の3行の後に「観測帖.html」を開きます。

```powershell
& $exe --almanac 1280 14 ./tmp/sidereal_r02 | Out-String
if ($LASTEXITCODE) { throw 'Star plates failed' }
Copy-Item -LiteralPath ./tools/sidereal.html -Destination ./tmp/sidereal_r02/観測帖.html
& $exe --astrofilm 72 1152 10 ./tmp/astrofilm_r02 | Out-String
if ($LASTEXITCODE) { throw 'Seasons failed' }
& $exe --skywatch 288 1024 10 ./tmp/skywatch_r03 | Out-String
if ($LASTEXITCODE) { throw 'North failed' }
ffmpeg -n -nostdin -hide_banner -loglevel error -framerate 24 -start_number 0 -i ./tmp/astrofilm_r02/%d.png -an -c:v libx264 -threads 4 -preset medium -crf 16 -pix_fmt yuv420p -movflags +faststart ./tmp/sidereal_r02/season.mp4
if ($LASTEXITCODE) { throw 'Seasons encoding failed' }
ffmpeg -n -nostdin -hide_banner -loglevel error -framerate 24 -start_number 0 -i ./tmp/skywatch_r03/%d.png -an -c:v libx264 -threads 4 -preset medium -crf 16 -pix_fmt yuv420p -movflags +faststart ./tmp/sidereal_r02/north.mp4
if ($LASTEXITCODE) { throw 'North encoding failed' }
& $exe --recall ./tmp/sidereal_r02/3_2_0.rain
& $exe --observe 273.93165 22 35432
```

- [観測帖](tools/sidereal.html) は `marks.js`、`catalogue.csv` と画像の隣に置きます。「前版の光」で同じ画角・同じ時刻のv026とv027の肉眼像を切り替えます。星を選ぶと、北天では前版と今回、南天では旧星図と現在を拡大し、北を0度、東を90度とした方位角と地平からの高度を表示します。座標は雲や建物による遮蔽を判定する前の値です。末尾に `?folio` を付けると一覧用の一枚を表示します。
- [撮影処理](renderer/observatory.hpp) の `--almanac` は5視点 × 4季節 × 5条件を出力。ファイル名は視点、季節、条件を0から順に並べたものです。条件は現在の肉眼、現在に線、旧星図の復元、復元に線、同じカメラで撮ったv026の肉眼です。`--astroquick` は秋の肉眼、星見、前版の光の15枚の試写だけです。
- `--observe 日付 時刻 [星の番号]` は星見を解いた停止状態で開きます。日付は0以上365.2422未満、時刻は0以上24未満の十進数。番号を指定すると、地平より上にある星の方向を画角16度の中央に合わせます。例は冬の手提げ灯です。CSVは星の番号、基準日の22時に南中する子午線から東へ測った角度、赤緯、基準方向ベクトル、旧星図のみの印、線の結び先を持ちます。
- `--astrofilm` は1カットの枚数を指定し、8カットを作ります。冒頭は高台から庭へ移り、星見を使います。`--skywatch` は全枚数を指定し、秋の学園の庭で19時から翌3時の北天を定点撮影します。定点の雲は気象の78〜90分です。観測帖のコマ送りと時刻表示には上記の枚数と24 fpsを使います。

## 雲に宿る灯（v025）

v025の起動直後は防壁の外の丘です。**Shift + 0** を何度か押して気象時計を25分に合わせると、雨雲の底に杏色が見えます。**Shift + Tab** で街から雲に届く光を消すと、同じ雲の下に藍色の陰が現れます。さらに押すとv024の雲、もう一度押すと今夜の照り返しに戻ります。

| 操作 | 撮影中の働き |
|---|---|
| Shift + Tab | 星空の夜に「街の照り返し」→「月のない夜」→「従来」の順で雲の照明を切り替える |
| Shift + Enter | 夜の9視点を巡る。防壁の外から2回押すと同じ場所で街に背を向ける |
| Shift + 0 | 夜の視点では気象時計を25、65、84、89.25、93分にそろえて停止。最後から先頭へ戻る |
| Shift + Y | 星空の演出を切り替える。「街明かり」でも照り返しを撮れる。「星明かり」には光源となる街の光がなく、「宵の空」は星空を解除 |
| Y ／ H | 再生と停止 ／ 案内表示の切り替え |

**灯りの届く場所**　[街の光の分布](renderer/firmament.cuh) にはv024の建物と街灯の位置・用途を使います。24 m間隔の256 × 256点に、低い雲用と高い雲用の明るさをまとめて保存します。各方向に3回ずつ平均し、灯りの広がりは標準偏差で約156 mと約300 mです。地図の外から新たな光は加えません。

[雲の描画](renderer/breaks.cuh) では、視線が雲の中を通るたび、その地点の真下の明るさを標高344〜644 mの範囲で補間します。19 mと62 m下の雲の濃さから光の遮られ方を見積もり、低く開けたひだだけを少し暖かくします。地平に近い遠い雲は青い霞に溶け込みます。夜が深まるにつれ昼の稜線の光を弱め、真夜中には太陽方向の雲の計算を省きます。

月のない夜を想定した撮影用の近似です。この時点では建物ごとの消灯時刻や月齢、星の日周運動や季節は扱いません。空気の霞や地上の灯りを残して、雲に届く光だけを切れるようにしました。雲が星を隠す割合、降水量、日照乾燥は共通です。運河や窓の反射もこの空を使います。効果は専用レンダラーで再生します。

### 夜雲を再撮影する

下のビルド手順で `$exe` を設定します。新しい試行には空いている番号を使います。`--night 1450 61 25` で防壁の外の雨雲を停止状態で開けます。

```powershell
& $exe --nightclouds 1280 14 ./tmp/nightclouds_r01 | Out-String
if ($LASTEXITCODE) { throw 'Sky plates failed' }
& $exe --cloudfilm 72 1152 10 ./tmp/cloudfilm_r01 | Out-String
if ($LASTEXITCODE) { throw 'Sky film failed' }
& $exe --hillwatch 288 1024 10 ./tmp/hillwatch_r01 | Out-String
if ($LASTEXITCODE) { throw 'Vigil film failed' }
ffmpeg -n -nostdin -hide_banner -loglevel error -framerate 24 -start_number 0 -i ./tmp/cloudfilm_r01/%d.png -an -c:v libx264 -threads 4 -preset medium -crf 16 -pix_fmt yuv420p -movflags +faststart ./tmp/nightclouds_r01/lanterns.mp4
if ($LASTEXITCODE) { throw 'Sky encoding failed' }
ffmpeg -n -nostdin -hide_banner -loglevel error -framerate 24 -start_number 0 -i ./tmp/hillwatch_r01/%d.png -an -c:v libx264 -threads 4 -preset medium -crf 16 -pix_fmt yuv420p -movflags +faststart ./tmp/nightclouds_r01/hill.mp4
if ($LASTEXITCODE) { throw 'Vigil encoding failed' }
Copy-Item -LiteralPath ./tools/nightclouds.html -Destination ./tmp/nightclouds_r01/index.html
& $exe --recall ./tmp/nightclouds_r01/6_0_2.rain
```

- [夜雲の比較画面](tools/nightclouds.html) を上記の手順でコピーして開きます。「照明を比較」はスライダーの左側を従来の雲と照り返しなしから選べます。「丘の両側」では同一地点・時刻の正反対の眺めを並べて、両方の照明を一緒に切り替えられます。
- `--nightclouds` は9視点 × 3時刻（25、65、89.25分）× 3条件で81枚と同数の撮影記録を保存します。「視点番号_時刻の番号_条件」は0始まり。条件0はv024の雲、1は照り返しなし、2は街の照り返しです。`--cloudquick` は条件2の27枚だけを出力します。
- `--cloudfilm` は1カットのコマ数（2〜300）を指定します。第3・第4カットは丘から街と山を同じ32〜35分の間に撮影します。`--hillwatch` は総コマ数（2〜2880）で、丘から街を見下ろしたまま気象時計の20〜38分を追います。比較画面の定点時計は上の288コマ用です。
- v024の `--stars`、`--starquick`、`--starfilm`、`--starwatch` とv024形式の撮影記録は従来の雲を保ちます。

## 星の消える夜（v024）

v024では防壁の南西、街を一望できる高みから始まります。画面の左上、紅と青の境にある金色の星に注目してください。雲が流れても星の帯に空いた暗がりだけが動かず、やがてその縁で一つの星が光を失います。何が起きたのかは見る人に委ねました。物語の設定を確定するものではありません。

起動時は空番号1450、水蒸気61%、気象時計84分。1秒で気象が1分進みます。約5秒後に星が一度強く輝き、約8秒後に消えます。見逃したら **Shift + 0** を押して84分まで巡り、**Y** で再生します。これは雨雲のシミュレーション開始からの経過時間です。

| 操作 | 撮影中の働き |
|---|---|
| Y ／ H | 再生と停止 ／ 画面の案内を表示・非表示 |
| Shift + Enter | 星を見る9視点を順に移動。起動直後の「防壁の外」からは、同じ場所で星に寄り、街に背を向け、次に商店街へ。時刻を保持 |
| Shift + Y | 空の条件を「深遠」→「街明かり」→「星明かり」→「宵の空」→「深遠」と切り替え、夜の照明に合わせる |
| Shift + 0 | 星空の視点で25、65、84、89.25、93分へ順に進め、気象と風の時計をそろえて停止 |
| Shift + P ／ Shift + M | 星空の条件と撮影記録を保存 ／ 呼び出し。P 単独で写真を保存 |
| Shift + 5 | 従来の空との切り替え。星空を解除。Shift + Enter で夜の視点に戻る |

### 同じ夜を見比べる

1. 商店街に移り、**Y** で止め、「星明かり」と「街明かり」を比較します。家や街灯はそのままに、光で霞んだ空が屋根の間の暗い星を隠します。
2. 「街明かり」で南の石橋まで移ると、見える星が増えます。防壁の外でも、街の方向の低い空には柔らかな明るさが残ります。
3. 南の石橋か防壁の外で「深遠」にして、89.25分と93分を見比べます。「街明かり」に戻すと、同じ時刻で異変のない空を撮れます。

[星空](renderer/firmament.cuh) は月の出ていない一夜を想定しています。架空の星表に18,380点を置き、北の空を斜めに渡る帯の周囲には小さな星を多くしました。星ごとに色、明るさ、瞬きの位相を持たせ、明るい星だけに短い光条を加えます。方向を各軸88区画に分け、光の届く区画ごとに候補を記録します。運河や窓の反射も同じ方角の空を参照し、鏡像は細い光を広げてちらつきを抑えます。

建物14,566件の位置・規模・用途と街灯88灯の配置から、12 m間隔の512 × 512点に近くと遠くの明るさを別々に記録します。観測地点、視線の方角と高さで空の霞を変え、[雲](renderer/breaks.cuh) は街の上にある部分の底を淡く照らします。星と星雲は雲の厚みに応じて隠れます。空番号を変えても星の並びは同じです。

街の光は撮影用の近似です。個々の窓の点灯や消灯は空の明るさに連動しません。v024の撮影では自転による日周運動、季節、実在の天体の位置は扱っていません。異変は気象時計に固定し、星の瞬きは風や水面と同じ秒数で動かします。夜の照明のまま星空を切り替えても、雨量や石の保水量には影響しません。専用レンダラーの効果で、静止GLBには入りません。

### 星空を再撮影する

下のビルド手順で `$exe` を設定し、新しい試行には空いている番号を使います。`--night 1450 61 84` で同じ夜を停止状態で開けます。

```powershell
& $exe --stars 1280 14 ./tmp/stars_r01 | Out-String
if ($LASTEXITCODE) { throw 'Sky plates failed' }
& $exe --starfilm 72 1152 10 ./tmp/starfilm_r01 | Out-String
if ($LASTEXITCODE) { throw 'Sky film failed' }
& $exe --starwatch 288 1024 10 ./tmp/starwatch_r01 | Out-String
if ($LASTEXITCODE) { throw 'Vigil film failed' }
ffmpeg -n -nostdin -hide_banner -loglevel error -framerate 24 -start_number 0 -i ./tmp/starfilm_r01/%d.png -an -c:v libx264 -threads 4 -preset medium -crf 16 -pix_fmt yuv420p -movflags +faststart ./tmp/stars_r01/night.mp4
if ($LASTEXITCODE) { throw 'Sky encoding failed' }
ffmpeg -n -nostdin -hide_banner -loglevel error -framerate 24 -start_number 0 -i ./tmp/starwatch_r01/%d.png -an -c:v libx264 -threads 4 -preset medium -crf 16 -pix_fmt yuv420p -movflags +faststart ./tmp/stars_r01/vigil.mp4
if ($LASTEXITCODE) { throw 'Vigil encoding failed' }
Copy-Item -LiteralPath ./tools/stars.html -Destination ./tmp/stars_r01/index.html
& $exe --recall ./tmp/stars_r01/7_1_3.rain
```

- [比較画面](tools/stars.html) を上のようにコピーして `index.html` を開きます。「左右で比較」では「街の霞」「深遠」「旧版と比較」のそれぞれで仕切りを動かせます。右の絵の撮影条件を保存し、`--recall` で再現できます。
- [撮影手順](renderer/night_study.hpp) の `--stars` は8視点 × 4時刻 × 4条件で128枚と同数の撮影記録を出力します。ファイル名は「視点番号_時刻の番号_条件」で番号は0始まり。条件0はv023の宵、1は星明かり、2は街明かり、3は深遠。`--starquick` は89.25分の条件3を8枚撮ります。
- `--starfilm` の最初の引数は1カットのコマ数（2〜300）、`--starwatch` は全コマ数（2〜2880）。例では24 fpsの無音で、商店街から星空へ移る8カットが24秒、南の石橋で気象の82〜94分を見守る定点が12秒です。定点のグラフはこの288コマ用で、[星の光量](renderer/firmament.cuh) を雲や瞬きの影響が加わる前の値で示します。
- 比較画面の星数はこの撮影条件の `--starreport` の結果です。雲や霞の相対的な影響を見るために、カメラの画角を超えた全方位を集計します。

## 雲の通り道（v023）

`--sky 1450 100 65` で雨上がりの運河を停止状態で開けます。空番号1450、初期水蒸気100%、気象時計65分。**Shift + 7** で石橋、時計塔、西の空、パン屋の前へ。石畳を見下ろす視点で **Shift + 0** を押して95分まで進めると、通りの真ん中は乾いても、軒先には湿り気が残ります。

| 操作 | 撮影中の働き |
|---|---|
| Shift + 7 | 運河の金縁、石橋の積雲、時計塔の上、西の薄明、パン屋の前、轍と雲間、路肩の木陰、軒先の照り返しを巡る。視点ごとに照明を選び、時刻は保持 |
| Shift + 8 | 積雲の空とv022の雲を切り替える。日照乾燥が有効なら、雲の形に合わせて路面も再計算 |
| Shift + 9 | 乾き方を日照と従来の雲量で切り替える。雲の形、空番号、照明、時刻を保持 |
| Shift + 0 | 気象と風の時計を次の見どころにそろえて停止。空は32・45・56・65・76分、後半4視点の路面は48・65・78・95・115分。最後から先頭へ戻る |
| Y ／ Shift + ←・→ | 再生・停止 ／ 気象を5分ずつ戻す・進める |
| Shift + P ／ Shift + M | 画角と気象、照明、雲と乾燥の選択を記録 ／ 呼び出し |

### 光の通り道を残す

[雲の描画](renderer/breaks.cuh) では、雨を生む雲の分布と風をそのまま使います。下端は平らに揃え、上には大小の丸い塊を重ね、細い雲の端を風に沿ってほぐしました。光の筋をたどり終えてから、明るさを青紫の陰、中間色、白い光の面にまとめます。陽を透かす薄い部分だけに細い光を足します。夕景は白を杏色に寄せ、運河や窓にも同じ空を映します。地平近くで雲をたどる回数は通常描画で最大90回、移動用で42回、反射は18回です。

[気象モデル](renderer/weather.hpp) が15秒ごとに、空の描画と同じ立体の雲を太陽の方向へ24か所で測ります。市街は50 m間隔の96×96点、通学路には表示用の影と同じ10 m間隔の16×16点を加えます。通学路は14.5 m × 42 mを12.5 cm角の38,976区画に分け、雲の透過率を補間し、建物や街路樹などの静止形状が遮る光を差し引きます。雲影そのものの解像度は10 mです。

日陰にも弱い乾燥を残し、日向では太陽高度と届いた光に応じて、石の中の水と表面の水が減ります。排水、わだちへの流れ、雨樋の遅れや落ち葉による詰まりも引き続き計算します。降雨量は雲の大きな分布から決まり、細部を描き替えても変わりません。

撮影用に乾燥速度を調整しています。太陽の位置は一つのテイクの全期間で固定し、照明や雲の形を変えると指定した分まで履歴を計算し直します。巻き戻しには4分間隔の記録を使います。地温や風による蒸発、濡れた地面から雲に戻る水、風で揺れる葉一枚ごとの遮光は含みません。専用レンダラーの表現で、静止GLBには入りません。

### 空と乾き方を見比べる

下のビルド手順で `$exe` を設定し、再撮影では未使用の出力先を指定します。

```powershell
& $exe --sunbreaks 1280 18 ./tmp/sunbreaks_r01 | Out-String
if ($LASTEXITCODE) { throw 'Sky plates failed' }
& $exe --sunfilm 72 1152 12 ./tmp/sunfilm_r01 | Out-String
if ($LASTEXITCODE) { throw 'Sky film failed' }
& $exe --drywatch 432 1024 12 ./tmp/sunwatch_r01 | Out-String
if ($LASTEXITCODE) { throw 'Street film failed' }
ffmpeg -n -nostdin -hide_banner -loglevel error -framerate 24 -start_number 0 -i ./tmp/sunfilm_r01/%d.png -an -c:v libx264 -threads 4 -preset medium -crf 16 -pix_fmt yuv420p -movflags +faststart ./tmp/sunbreaks_r01/sunbreaks.mp4
if ($LASTEXITCODE) { throw 'Sky encoding failed' }
ffmpeg -n -nostdin -hide_banner -loglevel error -framerate 24 -start_number 0 -i ./tmp/sunwatch_r01/%d.png -an -c:v libx264 -threads 4 -preset medium -crf 16 -pix_fmt yuv420p -movflags +faststart ./tmp/sunbreaks_r01/stones.mp4
if ($LASTEXITCODE) { throw 'Street encoding failed' }
Copy-Item -LiteralPath ./tools/sunbreaks.html -Destination ./tmp/sunbreaks_r01/index.html
& $exe --recall ./tmp/sunbreaks_r01/6_3_2.rain
```

- [比較画面](tools/sunbreaks.html) を上の手順でコピーして `index.html` を開きます。写真を選び、仕切りを左右に動かします。「雲の形」は従来の乾燥を固定、「乾き方」は新しい雲を固定、「両方」はv022とv023の比較です。右の撮影条件を保存して `--recall` で開けます。
- [撮影手順](renderer/sunbreak_study.hpp) の `--sunbreaks` は8視点 × 5時刻 × 3条件で120枚と同数の撮影記録を出力します。ファイル名は「視点番号_時刻の番号_条件」で番号は0始まり。条件0はv022、1は積雲の空のみ、2は日照乾燥も有効です。`--sunquick` は条件2の40枚に絞ります。
- `--sunfilm` は1カットのコマ数（2〜300）を指定します。8カットで通学路の雨上がりを描き、最後の2カットは同じ雨を夕方の照明で撮影します。`--drywatch` は総コマ数（2〜2880）を指定し、視点6で気象の56〜100分を追います。カメラと光源は固定です。例では無音24 fpsで24秒と18秒です。
- 「定点」のグラフは例の432コマ用で、空1450・初期水蒸気100%・照明0.48の `--sunreport` を1分ごとに表示します。気象の分を選ぶとその分に近いコマで停止します。日向と日陰の比較は通学路の軒外が対象です。

## 雲の切れ間（v022）

v022の雲と陽射しだけを見るときは、`--sky 1450 100 65` で起動し、**Shift + 9** と **Shift + 8** で日照乾燥と積雲を切ります。**Shift + 5** で従来の空へ移ると、両方の新機能も解除されます。

| 操作 | 撮影中の働き |
|---|---|
| Shift + 4 | 運河の晴れ間、時計塔の空、屋根を渡る影、青い路地、光を映す石、橋の下の靄、石橋の上の雲、西の残照を巡る。各視点の照明に切り替わり、気象時計はそのまま |
| Shift + 5 | 雲と光を連動させた空と従来の空を切り替える。従来の空へ移るときは雲量による乾燥に戻る |
| Shift + 6 | 気象と風の時計を次の撮影時刻にそろえて停止。25、41、56、65、72分の順。72分以降は25分に戻る |
| Y ／ Shift + ←・→ | 停止・再生 ／ 気象だけを5分ずつ戻す・進める |
| Shift + P ／ Shift + M | 撮影条件の記録 ／ 呼び出し |

### 光を待つ

[雲と光の描画](renderer/breaks.cuh) は、[気象モデル](renderer/weather.hpp) の雨量を決める雲の分布と移動量を参照します。

- 街の高さの基準から344〜644 mに雲の層を設け、雲の重なり、光を受けた縁と青紫の陰を描きます。雲の細部は3次元の繰り返し模様を風に乗せて作ります。雲の位置は気象時計に従うため、カメラだけを替えても変わりません。
- 太陽の方向へ雲を24か所で測り、街全体の直射光の透過率を512×512点、10 m間隔で求めます。屋根や塔の上では高さと太陽の角度から参照位置をずらします。建物による遮光は従来の交差判定も使います。空を直接見るときは最大52回、移動用描画で30回、反射では18回に分けて雲をたどります。
- 水たまりやガラスの反射は、その面を起点に空を見ます。水路では手前の物体までの空気をたどり、雨のあと、水面近くに薄い靄を残します。瓦の艶と靄の濃さには付近に残った水を使います。日陰の濡れた敷石には青みを残しました。
- v022では光の演出と水収支を分けています。瓦一枚ずつの保水、局所的な雲の影による乾燥速度の変化、気流による霧の輸送は計算していません。朝・昼・夕の太陽の位置は撮影時の照明指定で、気象時計とは独立です。静止GLBに雲や光の変化は入りません。

### 空と街を撮る

下のビルド手順で `$exe` を設定します。以下は撮影時の例で、再試行では出力先を新しい番号に変更します。

```powershell
& $exe --skies 1280 18 ./tmp/openings_r01 | Out-String
if ($LASTEXITCODE) { throw 'Sky plates failed' }
& $exe --skyfilm 72 1152 12 ./tmp/skyfilm_r01 | Out-String
if ($LASTEXITCODE) { throw 'Sky film failed' }
& $exe --cloudwatch 432 1024 12 ./tmp/skywatch_r01 | Out-String
if ($LASTEXITCODE) { throw 'Canal film failed' }
ffmpeg -n -nostdin -hide_banner -loglevel error -framerate 24 -start_number 0 -i ./tmp/skyfilm_r01/%d.png -an -c:v libx264 -threads 4 -preset medium -crf 16 -pix_fmt yuv420p -movflags +faststart ./tmp/openings_r01/skies.mp4
if ($LASTEXITCODE) { throw 'Sky encoding failed' }
ffmpeg -n -nostdin -hide_banner -loglevel error -framerate 24 -start_number 0 -i ./tmp/skywatch_r01/%d.png -an -c:v libx264 -threads 4 -preset medium -crf 16 -pix_fmt yuv420p -movflags +faststart ./tmp/openings_r01/canal.mp4
if ($LASTEXITCODE) { throw 'Canal encoding failed' }
Copy-Item -LiteralPath ./tools/clearing.html -Destination ./tmp/openings_r01/index.html
& $exe --recall ./tmp/openings_r01/0_3_on.rain
```

- `--skies` は8視点 × 5時刻 × 新旧の空を撮り、80枚のPNGと同名の撮影記録を作ります。`--skyquick` は新しい空だけの40枚です。
- `--skyfilm` は1カットのコマ数（2〜300）を指定します。通学路の足元から運河の夕景まで8カットで、照明はカットごとに選び、最後に残照から宵へ進めます。`--cloudwatch` は総コマ数（2〜2880）を指定し、カメラと照明を固定して気象の34〜73分を追います。上の例は無音24 fpsで24秒と18秒です。
- 上の手順で作った [比較画面](tools/clearing.html) のコピー `index.html` を開きます。写真の比較はドラッグと矢印キー、一覧へはEsc。「定点」のグラフは、上記の432コマ用に空1450の `--skyreport` の視点0から1分ごとの測定値を収録しています。グラフをなぞると気象時計のその分に近いコマで止まります。

## 軒先に残る雨

**Shift + 1** でパン屋の雨樋を見下ろす位置に移り、もう一度押すと着水に寄れます。25分頃、銅の口から水が弧を描き、鉢のそばで石畳に跳ね返ります。**Shift + 3** で水が着く瞬間をゆっくり観察できます。

**雨上がりを見るには**　`& $exe --sky 1450 100 64` で停止状態から始め、**Shift + 1** で雨樋に移って **Y** で再生します。パン屋の前で空から降る雨筋は見えなくなっていて、雨樋の先と天幕の縁には、まだ雫が残ります。空番号や水蒸気を変えると、この時間も変わります。

| 操作 | 撮影中の働き |
|---|---|
| Shift + 1 | 銅の雨樋、着水の瞬間、パン屋の軒先、白猫の天幕、雨宿り、軒下の波紋、通学路、花屋の雫の順に巡る。光と時間は引き継ぐ |
| Shift + 2 | v021の雫と従来の水流を切り替える。雨量、路面の水深、落ち葉はそのまま |
| Shift + 3 | 気象時計を固定し、天幕・雫・雨筋などを5分の1速にする。もう一度押すと元の速度に戻る |
| Y ／ , ／ . | 時間を止める・再生する ／ 1コマ戻す・進める。スロー時は動きの1/120秒刻み |
| 0 ／ Shift + ↑・↓ | スローを抜けて先頭で停止 ／ 気象の進む速さを変更 |

### 雫の生まれる場所

- [気象と流出](renderer/weather.hpp) では、通学路の各屋根がためている水から雨樋の流れを求めます。[雫の計算](renderer/showers.hpp) も同じ水量を参照します。路面に戻す水は従来の水収支に含まれ、しぶきの分を二重には加えません。
- 通学路の主店舗7軒で、銅の雨樋14本と天幕の縁126か所を使います。強い雨では雨樋から連続して流れ、水が減ると滴ります。天幕の雫はJoltで揺れる布の位置から離れ、重力と小さな横風で落ちます。
- 落ちる先の静止形状を調べ、テーブルや鉢で止まった雫はその下の敷石に波紋を作りません。同じ雫の落下中は障害物の判定を再利用し、水面高はその時点の水深から求め直します。時刻を戻した場合も、同じ空番号と時刻から軌道を求められます。
- [近景の描画](renderer/eaves.cuh) では雫の縁に空と灯りの色を置き、着水位置から広がる波で水たまりの映り込みを揺らします。波紋の強さは水深に従います。雨筋だけでなく雫も視線の先の建物や小物で隠れます。
- 屋根ごとの流量を少数の雫と水の筋で見せる美術上の近似です。雫どうしの合体、ガラスのような厳密な屈折、移動中の葉や布との衝突は扱いません。遠景では細かな雫と波紋を10 mまでに弱めて消します。雨樋の口、雫、波紋は静止GLBに含まれません。

### 8視点を見比べる

ビルド手順で `$exe` を設定します。再試行には未使用のフォルダ名を使います。

```powershell
& $exe --eaves 1280 18 ./tmp/silver_r01 | Out-String
if ($LASTEXITCODE) { throw 'Eaves plates failed' }
& $exe --eavefilm 72 1152 12 ./tmp/silver_film_r01 | Out-String
if ($LASTEXITCODE) { throw 'Eaves film failed' }
& $exe --dripwatch 432 960 10 ./tmp/spout_film_r01 | Out-String
if ($LASTEXITCODE) { throw 'Spout film failed' }
ffmpeg -n -nostdin -hide_banner -loglevel error -framerate 24 -start_number 0 -i ./tmp/silver_film_r01/%d.png -an -c:v libx264 -threads 4 -preset medium -crf 16 -pix_fmt yuv420p -movflags +faststart ./tmp/silver_r01/eaves.mp4
if ($LASTEXITCODE) { throw 'Eaves encoding failed' }
ffmpeg -n -nostdin -hide_banner -loglevel error -framerate 24 -start_number 0 -i ./tmp/spout_film_r01/%d.png -an -c:v libx264 -threads 4 -preset medium -crf 16 -pix_fmt yuv420p -movflags +faststart ./tmp/silver_r01/spout.mp4
if ($LASTEXITCODE) { throw 'Spout encoding failed' }
Copy-Item -LiteralPath ./tools/eaves.html -Destination ./tmp/silver_r01/index.html
& $exe --recall ./tmp/silver_r01/1_2_on.rain
```

- `--eaves` は8視点で5・25・36・64・70分を撮影します。雫あり（on）と従来の水流（off）の80枚に、同じ名前の撮影記録が付きます。両方とも落ち葉ありです。`--eavequick` は25・36・64分、雫ありの24枚です。
- `--eavefilm` は1カットのコマ数（2〜300）、幅、サンプル数、出力先を指定します。各カットの気象時計を固定し、動きの速さを構図に合わせた7カットです。`--dripwatch` は総コマ数（2〜2880）を受け取り、気象の5分から70分までを同じ位置から眺めます。上の例は無音24 fpsの21秒と18秒です。
- `index.html` を開き、写真を選ぶと左右で比較できます。境目はドラッグまたは矢印キーで動きます。Escで一覧に戻ります。「短編」と「定点」で映像を切り替えられます。

## パン屋の前で雨を待つ

**Shift + Z** でパン屋の前に移ります。空1450の36分頃、街灯を映した石畳の上を葉が流れます。**Y** で止めて **Shift + Z** を押すと、同じ瞬間の石の継ぎ目に寄れます。**Shift + H** で葉がない場合と見比べられます。比較のために気象を先頭から計算し直すので、時刻が遅いほど切り替えに時間がかかります。

| 操作 | 撮影中の働き |
|---|---|
| Shift + Z | パン屋の前、石の継ぎ目、雨樋の下、花鉢の根元、流れの行方、側溝の吹きだまり、喫茶店、並木からの風を順に巡る。光と時刻を維持 |
| Shift + H | 落ち葉の有無を切り替える。排水への影響も含む |
| 0 → Y | 先頭で停止してから再生。降り始める前の風から見る |
| Y → Shift + ← ／ → | 一時停止して5分ずつ前後させる。雨上がりの葉の集まりを探す |
| Shift + P ／ Shift + M | 構図と空を記録 ／ 呼び出し。落ち葉の設定も復元 |

### 葉の動きと水の流れ

- [風と水に運ばれる葉](renderer/windfall.hpp) は通学路の幅14.5 m、長さ42 mの範囲で計算します。空の番号から初期位置・形・舞い込む時刻を決めます。初めから道にある葉と、樹冠や風上から入ってくる葉を合わせて866枚です。掃き寄せた跡には店ごとの手入れの度合いを使っています。
- 乾いた葉は壁際で風を受けにくくなります。雨を含むと石に貼りつき、水深が増すと浮きます。隣の区画に移った水量から流れの向きを求め、葉の位置で補間します。鉢、花壇、樽の周囲と排水口で葉が留まり、乾いて強い風を受けると離れることがあります。
- [気象と路面](renderer/weather.hpp) は排水口ごとに、かかった葉の大きさと濡れ方を次の計算に使います。局所的に最大78%まで排水を弱めます。葉の状態を水と一緒に4分ごとに記録し、途中からも同じ状態を再現します。葉の動きは気象時計に従い、空固定や120分の終端で止まります。
- [描画](renderer/drift.cuh) では、中央で折れた二面に4種類の輪郭を切り出し、葉脈や斑点、濡れによる色と照りを付けています。葉だけの小さな空間分割構造を使い、近景の接触影や路面の反射にも同じ輪郭を使います。静止GLBには含みません。
- 雨水の流れに乗る様子を撮影するための近似です。落ち葉同士の衝突や厚み、地下排水路、通りの外に出た葉の追跡は省いています。排水口は水量計算上の位置で、鉄格子の模型はありません。
- [住人の受け渡し案](RESIDENTS.md) に9店舗の足元と向きをまとめました。市街に人物は出てきません。

### 写真と映像を再現する

ビルド手順で `$exe` を設定し、各試行に新しい出力先を使います。次の例は無音の7カット・21秒と、パン屋を動かずに見続ける18秒です。

```powershell
& $exe --fallen 1280 18 ./tmp/windfall_r01 | Out-String
if ($LASTEXITCODE) { throw 'Leaf plates failed' }
& $exe --leafwind 72 1152 12 ./tmp/windfall_film_r01 | Out-String
if ($LASTEXITCODE) { throw 'Street film failed' }
& $exe --leafwatch 432 960 10 ./tmp/bakery_film_r01 | Out-String
if ($LASTEXITCODE) { throw 'Fixed camera failed' }
ffmpeg -n -nostdin -hide_banner -loglevel error -framerate 24 -start_number 0 -i ./tmp/windfall_film_r01/%d.png -an -c:v libx264 -threads 4 -preset medium -crf 16 -pix_fmt yuv420p -movflags +faststart ./tmp/windfall_r01/leaves.mp4
if ($LASTEXITCODE) { throw 'Street encoding failed' }
ffmpeg -n -nostdin -hide_banner -loglevel error -framerate 24 -start_number 0 -i ./tmp/bakery_film_r01/%d.png -an -c:v libx264 -threads 4 -preset medium -crf 16 -pix_fmt yuv420p -movflags +faststart ./tmp/windfall_r01/bakery.mp4
if ($LASTEXITCODE) { throw 'Bakery encoding failed' }
Copy-Item -LiteralPath ./tools/drift.html -Destination ./tmp/windfall_r01/index.html
& $exe --recall ./tmp/windfall_r01/0_2_on.rain
```

- `--fallen` は空1450の5・25・36・70・116分を8視点で撮ります。各時刻の葉あり・なしで80枚です。`--fallquick` は36分と70分の葉あり16枚です。画像名は視点と時刻の通し番号を0から数え、葉の設定を末尾に付けます。
- `index.html` はオフラインで開けます。写真を選ぶと同じ時刻の左に葉なし、右に葉ありを表示します。境目はドラッグまたは矢印キーで移動します。Escで一覧に戻ります。映像は「短編」と「定点」で切り替えます。
- `--leafwind` は1カットのコマ数（2〜300）、`--leafwatch` は総コマ数（2〜2880）を受け取り、幅、サンプル数と出力先を続けます。定点では気象の2分から70分までを圧縮し、雨筋や布は24 fpsで動かします。

## 雨の記憶

**Shift + C** で白猫の喫茶店へ移ります。空1450の35分頃に店の窓枠が石畳の中に映ります。次の **Shift + C** で車道に移り、70分まで進めると、乾いてきた石の列の両側にわだちが浮かびます。

| 操作 | 撮影中の働き |
|---|---|
| Y ／ 0 | 時間の停止・再開 ／ 風と気象を先頭で停止 |
| , ／ . | 1コマ戻す・進める。気象の進み幅は選択速度に従う |
| Shift + ← ／ → | 日周再生を抜けたあと、気象を5分戻す・進める。風と水面の時刻を維持して停止 |
| Shift + ↑ ／ ↓ | 気象の速度を循環。実時間、1秒で1分（初期）、1秒で4分、空固定の順。空固定では降雨の強さと地表の水量を保って風と雨粒を動かせる |
| Shift + C | 喫茶店の石畳、わだち、食堂、雨樋、路肩、屋根の上、運河、喫茶店の軒先の順。気象時計と照明はそのまま |
| Shift + X ／ U | 同じ経過時刻で別の空番号に変更 ／ 初期水蒸気量を100、130、160、0、70%の順に変更 |
| Shift + R | 気象の有効・無効。無効時はv018までの時間帯ごとの石畳に戻る |
| Shift + P ／ M | 実行ファイルの隣の `Weather/` に撮影条件を新規記録 ／ 新しい順で呼び出して停止 |
| P | `Pictures/` に1920×1080のPNGを出力。気象有効時は同名の `.rain` も保存 |

**撮影を続けるとき**　短時間撮影の気象時計は0〜120分。終端では天候が止まり、風や運河は動き続けます。雨が降り始める前に戻るには **0** を押します。空番号を控えておくと、別の日の撮影でも同じ雨雲を呼び出せます。通常の日周再生中は通算日、時刻、時代、星見の濃さ、連続気象の切り替えを含めて `.rain` をv029で保存します。v028の記録から当時の日周再生を続けるときはv028で保存します。夜空だけの天体観測中は日付・時刻・時代・星見の濃さと雲の照明を含め、`.rain` をv027で保存します。v026の記録を読み込んだときは以前の星の光、線の即時切り替え、v026での記録を維持します。固定星空の夜に新しい雲の照明を使うと、照り返しの有無も含めて `.rain` をv025で保存します。従来の雲で星空を撮ると `.rain` はv024で保存し、星空の条件に加えてv023の各選択も記録します。星空を切り、積雲の空または日照乾燥が有効なら `.rain` はv023で保存し、積雲、日照乾燥、落ち葉、雫の各選択も記録します。v022の雲と陽射しだけが有効な場合、`.rain` はv022で保存し、落ち葉と雫それぞれの有無も記録します。従来の空では、雫ありはv021、雫なし・葉ありはv020、どちらもなしはv019で保存します。v019〜v028の撮影記録は当時の空で読み込めます。空番号、初期水蒸気量、気象の分、風や水面の秒、照明、カメラ位置・注視点・画角を記録します。画質、材質や窓などの切替、再生速度は記録しません。画素を照合する場合は同じ実行環境、描画設定、解像度とサンプル数を使います。

### どこに水が残るか

- 市街の上空を9つの雲が風で移動します。水蒸気の凝結、雲からの蒸発、降雨を15秒ごとに計算します。街全体は50 m間隔の96×96点で、雲量、降雨強度、吸水、地表の水を保持します。気象時計は撮影カメラや太陽の位置と独立しています。
- パン屋から南の石橋へ向かう通学路では、幅14.5 m、長さ42 mを12.5 cm角の38,976区画に分けました。庇が受けた雨を店ごとに集め、時間をかけて一部を雨樋や軒先から路面に戻します。石への吸水、雲量に応じた蒸発、排水を差し引き、水位の高い区画から低い区画へ流します。4分ごとに計算結果をメモリーに残し、巻き戻し時は指定時刻まで再計算します。
- 通りの縦断勾配に、石の不陸と修繕、側溝、11通りの車輪の軌跡を重ねました。窪みの深さは数mm。水の移動と、近くでの陰影や視差に使います。車両の走行でその場で地面を削る処理や、歩行判定と静止GLBの変形は含みません。ほかの通りでは粗い水量と石の凹凸を使います。
- 近景の水たまりは、石の表面の凹凸を越えた水量に応じて窓や空を反射します。降雨時は石畳と運河に波紋が出ます。雨筋はワールド座標で手前の面まで描きます。庇の遮雨は通学路の簡略形状です。屋根を一枚ずつ流れる水、風向きに伴う吹き込み、地下水路は計算しません。気象と排水の係数は背景美術向けの仮定です。

### 試写を再現する

下のビルド手順で `$exe` を設定し、未使用の出力先を選びます。気象を指定してビューアーを起動する場合は `& $exe --sky 1450 100 35` とします。引数は空番号（1〜999999）、初期水蒸気量（0〜160%）、経過分（0〜120）の順です。

```powershell
& $exe --raincheck ./tmp/raincheck_r03 | Out-String
if ($LASTEXITCODE) { throw 'Rain check failed' }
& $exe --rain 1280 24 ./tmp/shower_r01 | Out-String
if ($LASTEXITCODE) { throw 'Rain plates failed' }
& $exe --shower 72 1152 12 ./tmp/shower_film_r01 | Out-String
if ($LASTEXITCODE) { throw 'Rain film failed' }
ffmpeg -n -nostdin -hide_banner -loglevel error -framerate 24 -start_number 0 -i ./tmp/shower_film_r01/%d.png -an -c:v libx264 -threads 4 -preset medium -crf 16 -pix_fmt yuv420p -movflags +faststart ./tmp/shower_r01/rain.mp4
if ($LASTEXITCODE) { throw 'Movie encoding failed' }
Copy-Item -LiteralPath ./tools/rain.html -Destination ./tmp/shower_r01/index.html
& $exe --rainshot ./tmp/shower_r01/0_3.rain 1280 24 ./tmp/raincheck_r03/reshoot.png | Out-String
& $exe --recall ./tmp/shower_r01/0_3.rain
```

`--rain` は8構図で、空1450の0、15、25、35、47、70、120分と、空18の35分を撮ります。構図ごとに照明を固定し、気象の1分を風と運河の1秒に対応させます。`--rainquick` は空1450の35分だけを試す8枚版です。`--shower` は1カットのコマ数（2〜240）、幅、サンプル数、出力先を受け取ります。7カットで気象の時間を縮め、風や雨粒は24 fpsで動かします。上の例は無音21秒です。

`index.html` の写真を選ぶと、左右それぞれの時刻を選べます。境目をドラッグして窓やわだちを比較します。Escで4枚表示に戻ります。`--recall` は指定した撮影データで停止したビューアーを開きます。`--rainshot` は指定した幅（320〜3840、16の倍数）とサンプル数（1〜256）で別のPNGを新規出力します。

## 窓辺の暮らし

**Shift + J** を押すと残照の食堂に移ります。もう一度押すと、窓のすぐ外から、赤い敷布を挟んだふたりの食卓をのぞけます。**T** で宵から朝に戻し、ガラスの向こうのスープと、手前に映るパン屋の天幕を見比べてください。**Y** で湯気や風を止め、**Shift + I** で同じ瞬間の窓を従来の表現と比較できます。

| 順番 | Shift + J で巡る場所 | 見どころ |
|---|---|---|
| 1 | 食堂の窓辺 | 手前の大鍋と、吊り灯の下の食卓 |
| 2 | ふたりの食卓 | 湯気の奥の食器棚と、ガラスに重なる夕空 |
| 3 | 白猫の喫茶店 | 朝の曇りと拭き跡、青緑のカーテン |
| 4 | 製本屋の棚 | ガラスに映る対面の店と、奥まで連なる背表紙 |
| 5 | パン屋の朝 | 外の瓶とパンの間から見える棚 |
| 6 | 花屋の窓 | 吊り鉢の向こうの映り込み |
| 7 | 河岸の家 | 上階のカーテンと灯りの濃淡 |
| 8 | 灯りの落ちる道 | 大鍋の台で遮られた窓明かりと軒灯の反射 |
| 9 | 窓のかたち | 白猫のテラスから石畳に伸びる窓枠と腰掛けの影 |

### 窓の手前と奥

- 建物台帳の154店舗と354軒の住宅が対象です。通りに面した通常の窓から、業種別9室と住居用1室の共通モデルが見えます。上階は住居用です。隣の窓から同じ階を見ても食卓や棚がつながり、歩くと手前の器と奥の棚が異なる速さで動いて見えます。外からの撮影用で室内には入れません。側窓、屋根裏、遠景用の建物は従来のままです。
- 窓まで約9 m以内で室内と街の映り込みを描き、9〜24 mで簡略化した窓に移ります。29〜64 mで従来の遠景に戻ります。水面などに映った窓も簡略化します。窓の反射は約42 mまでの最初の面を簡易照明で描き、それより先は空を使います。合わせ鏡は計算しません。
- 朝は縁に結露を残し、ガラス面に固定した水滴と拭き跡を近距離だけに描きます。夕方は店ごとに点灯時刻を少し変え、食堂にはスープの上に揺れる湯気を重ねます。路面の灯りは窓枠の形を使った投影です。店先の台や椅子が光を遮ります。これらは専用レンダラーの表現で、静止GLBには含まれません。

### 窓辺の試写を再現する

ビルド後、未使用の出力先を選びます。`--windows` は9構図 × 4時間帯 × 新旧の72枚を同じ風・水の時刻で撮ります。`--panes` は各構図の代表時刻だけを撮る短縮版です。第1引数は幅320〜3840画素で16の倍数、第2引数は1〜256サンプルです。

```powershell
& $exe --windows 1280 16 ./tmp/panes_r01 | Out-String
if ($LASTEXITCODE) { throw 'Window plates failed' }
& $exe --lamplight 72 960 12 ./tmp/glasswalk_r03 | Out-String
if ($LASTEXITCODE) { throw 'Window film failed' }
ffmpeg -n -nostdin -hide_banner -loglevel error -framerate 24 -start_number 0 -i ./tmp/glasswalk_r03/%d.png -an -c:v libx264 -threads 4 -preset medium -crf 16 -pix_fmt yuv420p -movflags +faststart ./tmp/panes_r01/windows.mp4
if ($LASTEXITCODE) { throw 'Movie encoding failed' }
Copy-Item -LiteralPath ./tools/windows.html -Destination ./tmp/panes_r01/index.html
& $exe --windowbench | Out-String
& $exe --windowplay 50 | Out-String
```

`--lamplight` は1カットのコマ数（2〜240）、幅、サンプル数、出力先を指定します。上の例では5カットを24 fpsでつなぎ、15秒の無音映像を作ります。libx264対応のFFmpegが必要です。`index.html` をブラウザで開くと、4つの時間帯、左右の比較、映像の5つの場面を切り替えられます。画像を選んで比較に入り、境目をドラッグします。Escで4枚表示に戻ります。

## 梢を渡る風

**Shift + N** で風を見る6つの構図に移ります。2番目の「枝分かれ」で **Shift + F** を押すと、同じ木で「風・一体」と「風・しなり」を切り替えられます。初期状態は「風・しなり」です。**Y** で風と水を止め、**.** と **,** で1コマずつ進めたり戻したりできます。

| Shift + N の順番 | 見どころ |
|---|---|
| 1　ヤナギと石畳 | 根元と街灯を目印に、高い枝と低い枝の動きを見る |
| 2　枝分かれ | 幹と大枝の付け根を固定したまま、枝が弧を描く |
| 3　風を受ける梢 | 下に垂れた房の先が少し遅れて風を追う |
| 4　花屋の鉢 | 鉢に掛かる葉が、葉脈に沿ってしなる |
| 5　白い花 | 茎の動きに合わせて花芯と花びらが一緒に傾く |
| 6　木漏れ日 | カエデの葉の隙間を通った光が石畳を横切る |

### 根元と先端の動き

- v016では幹を固定し、9本の枝を共通の支点で一緒に回していました。v017では通学路の104本、計936本の大枝に各4区間を設けました。幹は固定したまま、各枝の付け根からの長さに応じて曲げ角と応答の遅れを増やします。区間ごとに元の長さを保ち、先端の位置と向きを遠景の平面と近景の立体で共有します。
- [しなりの計算](renderer/flex.hpp)では、枝や茎に沿って測った距離の割合を u とし、曲げ角の重みを `u² × (1.5 − 0.5u)` としました。下垂する枝や草にも使えるよう、上下方向に依存しません。大枝はJoltの6秒の風の記録と周期的な揺らぎで駆動します。樹種ごとの硬さと応答時間は美術上の調整値です。
- [小枝と茎の動き](renderer/breeze.hpp)は6秒周期です。4種の枝先と4種の鉢植え・花壇の立体を、種類ごとに一度だけ変形します。隣り合う枝や茎は、位相や曲がり方を変えています。同じ種類の立体を使う場所どうしでは、小さな揺れを共有します。花びらと花芯は茎先に固定します。
- 3,447株の近景用モデルが対象です。遠くの花の平面、壁の蔦、郊外の木立、地面の草は従来のままです。1枚ずつの葉の空気抵抗や接触は計算しません。動く形状は専用レンダラーで描き、日影、軒灯の影、水面の映り込みにも使います。静止GLBには含めません。

### 同時刻の映像と検査

```powershell
# ビルド後、未使用の出力先を指定
& $exe --sway 144 768 8 ./tmp/wind_r02 | Out-String
if ($LASTEXITCODE) { throw 'Wind exposure failed' }
python -B tools/wind_review.py ./tmp/wind_r02 ./tmp/breeze_r02
& $exe --swayplay 60 | Out-String
```

`--sway` は6構図を2通り、光と時刻をそろえて撮影します。第1引数は6秒間から取り出すコマ数（1〜144）、続いて横幅（320〜3840、16の倍数）、サンプル数（1〜256）です。上の例では1,728枚、約1.2 GiBのPNGを書き出します。既存の試写は上書きしません。

`wind_review.py` は144コマ、横768画素の素材を使い、左右を同期した36秒の `wind.mp4` と `index.html` を新しいフォルダに作ります。Windowsの游明朝・游ゴシック、drawtextとlibx264を使えるFFmpegが必要です。ページでは左右の比較、片側の拡大、場面の反復、コマ送り、低速再生ができます。

## 木漏れ日の通学路

Shift + N の最初の構図では、橋詰から噴水広場へ向かう道のヤナギが見えます。**Shift + B** で従来の樹冠と、近い枝から立体に切り替える描画を比べられます。**Y** で風を止めると、同じ姿勢のまま影の輪郭を比べられます。

**Shift + V** を押すたびに、次の8つの撮影地点へ順に移ります。

| 順 | 撮影地点 | 見どころ |
|---|---|---|
| 1 | シナノキ | 葉柄のところでくぼむハート形と、細く引いた葉先 |
| 2 | カエデ | 五つの葉先の間にのぞく壁や空 |
| 3 | ナラ | 太い主脈から広がる丸い葉縁 |
| 4 | ヤナギ | 弧を描く細長い葉と、房の重なり |
| 5・6 | 花壇のそば、広場の石畳 | 枝に合わせて動く木漏れ日 |
| 7・8 | 河岸の梢、並木通り | 建物や川を背景にした樹冠と、遠くの木へのつながり |

### 木の形と風

通学路周辺の街路樹104本を対象にしました。並木をシナノキ、広場の一角をカエデ、河岸をヤナギ、坂や外側の通りをナラとする美術上の配植案です。樹高、敷地、幹と大枝の位置はv015から引き継いでいます。郊外の木立と壁の蔦は従来の描画です。

| 形の手本 | 本数 | 共有する枝1種類の三角形数 |
|---|---:|---:|
| シナノキ | 26 | 26,992 |
| カエデ | 7 | 24,864 |
| ナラ | 52 | 42,952 |
| ヤナギ | 19 | 31,718 |

- 1本あたり9か所、計936か所の枝先で4種類の枝を共有します。立体の葉に切れ込みや反りをつけ、葉脈と色むらは葉の表面に描きます。幹には縦に割れた樹皮と根元の湿り気を加えました。
- 縦900画素を基準に、枝先の見かけの大きさが178画素以下なら従来の6枚の面を使い、360画素以上なら立体の枝を使います。その間は光線ごとに立体を選ぶ割合を増やします。画角を狭めて撮ると、離れた木にも細部が現れます。
- 形を選ぶ基準は風で動く前の位置です。Joltの風に連動した枝ごとの姿勢を、葉、枝、日影、水面の映り込みで共有します。葉の1枚ずつに独立した物理演算はありません。移動中の1サンプル表示では、切り替え中の輪郭や木漏れ日に粒が残ることがあります。写真は **P** で撮影できます。

## 花屋で葉の影を見る

Page Up で花屋の鉢を並べた「水やりのあと」（O1）に立ちます。葉先が鉢の縁を越えたところで、素焼きの面に影が伸びています。

- **Shift + G** で白い花に寄ります。横を向いた花びらの反りや、薄紅の筋、花芯の小さな粒を見てください。**Shift + O** で花壇や鉢植えを従来の平面と自動切り替えの間で往復できます。
- **Shift + K** でパン屋の軒下へ移ります。**Shift + L** で軒灯の影を切り替えると、赤い扉を斜めに横切る影や花の下の暗さを比較できます。太陽の影はどちらでも残ります。
- **Page Up** で最初の鉢に戻り、続けて **8** で花屋の全景へ。ホイールで画角を狭めると、離れた位置からでも画面を大きく占める株の細部が現れます。

### 近くの花と遠くの花

鉢、吊り籠、花壇、窓辺の花箱などの3,447株で、花のつく3種と葉だけの1種を共有します。茎、葉の折れ目、花びらの反り、花芯を立体で作り、葉脈や色のにじみは曲面上で描きます。モデルは合わせて71,704三角形。GPUの常駐データの増加は約9.94 MiBです。この花壇用の設定は壁の蔦には適用されません。

画面の高さを900画素としたときの株の見かけの幅で判定します。62画素以下では従来の絵を貼った面を使い、126画素以上では立体にします。その間では光線ごとに立体を使う割合を増やします。影と運河の映り込みにも同じ選択を使います。移動時に自動画質の解像度が変わっても距離の基準は一定です。切り替わる範囲では、移動中の1サンプル表示で細かい粒が見えることがあります。

軒灯の影はカメラから12 m以内で、各点から5.8 m以内にある灯りのうち最も強く照らす1灯だけを調べます。立ち止まると光源に幅を持たせて影の縁をぼかします。移動中は光源の中心を使います。水面に映る像の中では軒灯の影の再計算を省きます。

## 食堂の前で光を見る

Page Down で食堂の敷居（P1）に移ります。Y で風と水の時刻を止め、T で光を順に切り替えます。**/ キー**で同じ構図のまま材質の光を v013 と v014 で比較できます。テンキーの ÷ でも切り替えられます。操作案内に「質感なし」と出たら Backspace で建材の質感を戻してください。

- **朝霧**　敷居の中央には、靴底で磨かれた淡い青の帯が見えます。パン屋の前では湿った敷石が低い空を拾います。
- **晴れ間**　敷石の高い面から水気が引き、目地沿いに濃い色が残ります。食堂の扉は軒の陰にあり、塗り直した下半分と剥がれた縁で艶が変わります。
- **残照**　窓の金色が足元に届き、真鍮の取っ手の上側と、鍵穴の周りのくすみが見分けやすくなります。
- **宵灯り**　軒灯の光が取っ手に小さく映ります。少し引くと、通りでは濡れた石を伝って灯りが途切れ途切れに続きます。

[材質の反射](renderer/reflections.cuh)は空と道からの照り返しを色の帯で近似し、既存の太陽の影と軒灯の位置、視線、木目や石の法線、手入れの跡を使います。カメラから10 mまでは効果を保ち、32 mまでに従来の表現へ戻します。水面に映る街は従来の描画のままです。濡れ方は時間帯に応じた美術設定です。降雨の履歴や水の移動は計算しません。

## 自動画質で街を眺める

起動時は「自動」です。日周再生では太陽が動くため、明暗の差を以前のフレームから持ち越す処理を止めます。Yで止めると通常の静止画の積算に戻ります。固定の光で見るにはTを使います。Page Down で食堂の前へ移って手を離し、敷居の石と真鍮の取っ手を見てください。Page Down のあと 8 で水路沿いの二軒、Enter で宵の運河へ。壁の明暗や窓枠が落ち着いたまま、水面では灯りが動きます。

v013 ではカメラを止めたとき、最初の16フレームで陰影と輪郭を計算します。17フレーム目に基準となる光線を調べ、以降のフレームではその差を使って、同じ構図の環境遮蔽の計算を省きます。移動直後の約0.14秒に加え、60 fps なら約0.28秒が準備時間です。

- 水面、布、揺れる看板、船などはその時刻の形と色を描きます。前を横切った物が去ると背後の壁の陰影に戻ります。準備中に隠れていた部分は1サンプルで描き直します。
- 視点、画角、光、解像度、材質の切り替えで前の構図の計算を破棄します。移動中の簡易描画、軽量・精細モード、停止時の積算、写真と連番の描画は従来どおりです。
- 陰影はその視点で計算した近似です。細く動く輪郭や水面に細かな変化が残り、動く物が壁に落とす間接的な陰影は毎フレーム計算し直しません。

## 街を歩く・撮る

この版のZIPを展開した場合は `Astrafora.exe` を起動します。秋の17時30分、西向きの運河から始まります。Gitから取得した場合は下の手順でビルドします。

| 操作 | 見えるもの |
|---|---|
| Shift + Home、Shift + Page Up／Down、Shift + Insert、Shift + Backspace | 天体観測の5視点、四季、星見、旧星図の復元 |
| Shift + Enter、Shift + Y、Shift + 0 | 夜の9視点を巡る、星空の条件を変える、見どころの時刻に進めて停止 |
| Shift + Tab | 星空の夜に雲の照明を比較 |
| Shift + 4、Shift + 5、Shift + 6 | 雲と街の8視点を巡る、雲と光の連動を切り替える、5つの時刻に移動して停止 |
| Shift + 1、Shift + 2、Shift + 3 | 軒先の8視点を巡る、雫と水しぶきの切り替え、気象を固定して5分の1速 |
| Shift + Z、Shift + H | 落ち葉の8視点を巡る、葉と水はけの変化を切り替える |
| Shift + C、Shift + R | 雨の8視点を巡る、気象を切り替える |
| Shift + J、Shift + I | 窓の9視点を巡る、室内・映り込み・窓明かりの新旧を切り替える |
| Shift + N、Shift + F | 風の6視点を巡る、一体の揺れとしなりを切り替える |
| Shift + V、Shift + B | 街路樹の8視点を巡る、立体の葉と幹の質感を切り替える |
| Shift + G、Shift + K | 白い花に寄る、パン屋の軒灯の下を見る |
| Shift + O、Shift + L | 花壇・鉢植えの自動切り替え、軒灯の影を個別にオン・オフ |
| Page Up、続けて 8 | 花屋の鉢の前から店先の全景へ |
| Page Down のあと 8、続けて 5 | 運河沿いの二軒から青い家の花箱へ |
| Page Down、続けて 2 または 9 | 食堂の敷居から白猫の店の取っ手、または食堂の全景へ |
| Insert | パン屋前の石畳。地面に近い位置から商店街を見る |
| / またはテンキーの ÷ | 材質の光を v013 と v014 で切り替え |
| T、Shift + T | 朝霧、晴れ間、残照、宵灯りを順送り・逆送り |
| Y、−、Delete、Backspace | 再生停止、家ごとの補修跡、看板と足元の汚れ、建材の質感を切り替え |
| 左ドラッグ、ホイール、WASD、Q / E | 見回す、画角を変える、移動する、下降・上昇する |
| Z | 自動、軽量、精細の順に画質を変更 |
| H、M、P、Esc | 操作案内、地図、撮影、終了 |

P で撮った写真は実行ファイルの隣の `Pictures/` に入ります。制作に使う写真は保管先へ複製してください。

## ソースから起動する

Windows、PowerShell 7、Visual Studio の C++ ツールセットと CMake、Ninja、CUDA Toolkit、Python 3 を使います。開発時は先に[圧縮用の環境](tools/TEXTURE_LIBRARY.md#ビルドを選ぶ)を準備します。動作確認環境は RTX 4060 Laptop GPU、CUDA 12.8。CUDA のビルド指定は `sm_89` です。

この環境では CUDA コンパイル時に文字コードに関する警告 C4828 が出ています。実行ファイルの生成、操作試験、静止画出力と GLB の検証は通過しています。

リポジトリのルートで実行します。初回は固定版の [Jolt Physics](renderer/Physics/Jolt-LICENSE.txt) を取得し、SHA-256 を検査します。手元に同じ配布ファイルがあれば `-LocalArchive` にパスを指定できます。

初回のフルビルドでは [Steam Audio 4.8.1](https://github.com/ValveSoftware/steam-audio/releases/tag/v4.8.1) の公式SDKとライセンスも `curl.exe` で取得します。[取得手順](tools/steam_audio.py)でSHA-256を照合して `tmp/phonon_r01/` を再利用します。Windows x64 版の `phonon.dll`、`SteamAudio-LICENSE.txt`、`SteamAudio-THIRDPARTY.md` を実行ファイルと同じ場所に置きます。DLLを読み込めない場合はビューアーで通常ステレオを使えます。立体音響の検査と試聴書き出しにはDLLが必要です。

```powershell
./Build.ps1 -Run build_r01
$exe = './tmp/build_r01/Astrafora.exe'
& $exe --check | Out-String
& $exe
```

番号を省略すると空いているビルド番号を選びます。過去のタグを確認するときは、版ごとに新しい作業先を用意するとビルドの混在を防げます。

### 街路樹の見比べ方

```powershell
$trees = './tmp/canopy_r01'
& $exe --trees 1600 32 $trees | Out-String
if ($LASTEXITCODE) { throw 'Tree exposure failed' }
Copy-Item -LiteralPath ./tools/avenue.html -Destination "$trees/index.html"
```

`--trees` は8地点×2構図×2通りの32枚を出力します。各組の視点、光、風と水の時刻（0.6秒）、サンプル数は同じです。比較用の `_card` では従来の樹冠と幹、`_leaf` では近景の立体化と樹皮を有効にします。鉢植えと軒灯は両方で有効です。出力先の `index.html` を開き、仕切りを左右に動かして確認できます。

```powershell
$walk = './tmp/treewalk_r01'
& $exe --treewalk 72 960 16 $walk | Out-String
if ($LASTEXITCODE) { throw 'Tree reel failed' }
ffmpeg -n -framerate 24 -start_number 0 -i "$walk/%d.png" -an -c:v libx264 -crf 16 -pix_fmt yuv420p -movflags +faststart "$trees/avenue.mp4"
```

`--treewalk` の最初の引数は短いカットのコマ数（2〜300）です。ヤナギへ寄るカットはその2倍、カエデと花壇の木漏れ日は各1倍。上の例では6秒、3秒、3秒の計12秒です。ブラウザがMP4に対応していれば比較ページからも再生できます。どちらの撮影も未使用の出力先、横320〜3840の16の倍数、1〜256サンプルを指定してください。

```powershell
& $exe --treebench | Out-String
& $exe --treeplay 40 | Out-String
```

- `--treebench` は街路樹の表現だけを切り替えます。横960の移動相当と、横1280の履歴を使わない1サンプル描画を各条件で31回ずつ測定します。`BRANCH` の列は横幅、カメラ番号、従来・自動の中央値、従来・自動の95パーセンタイル（ms）です。0はカエデの寄り、−1は花壇の木漏れ日を表します。
- `--treeplay` はビューアーの自動画質で8構図と移動1経路を再生し、各組で従来の樹冠と距離連動を測定します。切り替えの順番は組ごとに交代します。`TREEPLAY` の列は画質、街路樹（0は従来、1は距離連動）、撮影地点（0〜7、8は移動）、状態、コマ数、横幅の最小・中央値・最大、描画と転送の中央値、表示処理の中央値、待ち時間を含む1コマの中央値と95パーセンタイル（各ms）、fps、33.3 msを超えたコマ数です。

### 花と軒灯の比較

```powershell
$plates = './tmp/plants_r01'
& $exe --plantlight 1600 32 $plates | Out-String
if ($LASTEXITCODE) { throw 'Plant exposure failed' }
Copy-Item -LiteralPath ./tools/plants.html -Destination "$plates/index.html"
& $exe --plantbench | Out-String
```

`--plantlight` で未使用のフォルダに40枚を撮影します。比較用の `_card` は平面の植栽、`_model` は距離に応じた植栽、`_lamp` はさらに軒灯の影を加えたものです。同じカメラ、同じ時刻のまま切り替えます。光源自体はどの宵景にもあります。ブラウザで `index.html` を開くと7つの撮影地点と、通りに沿って花屋までの距離を変えた5地点を選べます。

```powershell
$walk = './tmp/plantwalk_r01'
& $exe --plantwalk 192 960 16 $walk | Out-String
if ($LASTEXITCODE) { throw 'Plant walk failed' }
ffmpeg -n -framerate 24 -i "$walk/%d.png" -an -c:v libx264 -crf 16 -pix_fmt yuv420p -movflags +faststart "$plates/approach.mp4"
```

映像は白猫の店から花屋に向かう8秒間です。MP4を読み込めるブラウザでは比較ページに「通りを歩く」が加わります。`--plantwalk` は2〜1200コマを出力できます。どちらの撮影も横幅は320〜3840の16の倍数、1〜256サンプルです。既存の出力先がある場合は別の番号を選んでください。

`--plantbench` では、植栽の自動切り替えと軒灯の影を一緒にオン・オフします。6構図で順番を交互に変え、暖機後に各31回測ります。`PLANT` の列は横幅、カメラ番号、オフ・オンの中央値、オフ・オンの95パーセンタイル（ms）です。横960は移動相当、横1280は履歴を使わない1サンプル描画です。実際の自動画質で立ち止まった後の速度は `--session` で確認できます。

### 材質と光の比較

```powershell
$plates = './tmp/surfaces_r01'
& $exe --materials 1600 32 $plates | Out-String
if ($LASTEXITCODE) { throw 'Material exposure failed' }
Copy-Item -LiteralPath ./tools/materials.html -Destination "$plates/index.html"
& $exe --materialbench | Out-String
```

`--materials` は未使用の出力先に、P1・N1・P9・P2・O1・P8 を4つの光で撮影します。風と水は0秒に固定し、同じカメラ、画角、サンプル数のまま反射だけを切り替えて48枚を書き出します。指定できる横幅は320〜3840の16の倍数、サンプル数は1〜256です。

出力先の `index.html` をブラウザで開くと、時間帯を並べて見られます。写真を選んで仕切りをドラッグすると左に旧版、右に新版が現れます。Esc で一覧に戻ります。HTMLと画像は同じ場所で使います。

`--materialbench` は同じ6構図で反射の切り替え順を交互に変え、各条件6回の予備描画後に31回ずつ測ります。`LIGHT` の各行は横幅、カメラ番号、旧・新の中央値、旧・新の95パーセンタイルです。単位はミリ秒。横960は簡易描画、横1280は通常の1サンプル描画で、静止中の履歴は使いません。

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

最後の検査には NumPy と Pillow を使います。v009〜v036 の静止GLBは同じです。街路樹の葉、近くの花や軒灯の影、窓辺の擦れ、敷石の濡れ方など、版ごとの違いは各版のレンダラーで再現します。

### ちらつきの再検査

```powershell
& $exe --stability './tmp/stability_r01' | Out-String
& $exe --smoke | Out-String
& $exe --session 2 0 40 | Out-String
```

`--stability` には未使用の出力先を指定します。自動画質を1280 × 720に固定し、同じ構図の33・34コマ目の画像を保存します。`fixed8` は時刻を固定した33〜49コマ目の隣接16組で、RGBのどれかが8階調を超えて変わった画素の平均割合です。`live8` は時刻を1/60秒ずつ進めたときの割合で、水や布の動きも数えます。`MAEvs16` は16サンプルで描いた基準画像とのRGB平均絶対誤差です。

#### v038 実測

- `--ignischeck` でアルの部屋からバルコニーまで平面折れ線144.44 m、約97.56秒。毎秒60点で通行と視線を検査し、階段での設定高との最大誤差は0.016 mm。閉じた二つの扉の通行止め、開いた状態での出入り、手動移動での全経路往復を確認しました。描画に使うメッシュに対しても1,152地点で床と頭上を検査しました。CPU側のメッシュで閉じている戸板の位置は除いています。
- `--check` で市街13経路の障害・床抜けは0。敷地と平面が重なる背景住宅9棟を除き、`--housebook` の沿道508軒はv037と一致しました。`--smoke` の寮内操作・喫茶・市街切替、`--visitcheck` と `verify_glb.py` も通過しました。静止GLBは2,610,285三角形、76,960,616バイトです。
- 市街構築時の三角形は2,465,875から2,589,201へ約5.0%増加。描画開始時に表示されるGPUの固定領域は272,974,967から282,011,044バイトへ約8.62 MiB増加。寮内の灯りは区域ごとに近くの光を近似し、街全体で走査する灯具は88灯を維持しています。リアルタイム再生のフレームレートとは別の測定です。
- `--ignispreview` で800 × 450、5サンプル、毎秒12コマの連続1,171枚を撮影。`--igniswav` は48 kHz、2チャンネルで10 msずつ9,757区間。2回のWAVがバイト単位で一致し、ピークは0.33551。食堂の食器と薪のはぜる音は既存音を再利用しました。自室の扉の開き、木の廊下、石床の広間、欄干までの距離によって反響と風の聞こえ方が変わります。実機のスピーカーでの聴感は未検証です。
- 折れ線の両端にも曲がり角の補間を適用し、出発・到着点が8.75 cmずれる問題（頻度10 × 影響4 = 40）は、両端で補間幅をゼロにして修正しました。家具の楕円体が市街の軸に向き鏡が横を向く問題（頻度10 × 影響5 = 50）は、楕円体の頂点にも寮の座標変換を適用して直しました。

#### v037 実測

- `--visitcheck` は18秒を10 msずつ1,800区間検査します。入店時に敷居を一度だけ通り、同じ時刻の扉が開いていること、閉じた扉、カウンターと卓で止まり、開けた扉から出られることを確認しました。営業時間外の小鈴・茶器の停止、再試聴のPCM一致、扉と音の時刻も検査しました。入店のミキサー処理は中央値0.1183 ms、95百分位0.1540 ms、最大0.2846 msでした。
- 1280 × 720、24 fpsで432コマを撮影。18秒の両音声は同じ視点の48 kHzステレオです。13.50〜14.13秒の左右を合わせた平均電力は、遮蔽・反射を切ると−30.88 dBFS、入れると−51.01 dBFS。風などを含む区間の差です。聞き手による距離の判定は未検証です。
- 室内55,384三角形と扉4,270三角形。専用メッシュと探索用データは計4,186,616バイト。通常の窓から眺める共通室内10種を残し、該当住所だけ専用の室内を使います。静止GLBのSHA-256はv036と一致。旧版の三場面を同じ構図で描いて、工房と橋の24枚は一致、喫茶の12枚は内装と扉の変更を確認しました。過去の試聴音声16本も一致しました。
- 撮影を並行した `--echocheck` は従来の三場面3,600区間で10 ms以上が1回、26音源600区間で2回。最大はそれぞれ24.8440 ms、71.7409 msでした。36秒の無音出力試験では再生待ちの最小残量4,800フレーム、空になった回数0。音声装置の実音や、あらゆる負荷での連続再生を保証する試験ではありません。
- 手動で閉じた扉に突き当たると開閉できなくなる問題（頻度8 × 影響6 = 48）は、扉に触れる前から衝突を判定して修正しました。開き始めに取っ手の一部が消える問題（頻度10 × 影響5 = 50）は、閉じた状態から同じ扉を使い、カメラの位置から交差を判定するように直しました。

#### v036 実測

`--echocheck` と `--echoquick 1280 14` を同時に開始しました。48 kHz、立体音響あり、1区間は480サンプル（10 ms）。表は機器への転送を含めず、ミキサーの呼び出しから戻るまでの時間です。

| 条件 | 区間数 | 中央値 ms | 95百分位 ms | 最大 ms | 10 ms 以上 |
|---|---:|---:|---:|---:|---:|
| 白猫喫茶、工房、石橋 | 3,600 | 0.0896 | 0.1229 | 0.4877 | 0 |
| 26音源を同時に鳴らす負荷試験 | 600 | 0.6293 | 0.8293 | 1.8761 | 0 |

- 距離減衰をかける前の経路の振幅係数は、喫茶の扉を閉じたとき0.0660、開けたとき0.8948。工房の小鳥は見通しがよい場所で1.0000、角を回ったところで0.2928でした。120本の線分で、建物を階層から探した結果と全棟を調べた結果を照合しました。
- 三つの試聴で、効果を切り替えても音源、発音位置、再生サンプルが一致しました。同じ条件で再出力した音声も一致し、最大振幅はフルスケールの約25%でした。石橋で試験信号を止めた後の反射は時間とともに減衰し、橋を出た地点では同じ反射がありません。
- 橋台の石の中から水音が出る問題（頻度10 × 影響5 = 50）は、音源をアーチ下の水面へ移して修正しました。再生待ちが空になる問題（頻度3 × 影響6 = 18）は試作中に断続的に発生しました。描画と同時に走らせた36秒の試験で、従来の出力方式では120 msの先読みでも3回空になったため、[WASAPI の共有再生](https://learn.microsoft.com/en-us/windows/win32/coreaudio/rendering-a-stream)へ切り替えました。音声スレッドには [MMCSS](https://learn.microsoft.com/en-us/windows/win32/procthread/multimedia-class-scheduler-service) を使います。
- この端末では10 msずつ最大120 ms分を書き込みます。視点を回してから音が変わるまでには先読み分の遅れが加わります。扉と試聴カメラには、出力先の[再生待ちフレーム数](https://learn.microsoft.com/en-us/windows/win32/api/audioclient/nf-audioclient-iaudioclient-getcurrentpadding)から求めた再生位置を使います。
- 36秒の試験は3,600区間分を実際の再生速度で計算し、既定の装置へは無音を送りました。描画と同時に開始した試験では再生待ちが空になった回数は0回、補充直前の最小残量は5,280フレームでした。描画を伴わない再試験でも、空になった回数は0回でした。これはバッファの検査で、スピーカーから出た音の連続性は測っていません。
- 撮影した映像は960 × 540、毎秒24コマで計864コマです。最終ビルドで1秒ごとに描き直した36枚と試聴用のWAV 6本がすべて一致しました。従来の試聴用WAV 10本も照合しました。静止GLBはv035と同一です。

#### v035 実測

`--headcheck` の1回分。48 kHz の480サンプル（10 ms）ごとのミキサー処理時間です。通学路は24秒分のカメラと時刻で風の入力を0.83に固定し、店先の試聴を有効にしました。描画、起動時の初期化、機器遅延は計測外です。

| 条件 | 区間数 | 中央値 ms | 95百分位 ms | 最大 ms | 10 ms 以上 |
|---|---:|---:|---:|---:|---:|
| 通学路・通常ステレオ | 2,400 | 0.0400 | 0.0709 | 0.1149 | 0 |
| 通学路・立体音響 | 2,400 | 0.0732 | 0.1246 | 0.4009 | 0 |
| 立体音響・26音源同時 | 600 | 0.3018 | 0.4488 | 0.8519 | 0 |

- 左右からのインパルスで同側の耳がそれぞれ14.20 dB、15.40 dB強く、正面の1 mから12 mへの移動で12.61 dB低下。正面と背後、上と下で応答の差を確認しました。聞き手が方角を当てられるかは別途試聴が必要です。
- 末尾の音と次の音が同じ枠を使うときは、無音入力で最後の入力窓を送り出してから、残りの544サンプルを後続の2区間に分けて加算します。最後の1サンプルで鳴る音と、直後に始まる別音を重ね、二つの単独出力の和と比較しました。
- 同じ立体音響を2回出力したPCMが一致し、音の発生時刻・場所はステレオと共通でした。従来の `--sound` の4本はv034のWAVと一致しました。
- 既定の出力装置に無音で240区間を送信し、再投入前の待ち行列が空になった回数は0。
- 別プロセスで `--walkquick 1280 12` を描画中にも同じ検査を実施しました。1枚目から14枚目までの間に検査が収まり、立体音響の95百分位は通学路で0.1368 ms、26音源で0.5580 ms。10 msを超えた区間と無音出力の待ち行列が空になった回数はともに0です。描画と音響を同じウィンドウで長時間動かす試験は含みません。

試作時に見つけた不具合の評価です。頻度・深刻度は各10段階の開発上の見積もりです。

| 症状 | 頻度 | 深刻度 | 対応 |
|---|---:|---:|---|
| 余韻が1区間に収まらず立体音響の初期化に失敗 | 10 | 8 | 実測した残りサンプル数で必要な区間を確保し、末尾の音を検査 |
| ブラウザの独立再生で音声間に約30 msのずれ | 6 | 4 | 同じ音声時計で開始位置を指定し、途中再生や繰り返しを含む7組で指定値の一致を検査 |

#### v034 実測

- `--soundcheck` で営業時間中の10分に来客5回、閉店中と試聴オフでは0回。無風では看板が鳴らず、風があっても来客数は同じでした。2,400ブロックの再現、異なるカメラでの音源位置と時刻、通常の出力デバイスへの無音送出を検査しました。
- `--sound` の2本の比較では、木枠を1.52秒、鉄輪を6.27秒、鈴を9.03秒に配置しました。最初の試聴では小鳥の声が鉄輪と重なったので、比較用だけ最初の二音の間に小鳥が一度鳴きます。実際の通りでの頻度は再現していません。10 ms 分の合成にかかった時間の95パーセンタイルは通常の通りが0.0672 ms、3音入りが0.0680 ms でした。この差は一試行の値です。
- `--check`、`--smoke`、`--gustcheck` を通過。実行ファイルは試聴用の3点を内蔵し、音素材フォルダがない環境でも再生できます。静止GLBの照合値は v033 と一致しました。

#### v033 実測

- RTX 4060 Laptop GPU、960×540、1サンプル。風の試写用5視点のうち、パン屋と石橋を使いました。空と雨量を固定し、旧版の揺れと自然風を交互に描画しました。各42フレームの中央値はパン屋で10.466 → 10.735ミリ秒、石橋で7.077 → 7.459ミリ秒。95パーセンタイルは順に10.896 → 11.465、7.754 → 8.433ミリ秒。GPUの読み戻しまでを含み、ウィンドウ表示や自動画質調整は除きます。
- 露光時刻と観測位置を固定して気象だけを変えると、通学路の風の強さは雲の到着前で0.352、雲の下で0.565。雨量約9.57 mm/h の同じ空で60秒間測ると0.271〜0.958でした。いずれも相対値です。
- 24秒間に0.25秒ごとに調べた最大値を微風と強風で比較しました。吊り看板の傾きは2.11°と10.36°、舟の上下方向の変位は13.5 mm と38.2 mm、三角旗の変位は抽出した頂点で9.5 cm と45.3 cm。もやい綱の接続と長さの最大誤差は0.006 mm 以内でした。雨量や路面の貯水量は風の切替で変わりません。
- `--gustcheck` は5視点×4モードを別の構図に切り替えてから記録を読み戻し、同じ画像に戻ることを確認します。静止GLBはv032とバイト単位で一致します。

- 14構図で時刻を止めたプレビューの画素差は最大0でした。v021の雨粒の撮影記録をv032とv033で再描画したPNGが一致し、自然風の2カット目も撮影記録から別プロセスで同じPNGを再現しました。市街の検査、ビューアー操作、雨粒の接地、路面の水収支、パン屋の時刻表、音声の検査も通過しています。

#### v032 実測

- `--soundcheck` で通学路を移動するカメラと出発点に置いた固定カメラを比較しました。24秒間、10ミリ秒刻みの全2,400区間で、各効果音の種類、再生位置、音源の座標が一致し、視点に応じた聴こえ方は変わりました。別プロセスで書き出した二作品のWAVもそれぞれ一致しました。
- 通学路の靴音を生成していた処理を外すことで、共通の乱数列を使う鳥やカップのタイミングも前作から変わりました。通学路のラウドネスは−28.9 LUFS。「煙突の向こう」のWAVはv031とバイト単位で一致しました。音声を付けた前後で両作品の復号映像は一致し、通学路の12秒の撮影記録から同じPNGを再現できました。
- 通学路で10ミリ秒分の合成時間は中央値0.057ミリ秒、95パーセンタイル0.072ミリ秒。前版同様に天候計算、初期化、記録、GPU描画、再生機器の遅延は含みません。市街と操作の検査、静止GLBの照合、既定デバイスでの無音バッファ検査も通過。試聴は書き出し音で行いました。

#### v031 実測

- 散歩は1280 × 720、12サンプル、24 fps、全576コマ。全32歩で、10〜14秒間の靴音は0回。12秒の画像を撮影記録から再現し、PNGのSHA-256が一致しました。前作の映像は1152 × 648、全672コマで、音声を加えた前後の復号映像が一致しました。
- [音の検査](renderer/sound_study.hpp)で左右、距離、同じ散歩2回の全2,400区間、品出しと時刻送り、窯と深夜を確認。別プロセスで2本ともWAVのバイト列が一致しました。各WAVのラウドネスは約−26.3 LUFS。通学路の真のピークは−5.7 dBTP、窯は−3.8 dBTP。AACを復号した各チャンネルとWAVの相関は0.994以上です。
- 初回の書き出しで測った10ミリ秒分の合成時間は、散歩で中央値0.057ミリ秒、95パーセンタイル0.078ミリ秒。窯で0.071／0.092ミリ秒。天候計算、初回の音源作成、録音書き込み、GPU描画、再生機器の遅延は含みません。フレームレートは未測定です。
- [Windows音声出力](renderer/audio_device.hpp)で既定の機器へ無音の6区間を送り、完了を確認しました。視聴には書き出し音声を使用し、端末のスピーカーからの実音は未確認です。`--smoke`、`--check`、`--bakecheck`、静止GLBの照合も通過しました。

#### v030 実測

**店先と再現性**　`--bakecheck ./tmp/ovencheck_r01` で8,752面の対応と全商品の登録を照合しました。秋の基準日の翌朝を含む14日間を1分刻みで検査し、仕込み前と閉店後の品物、追加の焼き上がりまでの在庫、熱、煙、空の板から湯気が上がらないことを確認しました。営業中の状態を入れ替えた後に9地点を再撮影し、店を切り替えた各画像がそれぞれ復元できました。運河の対照カットは両条件で一致しました。

| 秋の翌朝から | 火入れ | 生地を入れる | 焼き上がり | 初めの蓄熱量 |
|---|---|---|---|---|
| 一番窯 | 4時17分 | 5時27分 | 6時00分 | 0% |
| 二番窯 | 8時59分 | 9時59分 | 10時32分 | 23% |
| 三番窯 | 13時27分 | 14時27分 | 15時00分 | 24% |

時刻は分に丸めました。空番号1450、水蒸気64%。販売台の蜂蜜パンは6時12分に36個、8時30分に19個、18時30分には1個です。前作で午前4時15分の売り台が満載だった状態（頻度10/10、深刻度3/10）は、旧記録の再現と比較用の表示で確認できます。

**撮影**　比較8組と定点20枚、計36枚（1440 × 810、18サンプル）を検査。4時15分の比較用画像と記録はv029の同時刻のファイルとバイト単位で一致しました。映像は1152 × 648、8サンプルで672コマ、全コマが異なり、圧縮後の映像を最後までデコードできました。336コマ目を撮影記録から別プロセスで描き直し、元のPNGと一致しました。 鑑賞ページはブラウザーの表示幅500、834、1376 pxで新旧の境界、全20時点の選択、映像との切替、矢印キーを検査しました。

**市街と操作**　`--check` と `--smoke`、日をまたぐ一週間の `--watchcheck`、`--stability` が通りました。従来14構図の時刻固定時の最大差は0。静止GLB、植栽と絵柄のアトラスはv029と一致。窓の中に10,452三角形の専用室を1つ追加しました。GPU上の室内の形状と空間分割に748,400バイト、売り台の面の切替に210,048バイトを使います。煙と湯気は追加のポリゴンを使いません。ビルド環境のCUDA 12.8のヘッダーには既知の文字コード警告 C4828 が出ました。

**固定解像度**　RTX 4060 Laptop GPU。 `--bakebench` を2回実施。各欄は同じ実行ファイルで「店頭固定」を選んだ場合から「パン屋の一日」に切り替えた場合への変化です。1280 × 720、1サンプル、転送込み、準備9コマの後の41コマを計測。往来の増減を表す台の品数だけでも、同じ画角でガラス越しに見える範囲が変わります。

| 視点 | 初回 中央値 ms | 初回 95%点 ms | 再測定 中央値 ms | 再測定 95%点 ms |
|---|---|---|---|---|
| 仕込みの灯り | 0 → 30.947 | 33.304 → 33.809 | 0 → 33.490 | 36.813 → 36.125 |
| 窓越しの窯 | 1 → 28.368 | 28.240 → 33.249 | 1 → 29.818 | 29.260 → 77.956 |
| 屋根と煙 | 2 → 15.028 | 14.530 → 16.769 | 2 → 17.603 | 15.966 → 19.750 |
| 蜂蜜パンの寄り | 3 → 29.202 | 29.457 → 32.485 | 3 → 31.274 | 33.632 → 38.978 |
| 通学の朝 | 4 → 34.910 | 33.931 → 37.186 | 4 → 40.602 | 40.902 → 44.480 |
| 8時半の売り台 | 5 → 27.962 | 27.826 → 34.129 | 5 → 32.725 | 33.681 → 35.077 |
| 夕方 | 6 → 29.565 | 30.107 → 30.837 | 6 → 33.591 | 31.843 → 35.862 |
| 深夜 | 7 → 34.592 | 34.113 → 37.914 | 7 → 37.037 | 39.200 → 39.118 |
| 運河（比較用） | 8 → 22.397 | 22.633 → 26.298 | 8 → 24.592 | 25.318 → 25.931 |

**自動画質**　`--bakeplay 60` で新版の8定点と移動を2回計測しました。非表示ウィンドウ、準備10コマ後の各60コマ、fpsは待ち時間込み、デスクトップ合成を除きます。描画幅は中央値です。

| 視点 | 初回 px | fps | 33.3 ms超 | 再測定 px | fps | 33.3 ms超 |
|---|---|---|---|---|---|---|
| 仕込みの灯り | 640 | 55.3 | 0 | 640 | 52.8 | 0 |
| 窓越しの窯 | 640 | 54.7 | 0 | 800 | 55.4 | 0 |
| 屋根と煙 | 1120 | 50.6 | 2 | 1120 | 56.9 | 1 |
| 蜂蜜パンの寄り | 640 | 52.7 | 1 | 640 | 54.1 | 0 |
| 通学の朝 | 640 | 50.3 | 2 | 640 | 43.0 | 3 |
| 8時半の売り台 | 800 | 55.5 | 0 | 640 | 33.7 | 12 |
| 夕方 | 800 | 56.0 | 0 | 640 | 54.5 | 0 |
| 深夜 | 640 | 50.7 | 1 | 640 | 51.4 | 0 |
| 移動 | 800 | 52.0 | 1 | 800 | 58.8 | 0 |

初回は540コマ中7コマ、再測定では16コマが33.3 msを超えました。8時半の売り台の再測定は、店頭固定が42.3 fps、営業中が33.7 fpsです。同じ営業中の初回は55.5 fpsでした。低下がまとまって出た時間帯は両条件とも遅く、この二回の短い測定では原因を特定できません。起こりやすさ3/10、深刻度4/10の調査事項として残します。

#### v029 実測

**夜番と天候**　`--watchcheck` で全14,566件について深夜の消灯条件と、当直の窓一つを構成するガラス13三角形を検査しました。一週間の1,681時点で水量の範囲を調べ、途中の17時刻について連続再生と直接移動で市域と通りの全格子と屋根の水量が一致しました。湿度を0にしたときの乾燥、高湿度の再現、午前0時をまたぐ連続性、再撮影も検査済みです。試作で乾いた格子の傾きが移動方法によって変わる問題（頻度8/10、深刻度6/10）を見つけ、乾いたときにも測量した勾配を保持するよう直しました。

| 初日の夕方から翌朝へ | パン屋前の雨量 mm/h | 表面の水の平均 mm | 石の中の水の平均 mm | 湿った面積の割合 |
|---|---:|---:|---:|---:|
| 18時30分 | 0 | 0.017 | 0.832 | 82.9% |
| 0時 | 0 | 0 | 0.001 | 0.3% |
| 2時45分 | 3.33 | 0.454 | 1.253 | 82.7% |
| 4時15分 | 0 | 0.038 | 1.163 | 82.5% |
| 6時15分 | 0 | 0.001 | 0.558 | 82.0% |
| 7時30分 | 0 | 0 | 0.120 | 47.0% |
| 9時 | 0 | 0 | 0.001 | 0.5% |

空番号1450、初期水蒸気64%。時刻が測定間隔の途中の場合は前後の数値を線形補間しました。水量は演出用の推定値です。

**撮影**　1440 × 810、18サンプルの106枚を確認しました。うち初日の朝の運河と石畳の2枚は、時間帯順と日付順で同じカットを撮り、撮影条件と画像の両方が一致しました。27秒の映像3本は各648コマすべて異なります。夜景帖を4通りの画面幅で開き、仕切りとグラフの操作、時刻を保った映像の切り替えも確認しました。v028の運河と時計塔、v029の雨の運河と医務室を記録から撮り直し、各PNGは元のファイルと一致しました。市街、操作、日月、日照、雨、落ち葉、雫、静止時の安定性、静止GLBの検査も通りました。

**ブラウザー表示の既知の差（頻度1/10、深刻度1/10、積1）**　夜景帖の一覧用見本を2通りのウィンドウ寸法で保存すると、左端の余白 (3,456) の1画素に差がありました。レンダラーの撮影画像には含まれない位置です。

**固定解像度**　RTX 4060 Laptop GPU。 `--watchbench` は午前2時39分から視点と時刻をそろえ、1280 × 720、通常の1サンプル描画、転送込み、準備9コマ後の41コマで測定します。左からv028の条件、消灯を加えて天候を従来の84分に固定、消灯と連続気象の順です。雨で空が曇ると画面内の計算量も変わるため、天候の違いも含んだ比較です。

| 視点 | 描画の中央値 ms | 描画時間の95%点 ms |
|---|---:|---:|
| 西を望む運河 | 13.796 → 13.834 → 14.504 | 15.629 → 15.085 → 16.138 |
| パン屋の店先 | 29.377 → 30.822 → 28.021 | 30.764 → 33.057 → 30.592 |
| 医務室 | 13.674 → 14.236 → 15.194 | 14.753 → 15.466 → 19.987 |
| 喫茶店の石畳 | 32.536 → 32.398 → 29.636 | 33.366 → 33.411 → 35.451 |

**ビューアー**　`--watchplay 60` で同じ秋の午前2時39分から、気象固定のv028相当 → 消灯と連続気象を有効にしたv029の順に示します。試験の順は視点ごとに交替。非表示ウィンドウ、自動画質、準備10コマ後の60コマを測りました。描画は転送込み、実効fpsとフレーム時間は表示待ち込み、デスクトップ合成を除きます。新版の定点8地点では56.8〜58.9 fpsで、移動を含む540コマのうち33.3 msを超えたコマは0です。 描画幅は負荷に合わせて変わります。昼間も含む一週間全体のフレームレートは未測定です。

| 視点 | 描画幅の中央値 px | 描画の中央値 ms | 実効 fps | v029のフレーム時間 95%点 ms |
|---|---:|---:|---:|---:|
| 西を望む運河 | 1120 → 1120 | 10.32 → 11.39 | 58.9 → 58.9 | 17.14 |
| 石橋の東空 | 1280 → 1120 | 14.61 → 13.14 | 58.8 → 58.6 | 17.33 |
| 時計塔と南天 | 1280 → 1120 | 8.79 → 8.55 | 58.9 → 58.9 | 17.13 |
| パン屋の店先 | 800 → 800 | 14.36 → 13.15 | 55.8 → 56.8 | 21.42 |
| 東の稜線 | 1280 → 1120 | 10.35 → 9.14 | 58.8 → 58.8 | 17.18 |
| 学園の庭 | 1280 → 1120 | 11.59 → 10.53 | 58.8 → 58.7 | 17.26 |
| 中央時計塔 | 1280 → 1120 | 10.37 → 9.06 | 58.7 → 58.8 | 17.14 |
| 医務室 | 1120 → 1120 | 11.79 → 11.75 | 58.6 → 58.9 | 17.15 |
| 移動 | 960 → 800 | 4.86 → 7.42 | 55.5 → 58.9 | 17.14 |

#### v028 実測

**暦と時計塔**　`--daycheck ./tmp/daycheck_r78` と `--smoke` で春分の東西、南中高度、四季の昼の長さ、月相、年越し、連続する二日、撮影記録の復元、時計塔四面の長短針、視点と速度の操作を検査しました。太陽の中心が地平線より上にあった時間を1分ごとに数えると、春分・秋分は各12時間、夏至16時間19分、冬至7時間41分です。地形や建物による遮蔽は含みません。

**撮影**　日月観測帖で260枚の静止画と撮影条件を照合しました。4本の48秒映像は各1,152コマです。各視点で初日と翌日を毎正時に比べ、全組で差を確認しました。観測帖を4通りの画面幅で開き、動画の再生、時刻を保った視点の変更、翌日への移動と静止画への復帰も確認しました。市街、雨、落ち葉、軒の雫、雲、日照、恒星、星図、静止時の安定性とGLBの検査も通りました。

**既知の差分（頻度1/10、深刻度1/10、積1）**　v019〜v028の18枚を再撮影し、v028の5枚を含む17枚で元のPNGとバイト単位で一致しました。v022の `openings_r01/0_3_on.rain`（1280 × 720、18サンプル）のみ、左上を原点とする (482,343) の緑が57から58になりました。v027の実行ファイルでは元の値を確認し、時計の針を追加する前の試作とv028では同じ差が出ました。v028での再撮影どうしは完全に一致します。過去版との厳密な照合には該当タグの実行環境を使用します。

**再生負荷**　RTX 4060 Laptop GPUで `--dayplay 40` を実行しました。非表示ウィンドウで、秋の22時から同じカメラと気象で夜空のみの描画 → 日周再生を比較しています。自動画質で予備描画10コマ後の40コマを測り、測定順は視点ごとに交替しました。描画時間は転送込みです。fpsとフレーム時間は表示待ちを含み、デスクトップ合成を除きます。日周再生中の定点7地点で 50.4〜58.9 fps、移動を含む320コマ中4コマが33.3 msを超えました。描画幅は負荷に応じて変わります。日中を含む長時間の値は未測定です。

| 視点 | 描画幅の中央値 px | 描画の中央値 ms | 実効 fps | 日周再生のフレーム時間 95%点 ms |
|---|---:|---:|---:|---:|
| 西を望む運河 | 1280 → 1120 | 10.55 → 11.19 | 49.6 → 58.4 | 17.97 |
| 石橋の東空 | 1280 → 1120 | 10.75 → 10.77 | 43.2 → 50.4 | 18.77 |
| 時計塔と南天 | 1280 → 1280 | 8.34 → 8.97 | 50.2 → 50.5 | 18.36 |
| パン屋の朝 | 1120 → 960 | 16.96 → 14.60 | 53.5 → 56.4 | 21.62 |
| 東の稜線 | 1280 → 1280 | 9.07 → 9.57 | 58.9 → 58.5 | 17.26 |
| 学園の庭 | 1280 → 1280 | 8.83 → 11.01 | 58.8 → 58.2 | 17.80 |
| 中央時計塔 | 1280 → 1280 | 8.04 → 9.69 | 58.9 → 58.9 | 17.26 |
| 移動 | 960 → 960 | 5.46 → 5.75 | 51.5 → 58.9 | 17.17 |

#### v027 実測

**星の大きさ**　同じカメラ、同じ夜のv026とv027の肉眼像を比較しました。5視点 × 4季節の22時、1280 × 720、14サンプル。星座を構成する星の予測位置を中心とした27 × 27画素のうち、RGBいずれかが周囲の中央値を50階調より多く上回る画素を数えました。旧星図だけにある4点を除き、軸星以外の延べ160例で明るい面積の中央値は56 → 15.5画素、軸星の延べ12例では68 → 79画素です。光条やにじみも含むため、光の芯の直径とは変化率が異なります。

**見え方と再撮影**　星見と肉眼でRGBのどれかが16階調を超えて変わる範囲を測りました。星時計の高さは春から順に148、180、145、184画素。高台と学園の庭で同じです。星表35,446件はv026と同じです。観測帖は画像100枚と動画2本の切り替え、画面幅390〜1440での表示を確認しました。

`--astrocheck ./tmp/astrocheck_r03` と `--smoke` で肉眼での起動、広角の統一、軸星、星見を途中で反転する操作、停止中の操作、濃さの復元、旧版の再現を確認しました。v019〜v027の撮影記録から解像度とサンプル数をそろえて再撮影した13枚は元のPNGとバイト単位で一致しました。

**負荷**　RTX 4060 Laptop GPU。星見を解き、春の22時から同じ天球を回して、同じ実行ファイルでv026の光 → v027の光の順に値を示します。`--astrobench` の各視点で測定順を交替し、各条件8コマの予備描画後に31コマを集計しました。1サンプルで転送を含み、初回準備と表示待ちは除きます。

| 視点 | 960 × 540 軽量・中央値 ms | 1280 × 720 通常・中央値 ms | 通常・95パーセンタイル ms |
|---|---:|---:|---:|
| 北の丘から南天 | 4.810 → 3.945 | 8.029 → 8.154 | 9.643 → 9.258 |
| 南天の拡大 | 2.816 → 2.914 | 5.435 → 5.484 | 6.435 → 6.507 |
| 北天の星時計 | 4.022 → 4.002 | 8.361 → 8.307 | 9.249 → 9.637 |
| 学園の庭 | 4.232 → 4.223 | 9.031 → 8.655 | 10.667 → 10.169 |
| 南の石橋 | 4.127 → 4.159 | 8.110 → 8.002 | 9.704 → 9.436 |

1280幅の5視点で中央値を平均すると 7.79 → 7.72 ms です。単発の測定で視点ごとに増減があり、負荷はほぼ同じです。星表などのGPU配列は11,345,408バイトのままです。

`--astroplay 40` は非表示ウィンドウ、自動画質で各10コマの予備描画後に40コマ測定しました。v027の固定5視点は幅1280で 58.6〜58.9 fps、南の石橋の移動は幅960で 58.8 fps。表示待ちを含みます。デスクトップ合成と星見の発動中の負荷は測っていません。

#### v026 実測

**星の位置と照合**　`--astrocheck ./tmp/astrocheck_r01` は、市街の方角、回転の向き、恒星日、日付変更、年の折り返し、天の北極、全年の回転と逆変換、気象の一致、撮影条件の復元を検査します。640 × 360で4サンプル。拡大画面の予測位置から左右上下5画素の範囲で、復元した4点の赤成分の最大増加は春から順に247、243、247、230階調でした。

別に、80枚の1280 × 720の撮影記録からカメラを復元し、観測帖の167箇所を星表と照合しました。方向ベクトルの差の長さは最大0.00000016です。古今を比較すると、北の3視点では学園の庭の夏だけに10画素で1階調の差があり、星時計の位置は同じでした。

**負荷**　RTX 4060 Laptop GPU。空番号1450、水蒸気45%、気象時計84分、「街明かり」と街の照り返しを有効にし、星座線を消しています。`--astrobench` で同じ実行ファイルの固定星空 → 動く天球の順に値を示します。左右の計測順は視点ごとに交替し、各条件8コマの予備描画に続く31コマを集計しました。1サンプルで転送を含み、初回準備と表示待ちは除きます。

| 視点 | 960 × 540 軽量・中央値 ms | 1280 × 720 通常・中央値 ms | 通常・95パーセンタイル ms |
|---|---:|---:|---:|
| 北の丘から南天 | 4.71 → 4.00 | 7.57 → 8.14 | 7.90 → 8.67 |
| 南天の拡大 | 2.79 → 2.71 | 5.43 → 5.36 | 5.67 → 5.52 |
| 北天の星時計 | 3.96 → 3.91 | 8.13 → 8.00 | 8.59 → 8.24 |
| 学園の庭 | 4.33 → 4.21 | 8.89 → 8.53 | 9.31 → 9.25 |
| 南の石橋 | 3.95 → 4.00 | 7.56 → 7.55 | 7.85 → 7.77 |

1280幅の中央値を5視点で平均すると 7.52 → 7.51 ms。単発測定で視点によって増減しています。星表、索引、街の光を含む配列は11,345,408バイトで、v025から約1.51 MiB増えました。星の座標を毎コマ転送する必要はなく、日付や時刻を変えると回転と表示条件だけを送ります。

`--astroplay 40` は非表示ウィンドウ、自動画質、各10コマの予備描画後に40コマ測定。動く天球での固定5視点は幅1280で 58.6〜58.8 fps、南の石橋の移動は幅960で 58.8 fps。表示待ちを含み、実際のデスクトップ合成は含みません。起動直後の星座線ありの負荷はこの測定に含めていません。

**再現性**　v026の3件とv025〜v019の9件で再撮影したPNGのSHA-256が一致しました。市街の構造、操作、雨、落ち葉、雫、雲、日照、夜空と夜雲の各検査を通過。従来14構図の時刻固定時の最大差は0。静止GLBと2枚のアトラスはv025と同一で、建物台帳508件も一致しました。

#### v025 実測

**街からの照り返し**　`--starcheck` で640 × 360、3サンプルの画像上半分を集計しました。「街の照り返し」と「照り返しなし」のRGBの平均差です。空気や地上の光、星の明るさは共通です。雲以外も含む画面上の値（0〜255）を使っています。物理的な照度に換算することはできません。

| 視点 | 気象時計 | 赤 | 緑 | 青 |
|---|---:|---:|---:|---:|
| 防壁の外から街へ | 89.25分 | +1.89 | +0.78 | +0.40 |
| 同じ場所から反対へ | 89.25分 | +0.13 | +0.04 | +0.02 |
| 運河の雨雲 | 25分 | +20.79 | +10.00 | +5.64 |

丘の写真は向きによって見える雲自体も異なるため、方向ごとに照り返しの有無を比較しました。空番号1450、水蒸気61%で「深遠」を有効にしています。同じ夜の照明を切り替えても路面と大気の記録が一致しました。水蒸気0%、街の光を切った空、夕景についても影響のないことを確認しました。

**再現性**　従来の雲で撮った8視点の65分と89.25分の16枚は、v024のPNGとSHA-256が一致しました。v025からv019までの撮影記録9件の再撮影、天候と水収支、落ち葉、雫、日照、街の構造とビューアーの操作試験を通過しました。`--stability` の従来14構図は時刻固定時の最大差0。静止GLBと2枚のアトラスはv024と同一で、台帳508件も一致しています。

**負荷**　RTX 4060 Laptop GPUで空番号1450、水蒸気61%、気象時計84分、夜の照明1。「深遠」を有効にし、左は従来の雲、右は街の照り返しです。`--cloudbench` は気象を固定し、風や水面を動かしながら8コマの予備描画後に31コマを測ります。1サンプルの描画と転送を含み、準備と表示待ちは除きます。

| 視点 | 960 × 540 軽量・中央値 ms | 1280 × 720 通常・中央値 ms | 通常・95パーセンタイル ms |
|---|---:|---:|---:|
| 商店街 | 9.22 → 7.03 | 17.16 → 16.83 | 17.67 → 17.56 |
| 灯りの運河 | 5.20 → 5.21 | 10.39 → 10.23 | 10.61 → 10.89 |
| 時計塔 | 3.75 → 3.58 | 7.70 → 7.40 | 8.00 → 7.77 |
| 学園の庭 | 4.18 → 4.20 | 8.69 → 8.27 | 9.12 → 8.74 |
| 南の石橋 | 3.94 → 3.86 | 7.58 → 7.46 | 7.76 → 7.66 |
| 屋根の海 | 3.83 → 3.82 | 8.00 → 7.95 | 8.30 → 8.23 |
| 防壁の外 | 3.89 → 3.99 | 8.13 → 8.10 | 8.78 → 8.53 |
| 星の欠けるところ | 2.91 → 2.88 | 5.87 → 5.79 | 6.11 → 6.02 |
| 街に背を向けて | 3.12 → 3.17 | 6.53 → 6.43 | 6.85 → 6.67 |

1280 × 720の9視点の中央値を平均すると 8.89 → 8.72 msでした。今回の条件では負荷の増加は見られません。星空のデータが9,236,328バイトから9,760,616バイトに増えました。追加のGPUデータは0.50 MiBです。

`--cloudplay 40` は非表示のビューアーで、予備描画10コマ後の40コマを実測しました。表示待ちを含む自動画質で固定9視点は 54.9〜58.8 fps（描画幅の中央値は1280）、南の石橋を進むカットは 58.7 fps（同960）。固定の南の石橋で1コマが33.3 msを超えました。実際のウィンドウ合成を含まない短時間のテストです。

#### v024 実測

**街の光と見える星**　`--starreport` で空番号1450、水蒸気61%、気象時計89.25分の空を調べました。地平から15°以上の全方位が対象です。星の中心で角度幅0.0016 rad、瞬きの時計0秒とし、輝度の指標が0.045を超える星を数えます。空気の減衰だけを入れた共通の基準は6,536点。下表の霞は方向ごとの係数の平均で、雲は星までの視線を52分割して測ります。建物の遮り、画角、「深遠」の演出は除きます。画面の中で数えた星の数や、現実の光害の観測値とは異なります。

| 観測地点 | 霞の係数 0〜1 | 街の光を加えた後 | さらに雲を通した後 |
|---|---:|---:|---:|
| 商店街 | 0.881 | 673 | 592 |
| 灯りの運河 | 0.909 | 561 | 512 |
| 時計塔 | 0.147 | 6,118 | 5,364 |
| 学園の庭 | 0.218 | 5,896 | 5,213 |
| 南の石橋 | 0.044 | 6,413 | 5,359 |
| 屋根の海 | 0.362 | 4,973 | 4,511 |
| 防壁の外 | 0.004 | 6,524 | 5,864 |

**一つの星を追う**　8番目の視点は防壁の外と同じ位置です。金色の星の方向の雲の透過率は25分で12.2%、89.25分と93分ではいずれも100%。この2枚で星の中心付近（左上原点、中心673,344の5 × 5画素）の明るさを測ると、「街明かり」では218.6から220.7、「深遠」では244.9から29.7になりました。PNGのRGBを0.26、0.63、0.11で重み付けした0〜255の平均です。後者は雲が去った後にも星が戻らないことを確かめる比較です。

**撮影と再現性**　`--starcheck` は日中の一致、星の減衰、異変の切替、雲による遮蔽、星空を変えた前後の雨と路面の一致、時刻と空番号を変えた後の復元を検査します。別プロセスでv024の防壁の外・商店街、v023とv022の運河、v021の着水、v020のパン屋、v019の喫茶店を再撮影し、7枚すべて元のPNGとSHA-256が一致しました。従来14構図は `--stability` で時刻固定時に最大差0。市街とビューアーの操作、天候、落ち葉、軒先、雲と乾燥の各検査も通りました。静止GLB、2枚のアトラスはv023と一致し、建物台帳508件も一致しました。

**負荷**　RTX 4060 Laptop GPUで空番号1450、水蒸気61%、気象時計84分、夜の照明1にそろえ、v024上で左は星空を切ったv023相当の宵、右は「深遠」にしました。`--starbench` は時刻を固定し、風と水面を動かして各条件8コマの予備描画と31コマの測定を行います。1サンプル、転送を含む描画時間です。画面表示待ちと初期準備は含みません。星表、索引、街の光の追加データは9,236,328バイト（約8.81 MiB）。初回の星空への切替準備は約0.31秒でした。

| 視点 | 960 × 540 軽量・中央値 ms | 1280 × 720 通常・中央値 ms | 通常・95パーセンタイル ms |
|---|---:|---:|---:|
| 商店街 | 6.71 → 7.20 | 16.86 → 17.57 | 17.26 → 17.89 |
| 灯りの運河 | 5.05 → 5.42 | 10.26 → 10.83 | 10.71 → 11.06 |
| 時計塔 | 3.65 → 3.86 | 7.55 → 7.99 | 7.93 → 8.70 |
| 学園の庭 | 4.21 → 4.36 | 8.59 → 9.13 | 9.08 → 9.43 |
| 南の石橋 | 3.89 → 4.12 | 7.44 → 7.70 | 7.73 → 8.20 |
| 屋根の海 | 3.78 → 3.96 | 7.97 → 8.44 | 8.46 → 8.74 |
| 防壁の外 | 3.78 → 4.04 | 8.10 → 8.47 | 8.31 → 8.72 |
| 星の欠けるところ | 2.73 → 2.99 | 5.20 → 5.83 | 5.51 → 6.20 |

通常の8視点の中央値を平均すると 9.00 → 9.50 ms（+0.50 ms）。再測定では 9.01 → 9.36 ms（+0.35 ms）でした。南の石橋の軽量表示では「深遠」の95パーセンタイルが初回32.85 ms、再測定4.35 ms。初回の遅延は再現せず、原因は特定できていません。

別に `--starplay 40` で非表示のビューアーを使い、予備描画10コマ後の40コマを測りました。表示待ちを含む自動画質で、星空の固定8視点は 51.9〜58.8 fps（描画幅の中央値は全て1280）、南の石橋を進むカットは 58.7 fps（同960）です。実際のウィンドウ合成を含まない短時間の結果です。

#### v023 実測

```powershell
& $exe --sunreport | Out-String
& $exe --suncheck ./tmp/suncheck_r01 | Out-String
& $exe --sunbench | Out-String
& $exe --sunplay 40 | Out-String
```

**同じ雨を降らせた結果**　空1450、水蒸気100%、照明0.48。日向と日陰は建物などによる遮光が5%未満と95%超の位置で、それぞれ軒外の23,862区画と4,321区画です。含水量は石の中の水を水深に換算した値です。表面に残った水は別に測りました。

| 経過 | 通り中央で雲を通る直射光 | 日向の含水量 | 日陰の含水量 | 表面水が0.8 mm以上の面積 |
|---|---:|---:|---:|---:|
| 60分 | 1.2% | 1.491 mm | 1.542 mm | 178.3 m² |
| 65分 | 100.0% | 1.440 mm | 1.508 mm | 129.2 m² |
| 78分 | 100.0% | 1.029 mm | 1.342 mm | 36.7 m² |
| 85分 | 100.0% | 0.534 mm | 1.236 mm | 17.5 m² |
| 95分 | 77.5% | 0.230 mm | 1.080 mm | 4.0 m² |
| 100分 | 10.7% | 0.161 mm | 1.001 mm | 1.0 m² |

**雲の形だけを変えた試験**　`--suncheck` では両条件で日照乾燥を有効にしました。95分までの雨は通り全体で平均4.826770 mm。雲の形をv022からv023に変えると、石の平均含水量は0.41530 mmから0.42695 mmになりました。同じ区画どうしの含水量の絶対差は平均0.01206 mm、最大0.29926 mm。日向と日陰の差には建物や植栽などの影も効いています。

**投影と再現性**　3種類の照明、44時刻、3地点の計396本で、乾燥の計算と画面の雲の透過率を照合しました。差は最大0.117ポイント。太陽の方向に128か所で測った基準に対する絶対差は平均1.45ポイント、最大12.80ポイントでした。雲の縁で誤差が出ます。視点だけの変更、巻き戻し、照明の切り替え、空番号の変更、初期水蒸気0%、撮影記録の保存と再読込を検査しました。乾燥を従来の計算に戻すと、雲を描き替えても路面の配列は一致しました。

**負荷**　RTX 4060 Laptop GPUでv022とv023を同じ構図・太陽・気象時計で測定しました。`--sunbench` では65分までの計算を先に済ませ、予備描画8コマに続く31コマを各条件で測ります。数値は1サンプルの描画時間で、気象更新と転送を含み、表示待ちは含みません。左がv022、右がv023です。

| 視点 | 移動用960×540の中央値（ms） | 通常1280×720の中央値（ms） | 通常1280×720の95パーセンタイル（ms） |
|---|---:|---:|---:|
| 運河の金縁 | 8.15 → 7.38 | 12.37 → 15.06 | 18.35 → 21.42 |
| 石橋の積雲 | 5.46 → 7.07 | 9.53 → 12.28 | 16.30 → 18.96 |
| 時計塔の上 | 4.96 → 6.69 | 8.59 → 10.22 | 15.44 → 17.82 |
| 西の薄明 | 5.94 → 7.76 | 10.56 → 13.71 | 16.79 → 20.82 |
| パン屋の前 | 7.97 → 9.72 | 22.54 → 22.38 | 27.56 → 28.81 |
| 轍と雲間 | 8.84 → 7.27 | 24.57 → 25.72 | 31.85 → 33.05 |
| 路肩の木陰 | 9.66 → 11.77 | 27.62 → 28.20 | 33.75 → 34.57 |
| 軒先の照り返し | 8.35 → 8.38 | 26.74 → 28.20 | 33.24 → 44.23 |

通常描画の8視点の中央値を平均すると 17.81 → 19.47 ms でした。気象時計65分までの事前計算と確認用の小さな描画は、日照の履歴を新たに作る場合に約1.6〜2.1秒かかりました。同じ条件で続けて撮る場合は約0.03〜0.04秒です。光源を切り替えた直後には待ち時間があります。

`--sunplay 40` は別に、非表示のビューアーで自動画質と表示待ちを含め、予備描画10コマ後に各条件40コマを測りました。v023で固定8視点は 39.5〜58.6 fps、描画幅の中央値は960〜1280。運河を進むカットは 57.6 fps で描画幅の中央値は640です。実際のウィンドウ合成は含まず、短い再生での測定です。

撮影記録から別プロセスで撮り直したv023の運河と路肩、v022の運河、v021の着水、v020のパン屋、v019の喫茶店の計6枚は、元のPNGとそれぞれSHA-256が一致しました。`--check`、`--smoke`、`--raincheck`、`--fallcheck`、`--eavecheck`、`--skycheck`、`--suncheck` は合格。`--stability` の従来14構図は時刻固定時の最大差0でした。静止GLB、2枚のアトラス、台帳508件はv022と一致しました。

#### v022 実測

```powershell
& $exe --skyreport | Out-String
& $exe --skycheck ./tmp/skycheck_r03 | Out-String
& $exe --skybench | Out-String
& $exe --skyplay 40 | Out-String
```

空1450、水蒸気100%、視点0の夕方の照明で測った直射光の透過率です。雨量はパン屋の代表点、透過率は同じ点とその14 m上、運河上の点（−43, 0, 3 m）です。雲だけを通る光の割合で、家や木による影、反射、露出補正は含みません。41分には通りへ陽が差し、運河にはまだ濃い雲の影が残ります。

| 経過 | 雨量（mm/h） | パン屋前 | 14 m上 | 運河 |
|---|---:|---:|---:|---:|
| 25分 | 16.128 | 0.1% | 0.1% | 0.1% |
| 41分 | 2.201 | 99.9% | 90.7% | 20.3% |
| 56分 | 1.149 | 19.7% | 21.9% | 9.5% |
| 65分 | 0.012 | 71.0% | 39.4% | 20.4% |
| 72分 | 0.000 | 100.0% | 97.1% | 100.0% |

`--skycheck` で同一画の再描画、カメラ変更、空番号の変更、水蒸気0%、時刻の巻き戻し、撮影記録、落ち葉と雫の有無の組み合わせを検査しました。空を切り替えても気象と路面の配列は一致しました。4通りの照明 × 30時刻 × 3地点の360本について、128回に分けて雲をたどった基準と比べ、透過率の絶対差は平均0.55ポイント、最大10.48ポイント。雲の縁では差があります。

RTX 4060 Laptop GPUで、従来の空 → 雲と光を連動させた空の順に示します。`--skybench` は64分から予備描画8コマに続く31コマを各条件で測定しました。移動用960×540と静止用1280×720で気象更新・転送を含む1サンプルの描画時間です。表示待ちは含みません。

| 視点 | 960幅の中央値（ms） | 1280幅の中央値（ms） | 1280幅の95パーセンタイル（ms） |
|---|---:|---:|---:|
| 運河の晴れ間 | 7.06 → 6.79 | 9.86 → 11.77 | 14.70 → 17.21 |
| 時計塔の空 | 4.84 → 5.76 | 7.61 → 9.65 | 12.34 → 15.31 |
| 屋根を渡る影 | 3.99 → 4.88 | 6.74 → 8.07 | 11.39 → 14.04 |
| 青い路地 | 7.55 → 8.41 | 19.59 → 20.82 | 25.62 → 26.41 |
| 光を映す石 | 8.21 → 9.12 | 21.29 → 23.24 | 26.76 → 29.57 |
| 橋の下の靄 | 5.25 → 6.25 | 8.06 → 10.32 | 50.60 → 17.13 |
| 石橋の上の雲 | 4.47 → 5.55 | 6.80 → 9.60 | 12.93 → 47.98 |
| 西の残照 | 5.22 → 6.22 | 8.84 → 10.81 | 14.10 → 16.00 |

`--skyplay 40` は非表示のビューアー、自動画質、予備描画10コマのあと各条件40コマを1回ずつ測定しました。表示待ちを含み、デスクトップ合成は含みません。新しい空の固定8視点は47.2〜58.8 fps、運河の移動は58.8 fps。描画幅の中央値は通学路の2視点で1120、ほかの固定視点で1280、移動で960です。短時間の値で、単独の描画試験では「石橋の上の雲」の95パーセンタイルが48 msに達しました。

撮影記録から別プロセスで撮り直したv022の運河（`0_3_on.rain`）、v021の着水、v020のパン屋、v019の喫茶店は、元の1280×720のPNGとそれぞれSHA-256が一致しました。`--check` の13経路、`--smoke` の操作、`--raincheck` の気象、`--fallcheck` の落ち葉、`--eavecheck` の雫は合格。`--stability` の従来14構図は時刻固定時の最大差0でした。静止GLB、2枚のアトラス、台帳508件はv021と一致しました。

#### v021 実測

```powershell
& $exe --eavereport | Out-String
& $exe --eavecheck ./tmp/dripcheck_r05 | Out-String
& $exe --eavebench | Out-String
& $exe --eaveplay 40 | Out-String
```

空1450、水蒸気100%で、通学路の7軒を同時に計算しました。雨量はパン屋前の値、雨樋は連続して流れている本数、雫はその瞬間に天幕から落下中の数です。跳ね返ったしぶきは数えません。

| 経過 | 雨量（mm/h） | 雨樋（本） | 雫（粒） |
|---|---:|---:|---:|
| 5分 | 0.0001 | 0 | 0 |
| 25分 | 16.0651 | 14 | 126 |
| 36分 | 7.5245 | 14 | 117 |
| 64分 | 0.0277 | 0 | 31 |
| 70分 | 0.0000 | 0 | 0 |

64分のパン屋前は、雨筋を描き始める0.05 mm/hを下回っています。雨樋からの連続した流れが切れたあとにも、屋根にたまった水が少しずつ落ちます。

`--eavecheck` では、雫の有無で路面の水量が変わらないこと、乾燥時の画像一致、雨のあとに残る雫、気象と動きの独立、巻き戻しと撮影記録の復元を検査しました。同じ瞬間を再描画した際、落下先を調べる処理は初回の294回から0回に減り、画像が一致しました。

同じ光・構図で撮影した80枚を検査しました。5分と70分は全8視点で雫あり・なしのPNGがそれぞれ一致し、25分と36分は全8視点で違いが出ました。v021の着水（`1_2_on.rain`）、v020のパン屋（`0_2_on.rain`）、v019の喫茶店（`0_3.rain`）を別プロセスで再撮影し、元の1280×720のPNGとそれぞれSHA-256が一致しました。

`--check` の13経路、`--smoke` の操作、`--raincheck` の水収支、`--fallcheck` の落ち葉を検査しました。`--stability` の従来14構図は時刻固定時の最大差0。静止GLB、2枚のアトラス、台帳508件はv020と一致しました。

RTX 4060 Laptop GPUで、気象と落ち葉を有効にしたまま、従来の水流 → 雫ありの順で数値を示します。`--eavebench` は25分から8コマの予備描画に続く31コマを計測。移動用960×540と静止用1280×720で、気象の更新と画像転送を含む1サンプルの描画時間です。ウィンドウ表示と待ち時間は含みません。

| 視点 | 960幅の中央値（ms） | 1280幅の中央値（ms） | 1280幅の95パーセンタイル（ms） |
|---|---:|---:|---:|
| 銅の雨樋 | 7.41 → 7.63 | 20.64 → 22.15 | 25.93 → 29.27 |
| 着水の瞬間 | 9.31 → 10.91 | 30.33 → 32.45 | 36.19 → 37.29 |
| 白猫の天幕 | 7.45 → 9.64 | 20.19 → 21.61 | 25.22 → 26.73 |
| 軒下の波紋 | 8.09 → 9.59 | 31.69 → 33.31 | 36.62 → 37.99 |
| 通学路 | 8.69 → 10.29 | 24.45 → 25.56 | 29.66 → 30.92 |

`--eaveplay 40` は非表示のビューアーで自動画質を使い、10コマの予備描画に続く40コマを各条件1回ずつ測定しました。表示待ちを含み、デスクトップ合成を含みません。雫ありの固定8視点は30.5〜45.1 fps（幅の中央値1120）、移動時は58.6 fps（幅800）でした。花屋では40コマ中17コマが33.3 msを超え、白猫の天幕では95パーセンタイルが52.1 msになりました。時間のかかる構図の撮影には連番出力を使えます。

#### v020 実測

```powershell
& $exe --fallcheck ./tmp/leafcheck_r03 | Out-String
& $exe --fallbench | Out-String
& $exe --fallplay 40 | Out-String
```

空1450、水蒸気100%の通学路全体を集計しました。浮いている枚数には排水口や鉢などにかかった葉を含めません。これらのほかに路上で静止・移動する葉や範囲外に出た葉があります。

| 経過 | 空中 | 浮いて移動 | 排水口 | 鉢・花壇・樽 |
|---|---:|---:|---:|---:|
| 5分 | 7 | 0 | 0 | 13 |
| 25分 | 28 | 18 | 0 | 20 |
| 36分 | 28 | 283 | 21 | 32 |
| 70分 | 12 | 23 | 79 | 35 |
| 116分 | 0 | 0 | 88 | 28 |

36分の水深を同じ空・葉なしと比べると、増加は通学路平均で0.0042 mm、最も差のある12.5 cm角の区画で0.766 mmでした。深さ0.8 mm以上の面積は354.78 m²から355.42 m²になりました。数値はこの撮影条件でのシミュレーション結果です。

`--fallcheck` で水収支、空中・浮遊・滞留、排水への影響、初期水蒸気0%、視点変更、99分から36.125分への巻き戻しと撮影データの復元を検査しました。復元後の640×360の絵と葉の位置が一致しました。

別プロセスで撮り直したv020のパン屋（`0_2_on.rain`、18サンプル）とv019の喫茶店（`0_3.rain`、24サンプル）は1280×720の元のPNGとそれぞれSHA-256が一致しました。`--check` の13経路、`--smoke` の操作、`--raincheck` の気象も検査しました。`--stability` の従来14構図は時刻固定時の最大差0です。静止GLB、2枚のアトラス、台帳508件はv019と一致しました。葉の配列と空間分割用にGPU上で増えた固定領域は114,688バイトです。

RTX 4060 Laptop GPUで、気象を有効にしたまま、葉なし → 葉ありを比較しました。`--fallbench` は35分から各条件の最初の8フレームを除く31フレームを測ります。移動用960×540と静止用1280×720で、気象更新と画像転送を含む1サンプルの描画時間です。

| 構図 | 960 中央値 | 1280 中央値 | 1280 遅い側の5%境界 |
|---|---:|---:|---:|
| パン屋の前 | 7.72 → 8.39 ms | 19.40 → 19.95 ms | 25.48 → 26.84 ms |
| 石の継ぎ目 | 5.02 → 5.99 ms | 19.34 → 19.47 ms | 25.36 → 36.82 ms |
| 花鉢の根元 | 5.66 → 6.52 ms | 19.72 → 20.82 ms | 26.81 → 27.23 ms |
| 側溝の吹きだまり | 8.02 → 9.16 ms | 19.06 → 19.81 ms | 24.78 → 26.71 ms |
| 白猫の喫茶店 | 8.26 → 9.04 ms | 21.50 → 22.11 ms | 26.79 → 49.66 ms |

`--fallplay 40` は気象25分から、画質の自動調整、画面表示、待ち時間を含みます。葉ありの固定8構図は各40フレームの平均で42.8〜50.6 fps。パン屋は葉なし53.4 fps、葉あり44.5 fps、葉ありの40コマ中2コマが33.3 msを超えました。移動時は横800で56.7 → 58.8 fpsでした。短時間の測定で、画質や処理のばらつきもあるため、負荷の比較には固定解像度の表も参照してください。

#### v019 実測

空1450、水蒸気100%で、通学路の全609 m²を対象に調べました。雨の強さは喫茶店前の値です。水の面積は深さ0.8 mm以上の区画を合計した値で、絵に見える反射面積とは異なります。わだち、中央、側溝はそれぞれの区画の平均水深です。

| 経過 | 雨の強さ | 0.8 mm以上 | わだち | 道の中央 | 側溝 |
|---|---:|---:|---:|---:|---:|
| 0分 | 0 mm/h | 0 m² | 0 mm | 0 mm | 0 mm |
| 25分 | 16.01 mm/h | 42.69 m² | 0.74 mm | 0.15 mm | 0.51 mm |
| 35分 | 8.70 mm/h | 344.44 m² | 4.87 mm | 0.74 mm | 4.95 mm |
| 40分 | 3.06 mm/h | 357.19 m² | 5.16 mm | 0.92 mm | 5.43 mm |
| 70分 | 0 mm/h | 59.84 m² | 2.02 mm | 0.07 mm | 2.30 mm |
| 120分 | 0 mm/h | 0 m² | 0 mm | 0 mm | 0 mm |

空18の35分後は1.62 m²。同じ空の水蒸気を0%にすると120分経っても水は溜まりません。空8333の水蒸気160%も含め、検査した時点での雨量と各貯水量・排水・蒸発の収支のずれは平均0.000004 mm未満です。

- `--raincheck` でカメラ変更、90分から35.125分への巻き戻し、別の空からの復元を検査しました。地表の全区画と640×360の描画結果が復元前と一致しました。別プロセスで `0_3.rain` から撮り直した1280×720、24サンプルのPNGもSHA-256が一致しました。
- `--check` で13経路、`--smoke` で気象を含む操作、`--stability` で従来の描画を確認しました。従来の固定時刻14構図は隣接フレームの最大差0。建物台帳508件、静止GLBと2枚のアトラスはv018と一致しました。気象と路面のために追加したGPU上の配列は1,394,688バイトです。

RTX 4060 Laptop GPUで、同じ光、構図、風の時刻で気象を無効 → 有効にしたときの描画時間です。`--rainbench` は24分から開始し、各条件の初めの7フレームを除いた31フレームを測ります。960×540は移動用描画、1280×720は静止画用の1サンプルです。気象の更新と画像転送を含み、ウィンドウの表示やフレームの待機を含みません。

| 構図 | 960 中央値 | 1280 中央値 | 1280 遅い側の5%境界 |
|---|---:|---:|---:|
| 白猫の喫茶店 | 6.75 → 7.76 ms | 22.26 → 23.58 ms | 23.22 → 31.15 ms |
| わだち | 5.72 → 6.99 ms | 20.08 → 23.50 ms | 20.84 → 29.71 ms |
| 路肩 | 7.06 → 8.04 ms | 24.42 → 25.55 ms | 25.40 → 32.22 ms |
| 運河 | 3.81 → 4.34 ms | 7.65 → 8.67 ms | 8.68 → 14.80 ms |

`--rainplay 50` は非表示のビューアーで各10フレームの準備後、表示処理・待機込みの50フレームを測った自動画質の再生です。1回ずつの目安で、解像度は負荷に合わせて変わります。以下は気象を有効にしたときの値です。

| 構図 | 描画幅の中央値 | 平均 fps | 33.3 ms超のフレーム数 |
|---|---:|---:|---:|
| 喫茶店の石畳 | 1120 px | 46.4 | 0 / 50 |
| わだち | 1120 px | 46.5 | 0 / 50 |
| 食堂の灯り | 1120 px | 47.2 | 3 / 50 |
| パン屋の雨樋 | 1280 px | 54.9 | 0 / 50 |
| 路肩 | 1120 px | 36.2 | 4 / 50 |
| 屋根の上 | 1280 px | 50.9 | 5 / 50 |
| 運河 | 1120 px | 50.6 | 3 / 50 |
| 喫茶店の軒先 | 1120 px | 41.3 | 1 / 50 |
| 喫茶店の前を移動 | 800 px | 58.8 | 0 / 50 |

負荷の高い地点や気象の切替直後にはコマが長くなることがあります。完成映像は連番PNGから作ると、プレビューの描画時間に左右されません。

#### v018 実測

RTX 4060 Laptop GPU で各1回、v018内で窓の新表現を切り替えて測定しました。各欄は従来 → 新版の順です。フレームレートは照明や画角、端末の温度でも変わります。

| 構図 | 幅960・移動用の描画と転送 (ms) | 幅1280・静止画用の描画と転送 (ms) | 自動の幅 (px) | 自動 (fps) |
|---|---:|---:|---:|---:|
| 食堂の窓辺 | 4.65 → 6.18 | 13.65 → 16.32 | 1280 → 1280 | 58.9 → 56.8 |
| ふたりの食卓 | 3.03 → 5.68 | 6.02 → 10.66 | 1280 → 1280 | 57.8 → 58.9 |
| 白猫の喫茶店 | 3.75 → 5.95 | 9.08 → 12.78 | 1280 → 1280 | 58.7 → 58.8 |
| 製本屋の棚 | 3.53 → 5.24 | 8.39 → 11.55 | 1280 → 1280 | 58.7 → 57.9 |
| パン屋の朝 | 6.64 → 7.66 | 23.40 → 24.88 | 1280 → 1120 | 53.5 → 50.6 |
| 花屋の窓 | 7.70 → 8.89 | 30.20 → 31.98 | 1120 → 1120 | 38.0 → 41.8 |
| 河岸の家 | 4.10 → 5.07 | 9.41 → 10.92 | 1280 → 1280 | 58.9 → 58.7 |
| 灯りの落ちる道 | 4.95 → 5.47 | 15.61 → 16.54 | 1280 → 1280 | 57.7 → 57.6 |
| 窓のかたち | 5.24 → 6.48 | 21.71 → 23.70 | 1280 → 1120 | 55.5 → 50.8 |
| 食卓へ近づく | — | — | 960 → 960 | 58.9 → 59.0 |

- `--windowbench` は同じ固定視点で1回ずつ交互に描画し、各条件6回の予備描画後に31回の中央値を取ります。表示とフレーム待ちを含みません。食堂の窓辺では幅1280の95パーセンタイルが14.21 → 51.30 msになりました。寄りで一時的に重くなる場合は Z で軽量にできます。
- `--windowplay 50` は自動画質で、各条件10コマの予備描画後に50コマを計測します。幅は中央値、fpsは非表示ウィンドウでの表示待ちを含む再生速度です。デスクトップ合成は含みません。花屋は描画幅が960〜1280で変動し、固定幅の測定ではどちらも窓の追加で描画時間が増えています。
- GPUの固定データはv017の251,127,195 Bから266,315,127 Bに増えました。差は約14.48 MiBです。室内は共通10室で214,108三角形。外観の静止GLB、植栽と看板の画像、508軒の台帳はv017と一致しました。
- `--stability` で時刻固定の14構図は隣接コマの最大差が0でした。さらに窓の9構図で同時刻の切り替えを往復し、元の画と完全に一致しました。食卓では時間を進めて戻す検査も行います。13経路の通行とビューアーの操作検査を通過しました。

#### v017 実測

RTX 4060 Laptop GPU、`--swayplay 60` の1回の結果です。v017で風だけを交互に切り替え、同じ構図と時刻を使いました。非表示ウィンドウ、自動画質、10コマの予備描画後に60コマずつ測定しました。表のfpsは表示待ちを含み、デスクトップ合成は含みません。描画幅の中央値は静止視点で1120、移動で960です。

| 構図 | 一体の揺れ | しなり | 描画・転送の中央値の変化 |
|---|---:|---:|---:|
| ヤナギと石畳 | 55.4 fps | 52.5 fps | 14.50 → 16.91 ms |
| 枝分かれ | 35.2 fps | 34.8 fps | 28.55 → 28.79 ms |
| 風を受ける梢 | 45.8 fps | 43.5 fps | 21.43 → 23.12 ms |
| 花屋の鉢 | 38.7 fps | 38.6 fps | 22.99 → 23.81 ms |
| 白い花 | 39.7 fps | 38.8 fps | 25.16 → 25.58 ms |
| 木漏れ日 | 44.0 fps | 43.1 fps | 20.33 → 20.69 ms |
| 橋詰からヤナギへ移動 | 58.3 fps | 58.8 fps | 7.36 → 7.94 ms |

- `SWAYPLAY` の列は `TREEPLAY` と同じ順です。第2数値は一体の揺れ（0）またはしなり（1）、第3数値は構図0〜5または移動6です。移動では表示待ちがあり、しなりの描画時間は増えています。枝分かれの構図では両方式とも60コマ中14コマが33.3 msを超えました。
- GPU固定データはv016の236,800,151 Bから251,127,195 Bに約13.66 MiB増えました。描画用の街路樹は28,080三角形増え、花と茎の共通モデルは2,080三角形増えました。静止GLB、植栽・看板の画像、建物台帳508件は従来と一致しました。
- `--check` は936本の大枝について6秒間を24コマ毎秒で計測します。付け根・25％・50％・75％・先端の静止形からの変位の二乗平均平方根は順に0.00、0.39、3.58、11.66、25.98 mmでした。継ぎ目のずれは最大0.069 mm未満、区間長の誤差は0.028 mm未満でした。小枝と茎の4,595個の取付点も半コマごとに検査し、6秒後に同じ姿勢に戻ります。
- `--stability` の14構図で時刻を固定した隣接コマの最大差は0。風の6構図では同時刻でしなりを切り替えて戻す検査と、1コマ進めて戻す検査の両方で絵が完全に一致しました。13経路の通行検査と `--smoke` のキー操作検査を通過しました。

#### v016 実測

RTX 4060 Laptop GPUで `--treeplay 40` を1回実行しました。10コマの予備描画に続く40コマでの短時間測定です。ウィンドウを非表示にした状態で描画と転送、表示待ちを含みます。OSのデスクトップ合成は含みません。

| 撮影地点 | 従来の樹冠 | 距離連動 | 距離連動の描画幅の中央値 |
|---|---:|---:|---:|
| シナノキの葉 | 59.0 fps | 37.2 fps | 1120 |
| カエデの葉 | 58.7 fps | 42.6 fps | 1120 |
| ナラの葉 | 58.9 fps | 52.0 fps | 1120 |
| ヤナギの葉 | 58.9 fps | 49.1 fps | 1120 |
| 花壇の木漏れ日 | 56.8 fps | 53.6 fps | 1280 |
| 石畳の木陰 | 56.6 fps | 52.2 fps | 1280 |
| 河岸の梢 | 50.6 fps | 46.8 fps | 1120 |
| 並木通り | 58.4 fps | 50.4 fps | 1120 |
| 橋詰からヤナギへ移動 | 50.3 fps | 58.9 fps | 960 |

移動経路では従来表示に33.3 msを超えるコマが2回あり、平均fpsはその影響を受けました。描画と転送の中央値は3.61 msから6.62 msに増えています。立ち止まって葉を画面いっぱいに映す構図は重く、特にシナノキで差が出ます。構図を探すときは Shift + B で軽くできます。撮影時は「街路樹・自動」を確認してください。

自動画質の切り替えを伴わない `--treebench` でも、横960のカエデの寄りは3.62 msから8.49 ms、河岸の梢は3.36 msから6.96 msに増えました。街路樹の追加に伴うGPUの固定データは218,700,319 Bから236,800,151 Bへ約17.26 MiB増えました。静止GLBと植栽・看板の画像はv015とバイト単位で一致します。

`--stability` では並木通り2構図と河岸の梢を加えた14構図で時刻固定時の最大差が0でした。`--check` は枝の取り付けと、風の周期にわたる座標変換を確認します。正逆変換の誤差は最大0.061 mmでした。

#### v015 実測

RTX 4060 Laptop GPUでv015とv014を続けて各1回、自動画質の `--session 2 0 40` で測定しました。各条件の予備描画10コマに続く40コマの再生速度です。非表示のウィンドウで描画・転送・表示待ちを含み、デスクトップ合成は含みません。撮影用の8秒の映像は別に連番から作っています。

| 条件 | v014 | v015 |
|---|---:|---:|
| 移動5経路の中央値 | 58.8 fps | 58.7 fps |
| 固定42構図の中央値 | 58.8 fps | 58.6 fps |
| O1　水やりのあと | 55.6 fps | 36.4 fps |
| O8　花屋の店先 | 54.8 fps | 35.1 fps |
| P5　青い家の花箱 | 58.8 fps | 58.9 fps |

花の多いO1とO8では描画幅の中央値が1280から1120に下がりました。移動中の5経路は横960を保ち、v015のパン屋前では40コマ中3コマが33.3 msを超えました。GPUの負荷と温度で測定値は変わります。重い場面での構図探しには Shift + O で従来の植栽に戻せます。撮影前には「植栽・自動」を確認してください。

自動画質で視点を止めたとき、横1280の最初の3コマがすべて41 msを超えたら一度だけ横960に落とします。以降は最初の16サンプルがそろうまで、解像度を下げて積算をやり直すことを避けます。落ち着いたあとは従来どおり負荷に追従します。

`--stability` の11構図すべてで時刻固定時の最大差は0。横1280で履歴が安定した後の描画と転送の中央値は、O1で19.78 ms、O8で19.46 ms、パン屋（64）で18.01 msでした。GLBと植栽・看板の画像はv014とバイト単位で一致しました。

#### v014 実測

RTX 4060 Laptop GPU での `--stability` の結果です。固定した8構図すべてで最大差は0。時刻を進めた場合には水や布の動きも含まれます。撮影時の光は構図ごとの初期値です。

| 構図 | 時刻進行時の live8 | 履歴が落ち着いた後の描画時間 |
|---|---:|---:|
| 136　食堂の敷居 | 0.038% | 7.10 ms |
| 118　パン屋前の石畳 | 0.416% | 10.32 ms |
| 144　食堂の夕支度 | 1.329% | 10.48 ms |
| 143　水路沿いの二軒 | 0.139% | 5.41 ms |
| 117　宵の九軒 | 2.661% | 5.76 ms |
| 109　水面の朝霧 | 1.821% | 7.73 ms |
| 100　船着場 | 2.660% | 5.37 ms |
| 91　運河の風 | 1.865% | 8.80 ms |

別途、v013 と v014 の実行ファイルで `--session 2 0 40` を各1回測定しました。自動画質の47条件のうち、両版で横1280を維持した固定39構図で、描画と転送の時間の中央値を構図ごとに求め、さらにその中央値を比べました。**6.42 ms → 6.76 ms**。固定42構図の再生速度の中央値は 58.8 → 58.7 fps でした。v014 の3構図で横1120に下がりました。非表示のウィンドウでの短時間測定で、デスクトップの合成は含みません。

同じ書き出し条件で静止 GLB、植栽アトラス、看板の画像は v013 と同一でした。材質用の画像、画面の履歴バッファーの追加はありません。

#### v013 の比較記録

| 構図 | 時刻固定 v012 → v013 | 時刻進行 v012 → v013 |
|---|---:|---:|
| 136　食堂の敷居 | 18.47% → 0.00% | 18.51% → 0.04% |
| 143　水路沿いの二軒 | 18.91% → 0.00% | 18.93% → 0.14% |
| 117　宵の九軒 | 7.59% → 0.00% | 7.86% → 2.66% |
| 109　水面の朝霧 | 3.02% → 0.00% | 3.20% → 1.82% |
| 100　船着場 | 8.78% → 0.00% | 9.36% → 2.66% |
| 91　運河の風 | 12.89% → 0.00% | 13.96% → 1.87% |

実機は RTX 4060 Laptop GPU。v012 は同じ測定処理を旧版にリンクして比較しました。v013 では時刻固定の6構図とも最大差が0でした。カットを変えた直後のフレームと、新規に描いた同じ構図の一致も検査します。

`--session 2 0 40` で各条件10コマの予備描画後に40コマを測定。47条件のうち、両版とも横1280画素を維持した固定25構図について、1コマの描画とGPUからの転送に要した時間の中央値を構図ごとに求め、その中央値を比べると **7.36 ms → 5.61 ms** でした。表示やフレーム待ちの時間は含みません。メモリは動く三角形の識別に約2.3 MiB、1280 × 720 の固定画面では履歴の増加分が約3.5 MiB です。

## 編集する場所

| ファイル | 役割 |
|---|---|
| [source/project.hpp](source/project.hpp) | 都市の組み立て |
| [renderer/firmament.cuh](renderer/firmament.cuh) | 星表、星雲、街の光、雲に届く光の分布と異変の描画 |
| [renderer/night_study.hpp](renderer/night_study.hpp) | 星空と夜雲の撮影、比較と再現性の検査 |
| [renderer/breaks.cuh](renderer/breaks.cuh) | 雲の立体形状、昼の陽射しと夜の雲底の照明 |
| [tools/nightclouds.html](tools/nightclouds.html) | 夜雲の比較、丘の両方向、短編と定点映像 |
| [tools/stars.html](tools/stars.html) | 4条件の星空、短編、南の橋の定点と星の明るさ |
| [renderer/weather.hpp](renderer/weather.hpp) | 雲の移動、路面の測量と水収支、時刻の復元、撮影記録 |
| [renderer/rain.hpp](renderer/rain.hpp) | 気象と通学路の座標、共通の区画データ |
| [renderer/rain.cuh](renderer/rain.cuh) | 雨雲、雨筋、雨樋、波紋と敷石の凹凸 |
| [renderer/rain_study.hpp](renderer/rain_study.hpp) | 雨の8視点、時間経過の撮影、再現性と負荷の試験 |
| [tools/rain.html](tools/rain.html) | 空と時刻を選べる比較ページ |
| [source/rooms.hpp](source/rooms.hpp) | 9業種と住宅の室内、食卓、棚、照明器具 |
| [renderer/window.cuh](renderer/window.cuh) | 窓の反射、結露、湯気、室内の陰影と路面の窓明かり |
| [renderer/window_study.hpp](renderer/window_study.hpp) | 窓辺の構図、時刻と移動撮影 |
| [tools/windows.html](tools/windows.html) | 比較用の静止画と映像を開くページ |
| [source/bouquet.hpp](source/bouquet.hpp) | 花株と葉の立体モデル |
| [source/bough.hpp](source/bough.hpp) | 4種類の枝、葉柄、葉の立体モデル |
| [renderer/avenue.hpp](renderer/avenue.hpp) | 街路樹の比較構図と撮影経路 |
| [renderer/plant_light.cuh](renderer/plant_light.cuh) | 株の切り替え、葉脈と花びらの彩色 |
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
- [release.json](release.json) に配布ファイルの照合値を記録しています。ビルド環境や日時が変わると実行ファイルのハッシュは変わる場合があります。
- `tmp/` はビルド、依存ライブラリ、試写、検査などの作業場所です。新しい試行には新しい番号を使います。
- `archive/` は端末の復元用ZIPを直近3版まで置く場所です。各ZIPにはタグに対応するソース、元のビューアー、静止GLB、ライセンス、照合用のハッシュを含めます。どちらのフォルダもGitの対象外です。
- 正式版のGitHubへの反映後、端末の復元用ZIPを更新します。タグと `main` のコミットが一致し、旧版のタグが残っていることを確認してください。

```powershell
# $viewer と $mesh は release.json のハッシュに一致する配布元ファイル
python -B tools/archive.py v036 $viewer $mesh --rotate archive_r24
```

`--rotate` には未使用の試行番号を指定します。`tmp/archive_r24/` で作った候補を照合し、既に3版あれば版番号が最も古い市街版ZIPだけを新版に入れ替えます。既存ZIPの収録ファイルがタグと異なる場合、想定外のZIPがある場合、最新タグ・HEAD・ローカルに記録した origin/main が異なる場合は更新を止めます。検査だけなら `--stage archive_r25` を指定します。どちらの指定もない場合は既存の3本を入れ替えません。
