'use strict';
const shots = [["procession","前庭に立つ四本の旗","09:21","前庭で、金の横棒を見上げる。布の裾は風が吹くたびに持ち上がるのに、獅子の顔はしっかりこちらを向いている。"],
  ["approach","前庭の掲示板","09:21","花の絵を探していたら、途中で蜂蜜パンのうずまきに目を取られた。稽古道具を抱えた誰かも、同じところで立ち止まっただろうか。"],
  ["outside","花壇から玄関へ","09:21","光の当たる側から見ると、金の翼が白く光る。露台の欄干には丈の短い寮旗が並んでいる。"],
  ["shield","玄関の金獅子","15:09","二階の窓に挟まれた緋の飾り。正面の金獅子の翼を数えるには、石段から何歩か下がるのがいい。"],
  ["courtyard","広場から見上げる","16:45","遠くまで下がると一頭一頭の表情はもう読めない。それでも、どの翼の下に入口があるかはすぐわかる。"],
  ["reception","受付の時計","18:29","一日の音がここに集まる。針が一目盛り進む間に、何人が時計の脇の獅子を横切るだろう。"],
  ["standard","緑の廊下の寮旗","09:21","金の盾より、ずっと下。通り過ぎてしまいそうなところに星がひとつ縫ってある。"],
  ["gallery","訓練場へ続く廊下","09:21","廊下を行くと窓の光が足もとを追い越していく。右手の壁を数えた先が談話室だ。"],
  ["training","稽古の終わり","17:51","窓の間にずらりと掛かった旗。長い一日の終わりには、どれも西日を浴びて同じ方へ駆け出しそうに見える。"],
  ["volume","午後に借りた二冊","17:51","厚いほうは金で巻数を入れた第三巻。薄いほうは植物の本。揃えて返すつもりが、赤い栞だけ先に顔を出した。"],
  ["supper","長卓の向こう","18:29","垂れ幕が吊られた側の席からは、向こうの高窓がよく見える。友だちを探すなら、大きな獅子が何頭目か数えておこう。"],
  ["alvina","アルヴィナの部屋","07:21","朝、鏡に向かう前に目に入るのは、机の上と窓際の赤い布。壁の獅子は一足先に起きている。"],
  ["leticia","レティシアの部屋","07:21","隣の部屋とは同じ広さ。窓の高さも変わらない。並べた本の背の色で、朝の光の見え方が違ってくる。"],
  ["closed","扉の前で","17:51","廊下に残る緑の帯と、背の高い木の扉。ここに来ると、稽古が終わったことをようやく実感する。"],
  ["timber","木肌に小さな星","17:51","ノックをする手を少し止めると、細い線の集まるところに小さな星が見つかる。"],
  ["open","扉がひらく","17:51","扉の隙間から床がひと筋のぞく。次の瞬間、窓辺いっぱいに夕空が広がった。"],
  ["morning","朝の談話室","08:33","青緑の絨毯の端まで光が届く。床を一枚ずつたどると、椅子の脚の下へ木の筋が続いている。"],
  ["evening","夕暮れ、四人の卓","17:51","もうすぐ夕食。それでも椅子を一脚引いてしまうのは、窓の色が床板を渡る、この短い時間のせいかもしれない。"],
  ["night","夜の談話室","21:39","外が藍色になる頃、昼は目立たなかった緋の織り柄が火のそばに残る。朝と同じ席から見てみよう。"],
  ["mantel","暖炉の緋布","17:51","緋の地に、小さな紋が幾つも重なる。中央の円には、緑の廊下で見たのと同じ紺色が残っている。"],
  ["hearth","火のそば","18:37","焚き口の上の煉瓦を一段ずつ目で追う。火にいちばん近い段と、獅子の翼の高さにある段とでは、同じ赤でもずいぶん違う。"],
  ["circle","四脚の椅子","17:51","卓の下へ隠れてしまうほど大きな星。椅子を引いてみると、四方の先がちらりとのぞく。"],
  ["notes","小さな紋章","17:51","玄関で見上げた獅子が、ここではカップ二つの間にすっぽり収まる。赤い栞は、どの頁で止まっているのだろう。"],
  ["promise","手を伸ばせば","17:51","座ったところから、隣の人も届く場所を考えてみる。カップを少し退ければ、真ん中は四人のために空けておける。"],
  ["game","棚の奥の一局","17:51","赤い長椅子の角に収まると、背後は本棚、目の前には指しかけの盤。ここだけは夕食の鐘が少し遠い。"],
  ["notices","稽古と蜂蜜パン","08:33","二本の杖、星の図、青い花、それから蜂蜜パン。小さな紙を一枚ずつ読めば、今週も忙しくなりそうだ。"],
  ["slate","紙を留める場所","08:33","板の右半分には色糸を張ったまま。下の棚に本が積んである。続きの相談は、どうやら放課後らしい。"],
  ["window","振り返ると、窓","17:51","戸口からは炎に隠れて見えなかった棚が、ここからはよく見える。次はどの本を借りようか。"]];
const tiles = [["Standard","standard",576,1152,"寮旗","紺の地、朱の二本線、金の盾。赤い有翼の獅子は左を向く。"],
  ["Mantel","hearth",800,1440,"緋の掛け布","獅子を囲む藍の円と、炎をかたどった小紋。暖炉の上と食堂の壁に。"],
  ["TealRug","rug",1024,1024,"四人の絨毯","四脚の椅子を引くと、深い青緑の上に星がそろう。"],
  ["RoseRug","chessrug",768,768,"盤の下の花","遊び卓の足もとには、茜色の花を織り込んだ。"],
  ["Volume","volume",504,672,"革装の第三巻","天を巡る線を金で押す。窓辺で読むための一冊。"],
  ["Folio","folio",432,576,"植物図譜","深い緑の地に咲いた花。第三巻の隣に。"],
  ["Logbook","logbook",504,672,"寮の帳面","同じ獅子が、片手で持てる大きさになった。"],
  ["Notice","notice",864,1200,"四枚の知らせ","交差する杖、天球図、青い花、蜂蜜パン。色の異なる留め具が目印。"],
  ["Sketch","sketch",512,704,"天球儀の素描","紙に細く引いた線と余白に浮かぶ星。"],
  ["Door","door",512,1024,"星の扉","細い縁飾りを巡らせた木の扉。真ん中に小さな星を焼きつけた。"],
  ["Oak","oak",896,896,"樫","蜂蜜色の木目がカップのそばまで流れる。"],
  ["Walnut","walnut",768,768,"胡桃","黒ずんだ梁と、手の届く腰壁の木。"],
  ["Lime","lime",768,768,"漆喰","砂粒が浮いたり、こて跡に沈んだりする暖かな壁。"],
  ["Damask","damask",768,768,"緞子","赤の中にもうひとつの赤。窓辺や椅子に繰り返す織り柄。"],
  ["Wool","wool",512,512,"毛織り","糸のかすれを残した無地。染め色は家具ごとに変わる。"],
  ["Boards","boards",1152,1152,"床板","何度も磨いた板の照りと、継ぎ目に残る暗い筋。"],
  ["Limestone","limestone",704,704,"石灰岩","窓の縁と建物を支える石。粒と孔の散る淡い地肌。"],
  ["Hide","hide",512,512,"なめし革","折り目に沿って色が抜けた革のしぼ。"],
  ["Brickwork","brick",768,768,"煉瓦","暖炉の上まで積んだ焼きむらのある煉瓦。"],
  ["TileRoof","roof",768,768,"屋根瓦","重なりの下に細い陰がつく赤い瓦。"],
  ["Relief","relief",864,864,"玄関の金獅子","緋の地に、金で描いた浮き彫り。額と留め具には厚みがある。"],
  ["Balcony","balcony",640,640,"露台の横断幕","欄干に掛けるための短い一枚。翼を広げても裾にかからない。"]];
const byId = id => document.getElementById(id);
const select = byId('view'), split = byId('divider'), stage = split.parentElement;
function divide(p) {
    split.value = p;
    stage.style.setProperty('--edge', p + '%');
    split.setAttribute('aria-valuetext', '旧版 ' + p + '%、新版 ' + (100 - p) + '%');
    for (const [name, position] of [['past', 100], ['middle', 50], ['now', 0]])
        byId(name).setAttribute('aria-pressed', p === position);
}
function move(i) {
    const [id,title,time,caption] = shots[(i + shots.length) % shots.length];
    select.value = id;
    byId('today').src = 'after/' + id + '.webp';
    byId('yesterday').src = 'before/' + id + '.webp';
    byId('today').alt = '新版　' + title;
    byId('yesterday').alt = '旧版　' + title;
    byId('title').textContent = title;
    byId('caption').textContent = caption;
    for (const key of document.querySelectorAll('[data-place]'))
        key.setAttribute('aria-pressed', key.dataset.place === id);
}
split.addEventListener('input', () => divide(Number(split.value)));
select.addEventListener('change', () => move(select.selectedIndex));
byId('prev').onclick = () => move(select.selectedIndex - 1);
byId('next').onclick = () => move(select.selectedIndex + 1);
byId('past').onclick = () => divide(100);
byId('middle').onclick = () => divide(50);
byId('now').onclick = () => divide(0);
for (const key of document.querySelectorAll('[data-place]')) {
    key.onclick = () => {
        move(shots.findIndex(row => row[0] === key.dataset.place));
        stage.scrollIntoView({block:'center'});
    };
}
const modal = document.querySelector('dialog');
for (const btn of document.querySelectorAll('[data-tile]')) {
    btn.onclick = () => {
        const [,file,w,h,title,detail] = tiles[Number(btn.dataset.tile)];
        const img = byId('piece');
        img.onerror = () => { img.onerror = null; img.src = btn.querySelector('img').src; };
        img.src = '../../../resources/ignis/' + file + '.jpg';
        img.alt = title;
        byId('tileName').textContent = title;
        byId('tileInfo').textContent = detail;
        byId('dimensions').textContent = 'モデル収録寸法　' + w + ' × ' + h + ' px';
        modal.showModal();
        modal.scrollTop = 0;
    };
}
modal.onclick = ev => { if (ev.target === modal) modal.close(); };
move(0);
divide(32);
