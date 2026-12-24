# アストラフォラ 生態台帳

[生態台帳](index.html)　／　[建物から探す](buildings.html)　／　[場所から探す](index.html#view=sites)　／　[分布台帳の正本](分布台帳.json)　／　[3Dプロジェクト](../README.md)

街の緑から沖合の魚まで、名前・場所・季節・記録の根拠を一緒に引ける。HTML は手元のブラウザーで開く。例えば [イグニス寮の中庭](index.html#site=ignis)、[西取水口の造形](index.html#site=gate&state=造形)、[鳥の声](index.html#group=birds&state=音)。検索欄は学名や別名、識別子にも対応する。

## 建物から探す

[建築と周辺の生態](buildings.html)を開き、地図上の点か左の一覧を選ぶ。「周辺」で拡大し、候補の名前を押すと生き物の資料へ移る。生態台帳からは「建物と地図で見る」で候補地を比べられる。どちらもローカルで開ける。

| 見比べる場所 | 配置を決める手掛かり |
|---|---|
| [白い時計塔](buildings.html#id=clock) | 日にさらされる笠石、雨が曲がる北の目地、鳥の止まる高所。文字盤と手の届く腰石は空ける。 |
| [蜂蜜パンの店](buildings.html#id=bakery)と[花屋](buildings.html#id=flowers) | 人の足と箒が通る所は途切れる。水が砂を残す所と、鉢の裏で土が湿り続ける所を分ける。 |
| [イグニス寮](buildings.html#id=ignis)・[アズライト寮](buildings.html#id=azurite)・[クロノス寮](buildings.html#id=chronos) | 朝の掃除、読書の場所、機材の搬入路。同じ緑でも手の届く範囲が違う。 |
| [西取水口](buildings.html#id=westWeir)と[管理小屋](buildings.html#id=westHut) | 淡水に洗われる段と飛沫だけ届く上段の境を追う。[流水に伏す苔の候補地](buildings.html#species=M06)で他の岸にも移れる。 |

- **個別記録**は施設、通り、橋のたもとなどに書き添えた配置案。通行や手入れで空ける所と、候補が育つ条件を一緒に読む。敷地に複数の建物や見どころがあるため、地点数と建物の棟数は異なる。
- **条件から推定**は、まだ個別の記述がない商店・住宅や橋を探す入口。「建物・地点」に切り替えるか、検索欄で `H049`（建物台帳の49件目、見出しを含む50行目）、`Q06`（河岸住宅）、`BR01`（橋）などを引ける。主店舗と同じ業種の別店舗に注意。
- **地形区画**は `P5044` のように番号で引く。建造時の省略や分割があるため、ここでの提案は敷地の下調べに使う。近景の台帳と重なる区画もある。
- 個別記録だけが生態台帳の「分布案」にも載る。推定を含めて比較するには建築地図の範囲を「全範囲」にする。造形・表面・音で絞ると実装済みの根拠を確認できる。

### 水面下の観察

[西取水口の釣り座](index.html#site=gate)では鱒、ローチ、ガジョン、パーチを水中と水上の両方から探せる。[水路が曲がる所](index.html#site=reachBed)から[沈砂池の底](index.html#site=settlingBed)へ進むと、石の間や枝の周りに沈水草が残り、砂をさらった筋では途切れる。視点は[市街ビューアーの水中操作](../README.md#制作中西取水口の水中から沈砂池へ)を参照。水草の種は未同定。

[魚と水の月別記録](../source/fishery.hpp)は釣り座122、曲がり125、流入口126、砂舟の下127、右岸の合流点131の5地点。索引では126と127を沈砂池にまとめ、131は[水車の庭](index.html#site=millrace&state=造形)に収めた。各魚種の「造形」は実際に表示できる場所を示す。どの月にも必ずいるわけではない。10年目の手入れの有無で、池を離れるガジョンと小屋の砂利に寄る群れの両方を追える。地点間を移る個体そのものや、池尻橋から下流の魚群は未実装。

右岸の合流点では、起動時の「水車への分水」を変えると、同じ年月でも砂利の露出や魚の居場所が変わる。砂さらいを10年休んだ月に、砂舟の下と右岸で12投ずつ試す。**Ctrl + Shift + PageUp** で仕掛けを浅くすると、泥から離れたローチの反応と、底にいるガジョンの反応を比べられる。釣果は同じ魚影から計算した目安。魚種ごとの反応や個体数はこの街の仮定。

水中視点127では、[管理人の測深](../source/bed_cycle.hpp)で砂さらいの時期が決まる。舟が通ったあと、[両脇に残った草](buildings.html#id=westPond)から筋の内側へ[帯状の沈水草](index.html#id=P07)が戻っていく。計算上の一株は一緒に揺れる葉の束。堆積量や回復の速さはこの街で景色を見比べるための仮定。

### 沈砂池から通学運河へ

石段では[イトヨ](index.html#id=F08)が水草の先で止まり、砂舟のそばでは[ブリーク](index.html#id=F09)の列が次々に向きを変える。日中はその下の沈木を探してみよう。[ヨーロッパオオナマズ](index.html#id=F10)の頭が枝の間に見える。水面を叩く大きな狩りは街の一日に一度、十の候補のうち一か所で起こる。[同じ場面を水の上下から見る方法](../README.md#砂舟の下にひそむ大魚)。

[水面のボイル](index.html#id=F07)は、魚の姿より先に音に気づくこともある。西門橋の欄干から見下ろすと、大きな輪の脇に小魚が落ちた輪が見える。西の観測区では月別の魚影を使い、古川筋から通学運河では時刻と場所を決めて演出している。

[古川筋の分布](index.html#site=oldcut)と建築地図を行き来して、同じ淡水域でも手を入れる場所と、生き物が残る場所を見分ける。[池尻橋](buildings.html#id=BR12)と[水尺](buildings.html#id=gauge)では、水に伏す苔を目盛から離れた側石に寄せる。[舟大工の船台](buildings.html#id=slip)では、舟を動かす板を空けて杭の陰を魚の候補地にする。[西門橋](buildings.html#id=BR05)の下流には[干し布の桟橋](buildings.html#id=drying)がある。各地点の「分布案」はこれから造形を検討するための記録。

古川筋の家は [C001](buildings.html#id=C001) から [C115](buildings.html#id=C115) まで一軒ずつ地図に載せ、同じ岸に並ぶ27組ごとに周辺の手入れと分布案を共有する。配置を変えるときは[家並みの配置表](../source/cut_rows.hpp)と[建築周辺](建築周辺.json)の `cut開始距離`（例 `cut142`、`anchor` は `row`）を合わせる。施設では `s` に沈砂池からの距離、`left` に下流を向いて左が正の横距離をメートルで記す。橋は地形の橋番号を使う。変更後は下記の手順で索引を更新する。

### 沈砂池の右岸・水車の庭

[河岸の三工房を地図で比較](buildings.html#type=河岸の工房)すると、動力を使う庭と水を汲む二つの河岸が分かる。[水車の庭の分布](index.html#site=millrace)では、[取水格子](buildings.html#id=millScreen)から[粉挽きと麦搗きの水車](buildings.html#id=millWheel)を経て[沈砂池との合流点](buildings.html#id=millReturn)までを追える。流水に伏す苔は定位置にある石に残し、軸受と交換する羽根板を空ける。穀倉の扉と荷車の通り道も空ける。

[紙漉き場](buildings.html#id=paperLoft)は池尻橋の下手、[染物屋](buildings.html#id=dyeHouse)は西門橋を過ぎた古川筋の左岸。取水桟橋の基準点は沈砂池からそれぞれ210 m、1,036 m。紙を干す庇の下にも染液を回収する溝にも植栽を置かない。河岸の工房と桟橋の位置は [古川筋の測点](../source/cut_plan.hpp) の `paperBank`、`dyeBank` と、建築周辺の `local`（流れに沿った距離と左岸側への距離）から復元する。

地図には[西堰の測点](../source/west_plan.hpp)と[水車の測点](../source/mill_plan.hpp)から分水路の水際を重ねる。建築周辺の `anchor` に `{"mill":[x,z]}` を指定すると、車軸の中央を原点に、流れに沿う向きが x の正、池側が z の正になる。単位は m。暗渠には地表の岸線を引かず、二つの木橋は古い地形の橋番号をずらさずに追加している。

### 古川筋右岸の三工房

[三工房の小広場](buildings.html#type=三工房の小広場)では、[敷石](buildings.html#id=toolCourt)の中央と格子の脇、[鍛冶工房](buildings.html#id=toolForge)の炉と外壁の雨受けを見比べる。[木工工房](buildings.html#id=toolJoiner)では樽の裏、[革細工工房](buildings.html#id=toolLeather)では日除けの外の鉢が候補地。生き物の名前は分布案。建築周辺の `court` は [craftBank](../source/cut_plan.hpp) の中心を原点に、上流と陸側を正とする二つの距離（m）で記録する。

### 織工町から東港へ

[中継機の大工房](buildings.html#id=relayHall)は、幅18 mの水路を下ると橋の先の右岸にある。[荷揚げ岸](buildings.html#id=relayQuay)では縄が擦れる杭の表と、水の緩む裏を分ける。[岸道](buildings.html#id=relayRoad)では橋への曲がり角と、荷車が届かない幹の裏を見比べる。[分布台帳](index.html#site=relay)の近景樹と花鉢は造形済み。苔、地衣、小魚は分布案。

地図の三つの代表点は、[河岸の測点](../source/relay_plan.hpp)から上手と内陸への距離をメートルで取り、東・北座標に直したもの。組立場は (0, 31)、荷揚げ機は (−9.2, 10.37)、岸道のナラは (43.2, 19.95)。工房や木を移したら建築周辺の代表点も見直す。

### 東港手前の帆布仕立て場

[下桟橋の裏](buildings.html#id=sailLee)には[帯状の沈水草](index.html#site=sail)を38株置いた。視点137で係留鎖をたどってから、138で杭の間へ入る。荷揚げが途切れると奥の草際にローチが戻るという案は分布の候補に留めている。水底と泥のつき方はこの水路の仮の形状に合わせた。

[仕立て場](buildings.html#id=sailHall)の測点は大工房から66 m下流。同じ向きの軸で、裁ち場 (0, 25.9)、[舟具の小屋](buildings.html#id=sailRope) (−18.1, 24.4)、[試し帆の柱](buildings.html#id=sailMasts) (22.6, 15.98)、[吊り荷の下](buildings.html#id=sailStage) (−8, 6.15)、杭陰 (9.2, 6.94) を代表点にした。岸の目地や台石の苔、笠石の地衣は候補で、荷車や綱が擦れる場所を空ける。

### 東港の船溜まり・舟修理場

[引き揚げ小屋](buildings.html#id=slipShed)から[船台](buildings.html#id=slipWays)に出ると、レールが水中まで続く。新しい外板を運ぶ通路や、濡れた足場の踏み面は空けておく。視点151は[斜路の杭下](buildings.html#id=slipPiles)。舟の出入りが止まった後に小魚が戻るという分布案を記録した。岸壁の苔と[道具小屋](buildings.html#id=slipTools)の煉瓦目地も今後の候補。

[裏手のナラ三本](buildings.html#id=slipOaks)は[分布台帳](index.html#site=slip)に造形済みとして登録。樹皮に付く地衣は候補。位置の基準は[帆布仕立て場から下流へ53 m、岸の内側へ34 m](../source/slip_plan.hpp)。同じ向きの軸で引き揚げ小屋 (12, 0)、道具小屋 (7.52, 10.84)、船台 (−10.37, 0)、水中の杭 (−21.5, −3.12)、真ん中のナラ (13.4, 21.62) を代表点とした。

### 木場と積み出しの河岸

[北西の木場](index.html#site=logYard)は分かれ瀬の下の淡水域 B。[筏を解く斜路](buildings.html#id=portLogRamp)では横木に丸太を転がすあいだと、仕事が終わり筏の影に魚が戻る頃を分けた。人が擦る所は空け、苔の候補は固定した石の側に置く。

[東港の荷積み岸](index.html#site=eastLoads)は閘門の内側の水域 C。舟修理場の向かいに四棟を区別し、[下桟橋の奥](buildings.html#id=portEastSteps)に小魚が入るのは舟が離れた後とした。[南東の積み出し岸](index.html#site=exportQuay)は感潮淡水域 D。[塩樽の倉](buildings.html#id=portSeaSalt)にある塩は海側から届いた荷で、岸の塩分は示さない。各施設で新たに登録したものはすべて分布案。

代表点は[三つの岸の基準点](../source/ports_plan.hpp)と[荷蔵・斜路・桟橋の配置](../source/river_ports.hpp)から東・北の距離に換算した。既存の木場と積み出し岸の点は岸線上、各棟はその奥にある。

### 北西の荷揚げ場　麦穂の市

[木場の東隣の市場](index.html#site=upriver)も淡水域 B。[食料舟の桟橋](buildings.html#id=fairBerth)は、朝の荷が上がる間と、その後に小魚が杭の陰に戻る頃を分けた。[量り場](buildings.html#id=fairWeigh)の石積みと[天幕の柱裏](buildings.html#id=fairPitch)は、掃き清める石畳と雨水が残る目地を分ける。[仕分け棚](buildings.html#id=fairSort)は乾いた敷木を空け、[乾物蔵](buildings.html#id=fairDry)の営巣候補は高い梁の裏に限った。

[大屋根の前](buildings.html#id=fairHall)の花箱二つと、[腰掛け](buildings.html#id=fairRest)の後ろのナラ四本、低い草花を造形した。小魚、苔、幹の地衣、鳥の営巣は分布案。市に並べた林檎や穀物の産地は未定で、当地の植生には数えない。[岸に沿う座標](../source/northfair_plan.hpp)と[市場の配置](../source/northfair.hpp)から代表点を求めた。

### 北西大卸市場

[八つの上屋](buildings.html#id=tradeBay1)、[青果棟](buildings.html#id=tradeFruit)から工房資材の蔵までの四棟、[取引所](buildings.html#id=tradeHouse)、[食料口](buildings.html#id=tradeFood)と[資材口](buildings.html#id=tradeFuelGate)、[下桟橋](buildings.html#id=tradeSlip)を同じ淡水域 B に追加。荷を積む床や車輪の通る面と雨落ちに残る砂を分けた。建設範囲にあった仮の樹木は描画を外した。麦穂の市のナラ四本は残る。上屋の苔、軒下のイワツバメ、船の退いた後の若いパーチは分布案。荷の量で変わるのは[船席と荷役](../source/wholesale.hpp)の表示まで。

### 北門と問屋街

[北門](buildings.html#id=north) は従来の測点を使用。[警鐘塔](buildings.html#id=gateWatch)と東塔、[旧道の荷車溜まり](buildings.html#id=gateWagons)、新しい曲がり、[水飼い場](buildings.html#id=gatePump)と問屋11軒を加えた。測点は[門と店の配置](../source/northgate_plan.hpp)による戸口の代表位置。生育条件を見直すときは[通りの植え方](../source/northgate.hpp)も参照。

[北門周辺の造形](index.html#site=northgate&state=造形) は水飼い場と旧道のナラ、荷車道の並木、植え桝と窓の花。鉢土に残る苔、軒下のイワツバメ、幹の地衣などは分布案。台の上の林檎や香草の産地は未設定。水飼い場は川の水域に含めない。

### 問屋裏の厩舎と朝食堂

[車大工](buildings.html#id=mewsWheel)と[装蹄場](buildings.html#id=mewsSmith)の先、[六馬房の厩舎](buildings.html#id=mewsStable)に[荷馬 D01](index.html#id=D01)が休む。日の出に近い時間に[御者の朝食堂](buildings.html#id=mewsBreakfast)の縁から[水槽](buildings.html#id=mewsWater)を見る。三頭の休息と栗毛の水飼いは時間で出し分ける静止造形。装蹄中の馬や移動は未設定。表通りの水飼い場と裏の水槽は別の地点。

[引き馬の庭](index.html#site=mews)にはナラ二本と植え桝、食堂の二階に花箱。壁の目地の苔、樹皮の地衣、イワツバメは候補。水槽の縁、掃かれる蹄の通り道、車輪の転がる坂板は空ける。測点は[裏道と店の配置](../source/ostler_plan.hpp)と[厩と朝食堂の造形](../source/ostler.hpp)による。

### 北門の坂・燕の便り所と代書屋

[便り所](buildings.html#id=letterHouse)と[代書屋](buildings.html#id=letterScribe)の間の[抜け道](buildings.html#id=letterWalk)は、両端から日が差す。中央の磨かれた石と、靴から落ちた泥のたまる縁を分けて見る。[ナラと窓の花箱](index.html#site=letters&state=造形)は造形済み。屋号の燕は金工で、鳥の観察記録には数えない。

### 北門の紙問屋裏・折羽印書所

[植字台](buildings.html#id=pressType)から[印刷機と紙干し場](buildings.html#id=pressHouse)を経て、[糸綴じと折丁の渡し台](buildings.html#id=pressBind)まで床が続く。[二階と前廊の花箱](index.html#site=printWorks&state=造形)はすべて屋外。紙に土や雫が落ちないよう、受け渡しは軒の内側で行う。湿った目地の苔と裏の軒のイワツバメは分布案。紙の上には描かない。

裏庭に二本、製本側と前庭に一本ずつ植えた木は、近くで見るとナラの葉になる。植字の北窓の前を空け、日中の細かい作業の光を取り込んだ。

### 学園坂から石橋まで

[五つの陸地の福祉網](../tools/welfare/index.html)では既存の三軒に加え、診療所25、消防詰所15、孤児園5の外観を建てた。区画 ID は模型の配列添字に1を足した番号。地形の仮区画に同じ ID で追記し、重複して数えない。例は[高台の診療所](buildings.html#id=P2558)と[旧市街の孤児園](buildings.html#id=P2156)。

診療所と孤児園は[前庭の鉢](../source/welfare.hpp)に種未同定の草花を二鉢ずつ造形。水やりで土が残る箇所を記録した。消防詰所は車寄せを空け、塔の石帯に着生する地衣を候補にした。いずれの地区でも苔や地衣は分布案。

学園の門の外には[ナラの木陰](index.html#site=hillCare&state=造形)をそれぞれ二か所設けた。診療所に連れを待つ人も、教室の終わりを待つ人も、入口に背を向けずに座れる。

[糸星の家](buildings.html#id=threadHouse)と[坂の診療所](buildings.html#id=hillClinic)の[前廊の鉢と窓箱](index.html#site=hillCare&state=造形)は造形済み。前廊の中央は担架や人のために空けた。[学園の医務室](buildings.html#id=infirmary)は校内の別棟。[石橋消防詰所](buildings.html#id=bridgeWatch)は二台を通す石畳に植栽を設けない。雨の残る目地、土の付く窓箱、鐘楼の笠石の候補は分布案。

### 北門・本の庭

[練墨工房](buildings.html#id=inkMill)と[活字鋳造所](buildings.html#id=typeFoundry)の各戸に二鉢。[市民図書館](buildings.html#id=publicLibrary)の前を含め、[三本の木と鉢の葉](index.html#site=bookCourt&state=造形)を屋外に作った。鉢の下や石の継ぎ目の苔、腰掛けの下の地衣類は分布案。屋内の刷り見本、活字、紙の地図は乾いた場所に置く。

### 通学路の製本屋兼書店

[通学路の一軒](buildings.html#id=bindery)をそのまま使った。店先で本を広げるのは庇の下。吊り鉢は隣家寄りの端にあり、絵本を開く台と折丁を運ぶ戸口から離れている。閉店後の舗道には、台を引くたびに擦られる場所が残る。石の境の苔と外縁の地衣は分布案で、室内には広げていない。

### 東閘門

[内扉の手前](index.html#site=eastGate)は管理水位の水域 C、[外扉の先](index.html#site=tideGate)は干満のある淡水域 D として記録した。閘室の水位は一回の通航中にも変わる。両側で同じ高さに苔を並べず、内側では石の目地、外側では水に洗われる帯の上を候補にする。[吐き口の小魚](buildings.html#id=lockOutlet)は排水と出舟の後を想定。[閘門の位置](../source/east_plan.hpp)と[建物の配置](../source/east_lock.hpp)から割り出した五地点の分布はすべて案で、石壁の色の帯は濡れ跡。

[番小屋側の腰掛け](buildings.html#id=lockPath)と[外川側の木陰](buildings.html#id=lockPathOuter)にも代表点を置いた。両岸のナラと低い草花、番小屋の窓の花箱は造形済み。幹の地衣、敷石と花箱の苔は分布案。

### 南東外河岸の船宿と船舶補給商

[船宿](buildings.html#id=seaInn)の窓辺に花箱四つ、入口に二鉢。[広場](buildings.html#id=seaInnOak)では荷車の通りを挟んでナラを二本ずつ植えた。実際に描いた草花の種は未定。花箱の苔と樹皮の地衣は分布案。

[船舶補給商](buildings.html#id=seaStores)の綱と帆布は乾いたひさしの下にしまう。苔の候補は脇壁と[受け渡し所](buildings.html#id=seaDispatch)の雨落ちに限った。[舟を結ぶ石岸](buildings.html#id=seaBollard)は水域 D の感潮淡水。流れに触れる下段と、綱で磨かれる上面を分けて考えた。[外河岸の座標](../source/haven_plan.hpp)と[建物・杭・植え桝の配置](../source/seafarers.hpp)から五地点の代表点を求めた。

### 位置と推定の読み方

地図は時計塔を原点に東・北を正とするメートル表示。座標は代表点で、実物の壁面や入口とはずれる場合がある。[都市の測点](../resources/coordinates.json)と[近景の建物台帳](../resources/Housebook.csv)を[歩道橋の座標変換](../tools/house_scout.py)で重ねる。主店舗は[店先の位置](../resources/Doorways.csv)との距離が5 m未満で業種が合うことを確かめる。蜂蜜パンの店には台帳の正面を使う。西の堰・沈砂池・小屋は[取水口の平面](../source/west_plan.hpp)を参照する。

[建築索引の処理](buildings.py)は地形データ `resources/island_v002.bin` の岸線まで35 m以内、樹木点まで20 m以内の距離を表示する。距離欄が空でも、小さな水路や街路樹がないとは限らない。橋は中央を示すので両岸の橋脚も確かめる。

- 商店・住宅は通行の値が0.65以上なら敷石の隙間、ほかは石の表面を候補にする。花屋・薬草店では鉢土、手入れが0.45未満で経年が0.65を超える家では古い目地、それ以外は正面が北寄りなら壁脚、南寄りなら天端を優先する。
- 地形区画では高さ案15 mと幅12 mを境に、天端と壁脚、平面と隙間を選び分ける。岸や樹木が近ければ、水際や樹皮、根元も検討する。これらは制作中の探し方の目安。実際の材質、淡水かどうか、日陰、濡れ方、清掃範囲は現場ごとに確かめる。

[街区台帳](../tools/quarters/index.html)で一括建造した住宅は P 番号を維持する。個別記録のある場所は優先し、そのほかの住宅は [街区別の配分](../tools/quarters/plan.js)を索引作成時に参照して、[周辺の候補](建築周辺.json)を割り当てる。岸から 65 m 以内なら濡れた目地、それ以外で正面が北寄りなら基礎石の陰、ほかは舗石の縁を候補にした。これは上の 35 m 以内の距離表示より広く拾うための仮定。花台は鉢土、並び家は二軒の踏み筋の間も見る。入口の前は空ける。品種の同定や生物の実装とは別に扱う。

### 追加・移設のたびに

1. [建築周辺.json](建築周辺.json)の `places` に一地点一件で書く。既存の地点は同じキーを更新する。測点の追加時は同じキーで記録する。地図の自動候補を個別記録にするときは元の ID を使う。
2. `name` は施設名、`anchor` は下表の位置、`clear` は生活や手入れで空ける所。`plan` に生き物の ID と「どこに、どんな条件で、どう残るか」を書く。まだ候補を絞れないときは `"plan": {}` と `"pending": "雨樋の位置が未定"` のように理由を残し、条件が決まったら置き換える。
3. 同じ敷地の既存記録とまとめる場合だけ `site` を指定する。例として建物 ID `westWeir` は敷地 `gate`（西取水口）に属し、建物 ID `gate` は学園の正門を指す。省略時は `building_` と地点キーをつないだ場所が索引に生まれる。
4. 下の[更新手順](#更新手順)で両方の索引を更新する。配置案は索引を作るときに結合されるので、分布台帳の `records` に同じ案を写さない。後で実装したら、実際に造形・表面・音で確認できた内容と根拠を `records` に追記し、案も見直す。

| 位置の出所 | 地点キーと `anchor` |
|---|---|
| 都市の測点 | 測点名を両方に使う。例は `clock` |
| 正面のある店・住宅 | 主店舗は店のキーと `door`、河岸住宅は `Q01` などと `quay`、その他は `H001` などと `house` |
| 地形の橋・区画 | `BR01` などと `span`、`P0001` などと `plot`。地形や台帳の並べ替え時は番号と位置を照合する |
| 新しい独立施設 | 英字から始める固有のキーと `[東, 北]` の数値2個。測点登録後は測点に合わせる |

### 苔・地衣類の質感を決める

既存の[石に付く苔](index.html#id=M01)、[幹の地衣](index.html#id=L01)、[敷石の地衣](index.html#id=L02)から関連項目を引く。緑色の表現だけでは種を確定できない。参考種のカードは基質と水分が合うかを先に見て、乾いた日と雨上がり、接写と遠景の差を比べる。

`texture` は `habitat`（適地）、`avoid`（避ける面）、`scale`（作画寸法）、`palette`（乾・湿・差し色の順に6桁の色を3色）、`dry`、`wet`、`near`、`far` を記入。寸法と配色は3D美術の初期案で、資料から測定した値ではない。学名と参照先を `latin`、`ref`、`url` に残す。例として[丸い株の苔の資料](https://www.bibsbryology.org/learning/species-finder/grimmia-pulvinata/)と[石の上の地衣の資料](https://britishlichensociety.org.uk/resources/species-accounts/protoparmeliopsis-muralis)で、輪郭の違いを見比べられる。

## 分類から探す

<!-- groups -->
| 分類 | 項目 |
|---|---|
| [樹木・低木](index.html#group=trees) | [シナノキ](index.html#id=T01)、[カエデ](index.html#id=T02)、[ナラ](index.html#id=T03)、[ヤナギ](index.html#id=T04)、[イチイの刈り込み](index.html#id=T05)、[植え桝と中庭の木](index.html#id=T06)、[遠景の針葉樹](index.html#id=T07)、[遠景の広葉樹](index.html#id=T08)、[セイヨウハンノキ](index.html#id=P01)、[プラタナス](index.html#id=T09) |
| [つる植物](index.html#group=vines) | [壁面の蔦](index.html#id=V01)、[ホップ](index.html#id=V02)、[セイヨウキヅタ](index.html#id=V03) |
| [草花・ハーブ](index.html#group=flowers) | [花壇と鉢の草花](index.html#id=H01)、[管理人の鉢植え](index.html#id=H02)、[窓台のハーブ](index.html#id=H03)、[花器の花](index.html#id=H04)、[スミレ](index.html#id=H05)、[ヒナゲシ](index.html#id=H06)、[ヒナギク](index.html#id=H07)、[ヒース](index.html#id=H08)、[ツタバウンラン](index.html#id=H09) |
| [菜園・作物](index.html#group=crops) | [菜園の葉物](index.html#id=C01)、[木の格子に沿わせたつる野菜](index.html#id=C02) |
| [芝・下草](index.html#group=ground) | [クローバーの芝](index.html#id=G01)、[近道の下草と小花](index.html#id=G02)、[シダ](index.html#id=G03)、[古壁の扇形のシダ](index.html#id=G04) |
| [水草・湿地植物](index.html#group=wetland) | [ヨーロッパトチカガミ](index.html#id=P02)、[小さなウキクサ](index.html#id=P03)、[ヨシ](index.html#id=P04)、[アッケシソウの仲間](index.html#id=P05)、[アマモ](index.html#id=P06)、[帯状の沈水草](index.html#id=P07)、[石際の抽水草](index.html#id=P08) |
| [苔（蘚苔類）](index.html#group=moss) | [石に付く苔](index.html#id=M01)、[壁の銀灰色の丸い苔](index.html#id=M02)、[目地に並ぶねじれ葉の苔](index.html#id=M03)、[敷石の銀色の苔](index.html#id=M04)、[下草に交じる羽状の苔](index.html#id=M05)、[流水に伏す苔](index.html#id=M06)、[鉢土の杯をもつ苔](index.html#id=M07) |
| [地衣類](index.html#group=lichen) | [幹に広がる地衣](index.html#id=L01)、[敷石の地衣](index.html#id=L02)、[樹皮の淡い黄緑の地衣](index.html#id=L03)、[石の上の薄い円盤状の地衣](index.html#id=L04)、[鳥の止まり場の橙色の地衣](index.html#id=L05) |
| [魚類](index.html#group=fish) | [ブラウントラウト](index.html#id=F01)、[ローチ](index.html#id=F02)、[ヨーロピアンパーチ](index.html#id=F03)、[ガジョン](index.html#id=F04)、[ヨーロッパウナギ](index.html#id=F05)、[ヨーロッパフラウンダー](index.html#id=F06)、[小魚の群れと水面の捕食音](index.html#id=F07)、[イトヨ](index.html#id=F08)、[ブリーク](index.html#id=F09)、[ヨーロッパオオナマズ](index.html#id=F10) |
| [甲殻類](index.html#group=crustaceans) | [ブラウンシュリンプ](index.html#id=W03)、[ヨーロッパミドリガニ](index.html#id=W04) |
| [昆虫](index.html#group=insects) | [カゲロウの仲間](index.html#id=W01)、[キヅタに通うハナバチ](index.html#id=I01) |
| [鳥類](index.html#group=birds) | [アオサギ](index.html#id=W02)、[小鳥のさえずり](index.html#id=B01)、[クロウタドリ](index.html#id=B02)、[軒下のイワツバメ](index.html#id=B03)、[キセキレイ](index.html#id=B04) |
| [家畜](index.html#group=domestic) | [荷馬](index.html#id=D01) |
<!-- /groups -->

## 記録の読み方

- **造形・表面・音** は、場所ごとに何を実装しているかを示す。石段で厚みのある苔と石材に描いた苔が共存するように、一つの項目に複数の記録がある。鳥の声は個体や営巣の証拠に含めない。
- **地図・分布案** は設計上の位置と、生き物を見せる候補や回遊の道筋。水域 A〜F では主な観察場所、別の候補地、通過地点を区別する。西取水口で描いた一尾を上流や合流域で造形したとはみなさない。
- **素材** は所蔵する見本や音源。素材庫は生育・生息場所の集計から外す。色の見本とモデルの名前は一致しないことがある。たとえば T02 のカエデの葉は T09 のプラタナスの質感を使う。
- 見出しには種、仲間、樹形、複数の花の寄せ植えなどを含む。件数は索引の項目数。学名は実在の参照種、季節は見せ場。未記録の場所や季節にもいる可能性がある。通学路の街路樹の本数は当時の配植記録で、市全体の集計には使わない。
- 3D制作内で更新する。アニメで同じ個体数や植生を再現する必要はない。市街モデルの復元用 ZIP にこのフォルダは含めない。

## 更新手順

1. [分布台帳.json](分布台帳.json) の `entries` を名前・別名・場所で調べる。既存の ID は分類が変わっても維持する。新規は英字で始まる重複のない短い ID にし、`name`、`group`、`aliases`、`mark`、`records` を記す。分類を増やす際は `groups` に大見出しと表示名を足す。ID の頭文字で分類を決めない。
2. `sites` は敷地、`zones` はエルネ川の広域区分。敷地を水域と合わせて検索する場合だけ `waterSites` で結ぶ。`records` の各行に `site`、`state`、`note`、`refs` を記入。素材は `library` に置く。水域全体の案は `byZone` に主・副・通を書き、未記録は省略する。陸上の項目に水域は不要。
3. `sources` は「見出し、プロジェクト直下からの相対パス、ファイル中で一意に見つかる短い文字列」の順。画像は先頭二つだけ。位置が変われば行番号は索引更新時に引き直す。外部の文献は `ref` と `url` に、季節の場面案は `calendar` に残す。
4. 市街のプロジェクト直下で次を実行する。最初のコマンドで生態台帳・建築地図の両方と上の分類表を更新する。二つ目は読み取り専用。建物名から生き物を開き、そこから同じ建物へ戻れるかも確かめる。

```powershell
python -B -X utf8 ecology/index.py --update
python -B -X utf8 ecology/index.py --check
```

## 読み物

[水辺篇　エルネ川を下る](水辺篇_v001/生態図鑑.html)　／　[PDF](水辺篇_v001/生態図鑑.pdf)　／　[初版の地図・図版・資料](水辺篇_v001/README.md)

刊行時点の本文と挿絵はそのまま残す。台帳とは同じ識別子で結び、収録した項目だけ `readings` に記す。図鑑の篇をまたいで同じ生き物が登場しても、生態台帳には一つの項目を使う。
