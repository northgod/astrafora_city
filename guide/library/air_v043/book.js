const shots = [["silver","川面の銀糸","14:39","視線を舟の高さまで下げる。空の青が濃いところほど、波の肩に散った白い点がよく見える。"],["quay","最後のひと舟","18:29","橋の下はもう藍色なのに、窓の明かりが届くたび、川の底まで温まるような気がする。"],["summer","石橋の上をゆく雲","11:18","雲の底に沿って、青灰色の短い筆跡を探してみよう。橋を越えていく白いふくらみの、ほんの少し下。"],["stardust","北の空に架かる川","22:00","丘に出ると街灯が足もとに沈み、薄い青と紫のもやが山並みの端から立ち上がる。"],["azurite","アズライト寮の双蛇","09:21","翼の下に二匹。杖に巻きついた金色の蛇が、木陰を抜ける風にゆらりと身をくねらせる。"],["chronos","クロノス寮の月","09:21","三日月を見つけたら、白い内側をもう一度。長い尾をしまって、猫が背を向けている。"],["dawn","朝霧の向こう","06:14","まだ灯りの残る家々の前で、船影が一つだけ霧の中から浮かび上がった。"],["footbridge","橋の陰","11:18","石のアーチの下では、暗がりが浅い水の色をいっそう明るく見せてくれる。"],["cloudsea","青にひと刷毛","15:06","雲の切れ目を抜けた先に、もうひとつ、白くて薄い雲が走っている。"],["towers","塔の向こう","16:55","高窓を照らす日差しの下で、雲の青い影が高い塔を追い越していく。"],["apricot","杏の夕暮れ","17:45","西日を受けた縁は金、下から見上げる腹は紫。屋根の上で二色が入り交じる。"],["depths","光の途切れるところ","22:00","星の川が黒く窪む場所がある。少し目を離すたびに、奥行きが変わって見える。"],["moon","月の海","01:27","縁の細い陰と、白い面に広がる浅い凹み。遠く離れた空にも、水の名前がある。"]];
const tiles = [["in","azurite",576,1152,"アズライト寮の双蛇","藍色の布に金色の翼と二匹の蛇。前庭に四本並ぶ小さな旗。"],["in","chronos",576,1152,"クロノス寮の月と猫","深緑の旗に白い三日月。輪郭をたどると一匹の猫が座っている。"],["in","reedlight",1024,1024,"水面の銀糸","日差しを細い切れ端にほどくための筆跡。光の色は水に映った街と空から。"],["in","billow",1024,1024,"積雲の襞","厚みのある雲に使う明暗のひだ。風が吹けば、雲と一緒に移動する。"],["in","abyss",1536,768,"深遠の星雲","青緑のかすみと菫色の塵。星の光点は天球の計算に任せた。"],["in","lunamaria",768,768,"月の海","月の白い地にうす墨を落とす。満ち欠けに合わせて見える場所も変わっていく。"],["in","caustic",768,768,"水底の光の網","水が揺れるたびにほどけては結び直される、浅瀬と橋の下の光。"],["in","mare",1024,1024,"絹雲のかすれ","屋根の上の青いところを、流れの速い刷毛でひとすじ。"],["lib","fountain",1280,2560,"水の大窓","水門の向こうに立つ白い塔。水と街の歴史を語る窓の案。"],["lib","armillary",1280,2560,"星を抱く翼","夜空を測る真鍮の輪を、左右から白い翼で支える。"],["lib","ember",1280,2560,"火から咲く薔薇","青い硝子の中に燃える茜の花。火のそばで見上げる窓に。"],["lib","baker",2048,2048,"蜂蜜パンの包み","麦の穂とパンの形を赤いインクで繰り返す。折り畳んでも、どこかに一つ残るように。"],["lib","greenhouse",1536,2048,"温室の本","庭園と水辺を繋ぐ一本の枝。深緑の革には、白い花がよく似合う。"],["lib","tides",1536,2048,"舟路の本","金の細い筋で街をつないだ群青の一冊。"],["lib","cinders",1536,2048,"火の本","円を描く金の線と赤い炎。煤けたような革を使う。"],["lib","astrolabe",1920,1920,"真鍮の星図盤","街と星をひとつの円に。天文器具の盤面を飾る意匠。"],["lib","erhne",2048,1536,"水門の仕組み","閘門の断面を囲む小さな挿絵。水路の授業で広げる図の案。"],["lib","eclipse",2048,1536,"月の観測図","屋根と塔の上、月の満ち欠けを古い金で追う。"],["lib","keel",2048,2048,"舟の塗り板","係留索のそばで擦れて覗く、木の地色と一つ前の青。"],["lib","embankment",2048,2048,"河岸の積み石","水面から少し上、ところどころに茶色の斑の残る灰色の石。"],["lib","verdigris",2048,2048,"魚鱗の銅葺き","鱗のように重なる薄い銅板。雨筋の両側から青錆が育つ。"],["lib","tarnish",2048,2048,"古い真鍮","指が届くところだけ明るく磨けた黄銅色。扉の取っ手や天文器具の胴に。"],["lib","moss",2048,2048,"水際の苔","かすかな銀色と緑の群れ。水を含みやすい石の隙間に。"],["lib","glassrain",2048,2048,"窓を伝う雨","硝子に残る雨の粒と、その間を流れ落ちた二本の跡。屈折の下絵に。"]];
const ranges = [[7,"41.69","11/4/1/8"],[12,"37.73","10/5/1/8"],[18,"36.75","10/4/2/8"],[28,"35.04","10/2/3/9"],[45,"23.67","6/1/6/11"],[68,"3.94","0/2/7/15"],[105,"1.48","0/0/2/22"],[160,"1.18","0/0/0/24"],[255,"1.18","0/0/0/24"],[390,"1.18","0/0/0/24"],[640,"1.18","0/0/0/24"]];
const byId = id => document.getElementById(id);
const select = byId('view'), split = byId('divider'), stage = split.parentElement;
function divide(p) {
    split.value = p;
    stage.style.setProperty('--edge', p + '%');
    split.setAttribute('aria-valuetext', byId('past').textContent.slice(2) + ' ' + p + '%、新版 ' + (100 - p) + '%');
    for (const [name, position] of [['past', 100], ['middle', 50], ['now', 0]])
        byId(name).setAttribute('aria-pressed', p === position);
}
function move(i) {
    const [id,title,time,caption] = shots[(i + shots.length) % shots.length];
    select.value = id;
    byId('today').src = 'after/' + id + '.webp';
    byId('yesterday').src = 'before/' + id + '.webp';
    byId('today').alt = '新版　' + title;
    const left = select.selectedIndex < 6 ? '前版 v042' : '筆致なし';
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
        const [use,file,w,h,title,detail] = tiles[Number(btn.dataset.tile)];
        const img = byId('piece');
        img.onerror = () => { img.onerror = null; img.src = btn.querySelector('img').src; };
        img.src = '../../../resources/air/' + (use === 'lib' ? 'library/' : '') + file + '.jpg';
        img.alt = title;
        byId('tileName').textContent = title;
        byId('tileInfo').textContent = detail;
        byId('dimensions').textContent = (use === 'lib' ? '意匠案　' : '本編収録　') + w + ' × ' + h + ' px';
        modal.showModal();
        modal.scrollTop = 0;
    };
}
modal.onclick = ev => { if (ev.target === modal) modal.close(); };
move(0);
divide(32);

function travel() {
    const index = +byId('distance').value;
    const [range, memory] = ranges[index];
    byId('reach').src = 'scale/' + (index + 4) + '.webp';
    byId('reach').alt = 'イグニス寮の旗から約' + range + 'メートル離れた景色';
    byId('range').textContent = '旗から ' + range + ' m';
    byId('memory').textContent = memory + ' MiB';
    byId('distance').setAttribute('aria-valuetext',range + ' メートル、' + memory + ' MiB');
}
byId('distance').addEventListener('input',travel);
travel();
