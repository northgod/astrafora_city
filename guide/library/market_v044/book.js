const shots = [["bread","パン屋の朝","敷居","赤い扉の裾に、古い塗りと新しい塗りの境目がある。朝いちばんに蜂蜜パンを買いに来る子の靴は、下の真鍮まで届くだろうか。"],
    ["kitchen","食堂の一歩","敷居","石の真ん中だけが、すべすべして白い。両端には、掃いたあとも細かい砂が残った。"],
    ["forge","鍛冶場の木肌","扉","塗料が薄くなった板に、濃い年輪が浮いてくる。両脇の木は、扉を閉めてもまだ夕日のような色をしていた。"],
    ["grip","白猫喫茶","取っ手","取っ手に手を伸ばすとき、指先がすこし左へ外れる。真鍮のそばの青い塗りが、そこだけ薄くなっている。"],
    ["salt","銅と真鍮","留め具","太い帯のすぐ下、雨がたまりやすい細い隙間に青緑の粒。管に沿って少しずつ下へ延びている。"],
    ["mouth","葉の落ちた朝","雨の前","管の先に黒い口がひとつ。石の上にまだらに残るのは、前の雨が運んできた土の色。"],
    ["flow","屋根からの返事","雨の中","軒から離れたところに落ちた雨も、最後はここから顔を出す。水の糸が跳ねるところから、濡れた石の色が広がっていく。"],
    ["ring","雨が過ぎたら","雨のあと","目地の暗さと、空を映す小さな水面。先ほどと同じ場所にしゃがんでも、見える色が違っている。"],
    ["stones","鉢の陰","石畳","鉢と水の落ち口のあいだに、細い緑が石の縁を伝っていく。歩く足には隠れてしまうほど小さい。"],
    ["washed","石の谷間","雨のあと","高くなった石の背から先に、明るい地肌が戻る。砂を抱え込んだ継ぎ目には、まだ水が残る。"],
    ["evening","宵の敷石","夕暮れ","同じ場所に明かりが差すと、灰色の石が葡萄の皮に似た色を帯びた。"],
    ["front","焼きたての窓","帰り道","パン屋に灯りがともり、窓いっぱいに丸いパンが並ぶ。朝に見た真鍮の蹴板が、こんどは窓の色に染まっていた。"],
    ["silversmith","星の計器店","木目","窓辺の星の道具に気を取られて、行きには見落としていた。扉のふちにだけ、薄い金色の木目がのぞいている。"],
    ["kick","真鍮の蹴板","食堂","裏通りへ入った西日が蹴板を横切っていく。敷居に近い木には、短い擦り傷がいくつも重なっている。"],
    ["flowers","花屋の雨宿り","軒下","鉢と柱の隙間から、水の糸が一本。しばらく眺めていると、向こうの壁が石の上にも伸びてきた。"],
    ["street","石畳の向こう","通り","雨の上がった商店街に、もう一軒、もう一軒と灯りがともる。ここから見ると、扉の小さな傷も一枚の色に戻っている。"]];
const tiles = [["in","oakskin",640,1280,"扉の木目と剥がれ","濃淡を木目に合わせ、板ごとに位置をずらす。下塗りの剥がれ方は、手入れの度合いに応じて変わる。"],
    ["in","sett",1024,1024,"石灰岩の結晶と小さな孔","ひとつの石を拡大した見本。目地を彫った石に重ね、小さな凹みが光を拾うようにする。"],
    ["in","coppersalt",512,1024,"銅の腐食と雨筋","濃いところは銅の地色が残り、白い筋には緑青が育つ。金具と管では色の出方が違う。"],
    ["in","grit",768,768,"目地の砂と苔","細かな粒を石の隙間に残す。人のよく通る場所では薄く、鉢のそばでは濃く。"],
    ["in","abrasion",1024,512,"靴先の擦れ","乾いた筆で描いた弧。靴の先や、取っ手を探した指の擦れに使った。"],
    ["in","runnel",768,1024,"水が跳ねた跡","絵の上の小さな白い点が、管から伝った水の落ち口。雨がやんだあとも土の色が残る。"]];
const byId = id => document.getElementById(id);
const select = byId('view'), split = byId('divider'), stage = split.parentElement;
function divide(p) {
    split.value = p;
    stage.style.setProperty('--edge', p + '%');
    split.setAttribute('aria-valuetext', byId('past').textContent.slice(2) + ' ' + p + '%、筆致あり ' + (100 - p) + '%');
    for (const [name, position] of [['past', 100], ['middle', 50], ['now', 0]])
        byId(name).setAttribute('aria-pressed', p === position);
}
function move(i) {
    const [id,title,time,caption] = shots[(i + shots.length) % shots.length];
    select.value = id;
    byId('today').src = 'after/' + id + '.webp';
    byId('yesterday').src = 'before/' + id + '.webp';
    byId('today').alt = '筆致あり　' + title;
    const left = '筆致なし';
    byId('past').textContent = '← ' + left;
    byId('yesterday').alt = left + '　' + title;
    divide(+split.value);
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
        img.src = '../../../resources/market/' + file + '.jpg';
        img.alt = title;
        byId('tileName').textContent = title;
        byId('tileInfo').textContent = detail;
        byId('dimensions').textContent = '本編収録　' + w + ' × ' + h + ' px';
        modal.showModal();
        modal.scrollTop = 0;
    };
}
modal.onclick = ev => { if (ev.target === modal) modal.close(); };
move(0);
divide(32);

const sky = document.querySelectorAll('[data-rain]');
function rain(key) {
    const [,title,time,text] = shots.find(entry => entry[0] === key);
    byId('reach').src = 'after/' + key + '.webp';
    byId('reach').alt = '蜂蜜パンの店の雨樋　' + time;
    byId('sky').textContent = title;
    byId('damp').textContent = text;
    for (const btn of sky) btn.setAttribute('aria-pressed', btn.dataset.rain === key);
}
for (const btn of sky) btn.onclick = () => rain(btn.dataset.rain);
rain('mouth');
