const shots = [["orbit","星の計器店","昼","空を映した窓に、金の線がひとすじ。下の台で光る天球儀と、よく似た曲がり方をしている。"],
    ["luminous","星を抱く翼","夕方","さっきと同じ窓に灯りが入った。青いガラスの底から星の輪が浮かび、翼が左右にひらく。"],
    ["ember","火から咲く薔薇","鍛冶場","鉄を打つ音がしなくなっても、通りを曲がると、まだ火が見える。二階の窓に咲いた薔薇だった。"],
    ["water","水の大窓","商工会","橋と噴水、その向こうにもう一つの街。水運を支える人たちは、窓にどんな景色を選んだのだろう。"],
    ["stitch","白い糸","降る前","通りが映るガラスの向こう、上のほうに小さな白い縁飾りが掛かっている。突き出した房を数えていたら、雨が来た。"],
    ["shower","雨粒の向こう","雨の中","丸い雨粒が、向かいの窓の色を拾う。白い糸の手前を、水の線がもう一本伝っていく。"],
    ["quiet","雨上がりの喫茶店","雨のあと","糸と水を見分けるには、少し待てばいい。窓を濡らした粒が、ひとつずつ光を手放す。"],
    ["milk","薄荷色の壁","白猫喫茶","カーテンの脇の小さな壁。朝の光を斜めに受けると、こてを返した手つきまで見えてくる。"],
    ["salt","窓台の角","鍛冶場","塗りの古い壁では、窓の角から細い割れ目を探してみよう。木の枠の下には雨が伝った色も残っている。"],
    ["minerals","花の下","運河","窓辺の花が人目を集めている間に、水はその下へ。青い壁に残った跡を、下の石まで目で追ってみる。"],
    ["patch","蜂蜜色の上塗り","パン屋","窓枠と柱のあいだには、ほんの少し色の明るいところがある。ついこのあいだ、誰かが塗り直したのかもしれない。"],
    ["stack","煉瓦の肩","煙突","パン屋の窓からまっすぐ上へ。笠石の陰に煤がたまり、煉瓦を一段下るごとに赤土の色が戻る。"],
    ["scales","魚のうろこ","銅葺き","運河の家が水の色をしているのは、壁だけではなかった。小さなうろこを重ねた銅の屋根が、川風に洗われている。"],
    ["berth","舟を待つ板","繋ぎ場","木の色と青緑が、板の長さに沿って交互にのぞく。舟をつなぐ柱といっしょに、長いあいだ水のそばにあった板だ。"],
    ["ledge","水際の石","運河","石積みの下のほうは暗い緑。水際に目を近づけると、石そのものの斑と、その上にのる苔が別々に見えてくる。"],
    ["honey","蜂蜜パンの店","蜜の瓶","丸い瓶をぐるっと巻いた花と麦。奥へ並ぶ瓶にも同じ印が見えた。ひとつ持ち帰ったら、朝の卓に店がついてきそうだ。"],
    ["bindings","製本屋の平積み","三冊の本","温室、舟路、炉の火。隣り合う表紙をたどるだけで、三つの行き先が決まってしまった。"],
    ["papers","水門の仕組み","商工会","六枚の紙にまたがって、運河の水門が描かれている。流れの向きをたどる指が、赤い封の手前で止まる。"],
    ["brass","輪をくぐる光","計器店","手前の真鍮は飴色で、奥の輪にはかすかに曇りがある。同じ光が、輪のあいだを通るたび色を変える。"],
    ["gold","月の巡り","飾り台","真鍮の輪の下まで目を下ろすと、小さな星図盤と月の絵。窓から台の足もとまで、ここには星が並んでいる。"],
    ["lane","見上げた帰り道","通学路","歩き出すと、店先の細かな絵は遠のき、窓明かりの中に溶けていった。帰り道の目印が一つ増えた。"]];
const tiles = [["寮旗","standard",576,1152,"../ignis_v042/patterns/standard.webp","../../../resources/ignis/standard.jpg",0,"イグニス寮"],
    ["緋の掛け布","hearth",800,1440,"../ignis_v042/patterns/hearth.webp","../../../resources/ignis/hearth.jpg",0,"イグニス寮"],
    ["四人の絨毯","rug",1024,1024,"../ignis_v042/patterns/rug.webp","../../../resources/ignis/rug.jpg",0,"イグニス寮"],
    ["盤の下の花","chessrug",768,768,"../ignis_v042/patterns/chessrug.webp","../../../resources/ignis/chessrug.jpg",0,"イグニス寮"],
    ["革装の第三巻","volume",504,672,"../ignis_v042/patterns/volume.webp","../../../resources/ignis/volume.jpg",3,"イグニス寮"],
    ["植物図譜","folio",432,576,"../ignis_v042/patterns/folio.webp","../../../resources/ignis/folio.jpg",3,"イグニス寮"],
    ["寮の帳面","logbook",504,672,"../ignis_v042/patterns/logbook.webp","../../../resources/ignis/logbook.jpg",3,"イグニス寮"],
    ["四枚の知らせ","notice",864,1200,"../ignis_v042/patterns/notice.webp","../../../resources/ignis/notice.jpg",3,"イグニス寮"],
    ["書きつけ","sketch",512,704,"../ignis_v042/patterns/sketch.webp","../../../resources/ignis/sketch.jpg",3,"イグニス寮"],
    ["星の扉","door",512,1024,"../ignis_v042/patterns/door.webp","../../../resources/ignis/door.jpg",1,"イグニス寮"],
    ["樫","oak",896,896,"../ignis_v042/patterns/oak.webp","../../../resources/ignis/oak.jpg",1,"イグニス寮"],
    ["胡桃","walnut",768,768,"../ignis_v042/patterns/walnut.webp","../../../resources/ignis/walnut.jpg",1,"イグニス寮"],
    ["漆喰","lime",768,768,"../ignis_v042/patterns/lime.webp","../../../resources/ignis/lime.jpg",1,"イグニス寮"],
    ["緞子","damask",768,768,"../ignis_v042/patterns/damask.webp","../../../resources/ignis/damask.jpg",0,"イグニス寮"],
    ["毛織り","wool",512,512,"../ignis_v042/patterns/wool.webp","../../../resources/ignis/wool.jpg",0,"イグニス寮"],
    ["床板","boards",1152,1152,"../ignis_v042/patterns/boards.webp","../../../resources/ignis/boards.jpg",1,"イグニス寮"],
    ["石灰岩","limestone",704,704,"../ignis_v042/patterns/limestone.webp","../../../resources/ignis/limestone.jpg",1,"イグニス寮"],
    ["なめし革","hide",512,512,"../ignis_v042/patterns/hide.webp","../../../resources/ignis/hide.jpg",1,"イグニス寮"],
    ["煉瓦","brick",768,768,"../ignis_v042/patterns/brick.webp","../../../resources/ignis/brick.jpg",1,"イグニス寮"],
    ["屋根瓦","roof",768,768,"../ignis_v042/patterns/roof.webp","../../../resources/ignis/roof.jpg",1,"イグニス寮"],
    ["玄関の金獅子","relief",864,864,"../ignis_v042/patterns/relief.webp","../../../resources/ignis/relief.jpg",0,"イグニス寮"],
    ["露台の横断幕","balcony",640,640,"../ignis_v042/patterns/balcony.webp","../../../resources/ignis/balcony.jpg",0,"イグニス寮"],
    ["アズライト寮の双蛇","azurite",576,1152,"../air_v043/patterns/azurite.webp","../../../resources/air/azurite.jpg",0,"三寮の前庭"],
    ["クロノス寮の月と猫","chronos",576,1152,"../air_v043/patterns/chronos.webp","../../../resources/air/chronos.jpg",0,"三寮の前庭"],
    ["水面の銀糸","reedlight",1024,1024,"../air_v043/patterns/reedlight.webp","../../../resources/air/reedlight.jpg",4,"運河と空"],
    ["積雲の襞","billow",1024,1024,"../air_v043/patterns/billow.webp","../../../resources/air/billow.jpg",4,"運河と空"],
    ["深遠の星雲","abyss",1536,768,"../air_v043/patterns/abyss.webp","../../../resources/air/abyss.jpg",4,"運河と空"],
    ["月の海","lunamaria",768,768,"../air_v043/patterns/lunamaria.webp","../../../resources/air/lunamaria.jpg",4,"運河と空"],
    ["水底の光の網","caustic",768,768,"../air_v043/patterns/caustic.webp","../../../resources/air/caustic.jpg",4,"運河と空"],
    ["絹雲のかすれ","mare",1024,1024,"../air_v043/patterns/mare.webp","../../../resources/air/mare.jpg",4,"運河と空"],
    ["扉の木目と剥がれ","oakskin",640,1280,"../market_v044/patterns/oakskin.webp","../../../resources/market/oakskin.jpg",1,"商店街"],
    ["石灰岩の結晶と小さな孔","sett",1024,1024,"../market_v044/patterns/sett.webp","../../../resources/market/sett.jpg",1,"商店街"],
    ["銅の腐食と雨筋","coppersalt",512,1024,"../market_v044/patterns/coppersalt.webp","../../../resources/market/coppersalt.jpg",2,"商店街"],
    ["目地の砂と苔","grit",768,768,"../market_v044/patterns/grit.webp","../../../resources/market/grit.jpg",2,"商店街"],
    ["靴先の擦れ","abrasion",1024,512,"../market_v044/patterns/abrasion.webp","../../../resources/market/abrasion.jpg",2,"商店街"],
    ["水が跳ねた跡","runnel",768,1024,"../market_v044/patterns/runnel.webp","../../../resources/market/runnel.jpg",2,"商店街"],
    ["こて跡の重なる漆喰","trowel",1024,1024,"patterns/trowel.webp","../../../resources/guild/trowel.jpg",1,"外壁のこて跡"],
    ["窯で焼いた瓦の粒","clayface",768,768,"patterns/clayface.webp","../../../resources/guild/clayface.jpg",1,"瓦の鉱物と明暗"],
    ["窓にとどまる粒","drizzle",768,1024,"patterns/drizzle.webp","../../../resources/guild/drizzle.jpg",2,"ガラスの水滴"],
    ["雨粒の通り道","glassrain",768,768,"patterns/glassrain.webp","../../../resources/guild/glassrain.jpg",2,"雨筋の光"],
    ["窓下の雨垂れ","sillwash",640,960,"patterns/sillwash.webp","../../../resources/guild/sillwash.jpg",2,"窓台の下"],
    ["上塗りの端","repairs",896,672,"patterns/repairs.webp","../../../resources/guild/repairs.jpg",2,"下地を覆う漆喰"],
    ["枝分かれするひび","fissure",768,1024,"patterns/fissure.webp","../../../resources/guild/fissure.jpg",2,"窓角のひび"],
    ["煙突の煤","hearthsmoke",576,768,"patterns/hearthsmoke.webp","../../../resources/guild/hearthsmoke.jpg",2,"煙突の煉瓦"],
    ["鈴蘭と鳥のボビンレース","lacework",1024,512,"patterns/lacework.webp","../../../resources/guild/lacework.jpg",0,"白猫喫茶の二階"],
    ["水際の苔","moss",640,640,"patterns/moss.webp","../../../resources/guild/moss.jpg",2,"石の際"],
    ["桟橋の塗り板","keel",640,640,"patterns/keel.webp","../../../resources/guild/keel.jpg",1,"運河の桟橋"],
    ["河岸の積み石","embankment",768,768,"patterns/embankment.webp","../../../resources/guild/embankment.jpg",1,"運河の家の基礎"],
    ["緑青の魚鱗葺き","verdigris",768,768,"patterns/verdigris.webp","../../../resources/guild/verdigris.jpg",1,"運河の家の屋根"],
    ["くすんだ真鍮","tarnish",512,512,"patterns/tarnish.webp","../../../resources/guild/tarnish.jpg",2,"店先の真鍮"],
    ["蜜の瓶の包み","baker",640,640,"patterns/baker.webp","../../../resources/guild/baker.jpg",3,"パン屋の瓶"],
    ["水の大窓","fountain",640,1280,"patterns/fountain.webp","../../../resources/guild/fountain.jpg",4,"商工会"],
    ["火から咲く薔薇","ember",640,1280,"patterns/ember.webp","../../../resources/guild/ember.jpg",4,"鍛冶場"],
    ["星を抱く翼","armillary",640,1280,"patterns/armillary.webp","../../../resources/guild/armillary.jpg",4,"星の計器店"],
    ["温室の本","greenhouse",480,640,"patterns/greenhouse.webp","../../../resources/guild/greenhouse.jpg",3,"製本屋"],
    ["舟路の本","tides",480,640,"patterns/tides.webp","../../../resources/guild/tides.jpg",3,"製本屋"],
    ["火の本","cinders",480,640,"patterns/cinders.webp","../../../resources/guild/cinders.jpg",3,"製本屋"],
    ["水門の仕組み","erhne",768,576,"patterns/erhne.webp","../../../resources/guild/erhne.jpg",3,"商工会の掲示板"],
    ["月の観測図","eclipse",768,576,"patterns/eclipse.webp","../../../resources/guild/eclipse.jpg",3,"星の計器店の台"],
    ["星図盤","astrolabe",640,640,"patterns/astrolabe.webp","../../../resources/guild/astrolabe.jpg",3,"星の計器店の台"],
    ["青花の受け皿","willowware",1536,1536,"patterns/willowware.webp","../../../resources/guild/samples/willowware.jpg",5,"次の舞台へ"],
    ["小鳥の暖炉タイル","nighttiles",1536,1536,"patterns/nighttiles.webp","../../../resources/guild/samples/nighttiles.jpg",5,"次の舞台へ"],
    ["籐の網代","reedseat",1280,1280,"patterns/reedseat.webp","../../../resources/guild/samples/reedseat.jpg",5,"次の舞台へ"],
    ["茜色の刺繍","cinna",1280,1280,"patterns/cinna.webp","../../../resources/guild/samples/cinna.jpg",5,"次の舞台へ"],
    ["草花の版木壁紙","hallpaper",1536,1536,"patterns/hallpaper.webp","../../../resources/guild/samples/hallpaper.jpg",5,"次の舞台へ"],
    ["翼果の象嵌","marquetry",1536,768,"patterns/marquetry.webp","../../../resources/guild/samples/marquetry.jpg",5,"次の舞台へ"],
    ["天井の花飾り","rosework",1536,1536,"patterns/rosework.webp","../../../resources/guild/samples/rosework.jpg",5,"次の舞台へ"],
    ["羽根の透かし紙","ragpaper",1536,1152,"patterns/ragpaper.webp","../../../resources/guild/samples/ragpaper.jpg",5,"次の舞台へ"],
    ["釣鐘草と蔦","cutwillow",1152,1536,"patterns/cutwillow.webp","../../../resources/guild/samples/cutwillow.jpg",5,"次の舞台へ"],
    ["川岸の細草","bankgrass",1536,768,"patterns/bankgrass.webp","../../../resources/guild/samples/bankgrass.jpg",5,"次の舞台へ"],
    ["梟の羽根","feather",1536,768,"patterns/feather.webp","../../../resources/guild/samples/feather.jpg",5,"次の舞台へ"],
    ["鍵と鈴の封蝋","waxpress",1280,1280,"patterns/waxpress.webp","../../../resources/guild/samples/waxpress.jpg",5,"次の舞台へ"]];
const studies = [["磁器の縁","白い部分は釉薬の光を残し、青い花は焼き付けた絵に。糸底や飲み口の厚みは形で作る。"],
    ["繰り返す陶板","一枚の四隅が次の一枚と出会う。暖炉の熱で目地が煤けても、釉薬の表面は拭き取れる。"],
    ["籐の座面","編み目の奥に暗がりを通す。椅子の脚や縁を支える太い籐は立体で、細い交差を絵に任せる。"],
    ["針の一目","糸を拾う光の向きで、模様が浮いたり沈んだりする。肘の当たるところを部分的に薄くできる。"],
    ["版の継ぎ目","花の間隔を変えると、同じ部屋も広く、あるいは小ぢんまりと見える。角の柄合わせは採寸して決める。"],
    ["引き出しの象嵌","木目を横へ流し、翼果の形を別の樹種で埋める。留め金や取っ手のため、まわりに余白を残した。"],
    ["天井の花飾り","白いところほど高い。灯りを左右へ動かすと、彫りの縁で明暗が反転する。横から見える張り出しは別の形が要る。"],
    ["光に透かす紙","羽根の透かしを隅へ寄せて、文字を後から組めるようにした。紙面には本文も人名もまだない。"],
    ["窓に垂れる蔦","暗い背景から葉先を拾い出す試し絵。寄った場面では手前の茎を別に作り、根元を固定して風を通す。"],
    ["水辺の穂","空の抜ける隙間を細く取った。河岸に沿って重ねるときは、同じ穂が等間隔に並ばないようにする。"],
    ["羽根ペンの斑","一本の羽根を支える軸と、光に透ける細い羽枝。先に色を決めてから、使い込んだ先端の形を選ぶ。"],
    ["封蝋のくぼみ","鍵と鈴の試し彫り。赤い蝋に落ちる陰が、灯りの向きで入れ替わる。正式な紋章は未設定。"]];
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
modal.onclick = ev => { if (ev.target === modal) modal.close(); };
move(0);
divide(32);

const sky = document.querySelectorAll('[data-rain]');
function rain(key) {
    const [,title,time,text] = shots.find(entry => entry[0] === key);
    byId('reach').src = 'after/' + key + '.webp';
    byId('reach').alt = '白猫喫茶の窓　' + time;
    byId('sky').textContent = title;
    byId('damp').textContent = text;
    for (const btn of sky) btn.setAttribute('aria-pressed', btn.dataset.rain === key);
}
for (const btn of sky) btn.onclick = () => rain(btn.dataset.rain);
rain('stitch');

let category=-1;
function openTile(i) {
    const [title,id,w,h,thumb,src,group,place] = tiles[i];
    const img=byId('piece');
    img.src=src;
    img.alt=title;
    byId('tileName').textContent=title;
    byId('dimensions').textContent=(i>=60?'工房の見本　':'本編収録　')+w+' × '+h+' px';
    byId('tileInfo').textContent=i>=60?studies[i-60][1]:place;
    modal.showModal();
    modal.scrollTop=0;
}
const cards=tiles.map(([title,id,w,h,thumb,src,group,place],i)=>{
    const btn=document.createElement('button'),img=new Image();
    btn.className='swatch';btn.dataset.tile=i;btn.setAttribute('aria-haspopup','dialog');
    img.alt='';img.loading='lazy';img.src=thumb;
    const label=document.createElement('b'),num=document.createElement('i');
    num.textContent=String(i+1).padStart(2,'0');
    label.append(num,title);btn.append(img,label);
    btn.onclick=()=>openTile(i);
    byId('catalog').append(btn);
    return btn;
});
const groups=document.querySelectorAll('[data-group]');
function display(){
    const query=byId('query').value.trim().toLowerCase();
    let shown=0;
    cards.forEach((button,i)=>{
        const [name,id,w,h,img,src,group,place]=tiles[i];
        button.hidden=(category>=0&&category!==group)||!(name+id+place).toLowerCase().includes(query);
        if(!button.hidden)shown++;
    });
    byId('total').textContent=shown+' / '+tiles.length+' 枚';
    byId('empty').hidden=shown>0;
    for(const btn of groups)btn.setAttribute('aria-pressed',Number(btn.dataset.group)===category);
}
for(const btn of groups)btn.onclick=()=>{category=Number(btn.dataset.group);display()};
byId('query').oninput=display;
display();
const drawer=byId('sample'),lamp=byId('azimuth');
function shine(x){
    lamp.value=x;
    lamp.setAttribute('aria-valuetext',x===50?'中央':x<50?'左側 '+(50-x)*2+'%':'右側 '+(x-50)*2+'%');
    for(const light of byId('cast').querySelectorAll('feDistantLight'))
        light.setAttribute('azimuth',168-1.56*x);
    byId('falloff').style.background='radial-gradient(ellipse 86% 115% at '+x+'% 25%,#ffe7a720 6%,#5022473d 52%,#0d152dc9)';
}
function preview(){
    const i=Number(drawer.value);
    const [title,id,w,h,thumb,src]=tiles[i],relief=id==='waxpress'||id==='rosework';
    byId('specTitle').textContent=studies[i-60][0];
    byId('specText').textContent=studies[i-60][1];
    byId('model').style.display=relief?'block':'none';
    byId('swatch').hidden=byId('falloff').hidden=relief;
    if(relief){
        byId('casting').setAttribute('href',thumb);
        byId('cast').querySelector('feDiffuseLighting').setAttribute('lighting-color',i===71?'#dc513c':'#fce4ba');
    }else{
        const sw=byId('swatch'),repeat=[61,62,63,64].includes(i);
        sw.style.backgroundImage='url("'+src+'")';
        sw.style.backgroundSize=repeat?(i===61?'33.333%':'65%'):'contain';
        sw.style.backgroundRepeat=repeat?'repeat':'no-repeat';
        sw.style.mixBlendMode=(i===68||i===69)?'screen':'normal';
    }
    shine(+lamp.value);
}
drawer.onchange=preview;
lamp.oninput=()=>shine(+lamp.value);
byId('left').onclick=()=>shine(0);
byId('neutral').onclick=()=>shine(50);
byId('right').onclick=()=>shine(100);
byId('original').onclick=()=>openTile(+drawer.value);
preview();
