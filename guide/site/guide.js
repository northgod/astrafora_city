'use strict';
const $ = sel => document.querySelector(sel);
const $$ = sel => [...document.querySelectorAll(sel)];
const table = new Map(catalogue.map(([id,title,topic,version,sec,audio]) =>
  [id,{id,title,topic,version,sec,audio,film:sec!=null}]));
const pictures = [...table.values()];
const url = (p,small=false) => 'v001/' +
  (p.film?'films':small?'small':'plates')+'/'+p.id+(p.film&&!small?'.mp4':'.webp');
const pad = n => String(n).padStart(2,'0');
const duration = s => Math.floor(Math.round(s)/60)+':'+pad(Math.round(s)%60);
const kind = p => p.film?'映像':p.topic==='図版'?'図版':p.version==='設定画'?'設定画':'3D写真';
const desc = p => (p.audio?'音あり　':'')+kind(p)+'　'+p.topic+'　'+p.title+'　'+p.version;
const unique = arr => [...new Set(arr)];
let saved = new Set();
const bookmark = 'astrafora:guide:album:1';
function privateMode() { $('#storage').textContent='この環境では、しおりはページを閉じるまで有効です。'; }
try { saved = new Set(JSON.parse(localStorage.getItem(bookmark)||'[]')); } catch { privateMode(); }
function art(id,caption='',small=false) {
  const p=table.get(id);
  const fast=['w2','r0','r8','r19'].includes(id)&&!small;
  const contents = '<img loading="'+(fast?'eager':'lazy')+'" decoding="async" src="'+url(p,small||p.film)+'" alt="'+p.title+'">'+
    (p.film?'<span class="play">▶</span><span class="timer">'+(p.audio?'音あり　':'')+duration(p.sec)+'</span>':'')+
    (small&&saved.has(id)?'<span class="star">★</span>':'');
  return '<figure><button class="art '+(p.topic==='図版'?(small?'chart':'book'):'')+'" data-open="'+id+
    '" aria-label="'+p.title+(p.film?'を再生':'を拡大')+'">'+contents+'</button>'+
    (caption?'<figcaption><small>'+kind(p)+'</small>'+caption+'</figcaption>':'')+'</figure>';
}
for(const el of $$('[data-pic]')) el.innerHTML=art(el.dataset.pic,el.dataset.note);
for(const row of $$('[data-row]')) {
  const labels=row.dataset.labels.split('|');
  row.innerHTML=row.dataset.row.split(' ').map((id,i)=>art(id,labels[i])).join('');
}
for(const btn of $$('.watch')){
  const film=table.get(btn.dataset.open);
  btn.innerHTML+='<small>'+duration(film.sec)+(film.audio?'　音あり':'')+'</small>';
}
const cover=['w1','w0','w14','e1','e0','s63'];
let leaf=0;
for(const b of $$('[data-turn]')) b.onclick=()=>{
  leaf=(leaf+Number(b.dataset.turn)+cover.length)%cover.length;
  const item=table.get(cover[leaf]);
  $('#scene').src=url(item);
  $('#scene').alt=item.title;
  $('#caption').dataset.open=item.id;
  $('#caption').textContent=pad(leaf+1)+'　'+item.title+'　／　'+kind(item);
};
const menu=$('#menu');
menu.onclick=()=>menu.setAttribute('aria-expanded',menu.getAttribute('aria-expanded')!=='true');
document.addEventListener('click',e=>{
  if(!menu.contains(e.target)) menu.setAttribute('aria-expanded',false);
});
const nav=$$('#links a');
function progress(){
  $('#progress').style.transform='scaleX('+scrollY/Math.max(1,document.documentElement.scrollHeight-innerHeight)+')';
  const here=nav.filter(n=>$(n.hash).getBoundingClientRect().top<=100).pop();
  nav.forEach(n=>n.classList.toggle('active',n===here));
}
window.addEventListener('scroll',progress,{passive:true});
window.addEventListener('resize',progress);
progress();
if(location.protocol==='file:') $('#library').hidden=false;
function choose(group,fn) {
  const buttons=$$(group+' button');
  const set=i=>{
    buttons.forEach((b,n)=>b.setAttribute('aria-pressed',n===i));
    fn(i,buttons[i].textContent);
  };
  buttons.forEach((b,i)=>b.onclick=()=>set(i));
  set(0);
  return set;
}
function slide(selector,draw){
  const control=$(selector);
  control.oninput=()=>control.setAttribute('aria-valuetext',draw(Number(control.value)));
  control.oninput();
}
const trays=[6,18,36,36,31,19,5,0];
slide('#tray',n=>{
  const id='tray'+(n+2), time=table.get(id).title.split('　').pop();
  $('#trayView').innerHTML=art(id);
  return $('#trayText').textContent=time+'　'+(trays[n]===0?'一番窯は売り切れ':trays[n]+'個');
});
slide('#compare',n=>{
  $('.wipe').style.setProperty('--cut',n+'%');
  return '朝 '+n+'%、夕方 '+(100-n)+'%';
});
const east=$('#drift').textContent;
choose('#petal',n=>{
  $('#drift').textContent=n?'朝市運河で露店の裏をくぐり、南港から南川へ。東の閘門を出た仲間と、いつか南東でまたひとつの流れに戻ります。':east;
});
const rounds=choose('#roundTimes',(n,time)=>{
 const row=$('#nightWalk'), dusk=[1110,1230,1440,1605,1755,1815][n];
 const names=row.dataset.labels.split('|');
 row.dataset.row=[3,7,8].map(i=>'watch'+i+'t'+dusk).join(' ');
 row.innerHTML=row.dataset.row.split(' ').map((id,j)=>art(id,names[j]+'　'+time)).join('');
});
rounds(3);
const hours=pictures.filter(({id})=>id.startsWith('day0t'));
slide('#time',n=>{
  const p=hours[n];
  $('#canal').innerHTML=art(p.id);
  return $('#when').textContent=p.title.split('　').pop();
});
for(const b of $$('#times button')) b.onclick=()=>{
  $('#time').value=b.dataset.index;
  $('#time').oninput();
};
choose('#season',n=>{ $('#heavens').innerHTML=art('s74q'+n,table.get('s74q'+n).title); });

const ages=[
  ['川の残した丘','人が住みつく前から、川の水が届きにくい高みがありました。いちばん高いところに指を置いたまま、次の図へ。時計塔より古い、この街の中心です。'],
  ['紙を濡らさない場所','丘に学び舎と記録を守る場所ができます。雨が三日続いた朝、記録係がまっさきに確かめたのは、昨晩まで乾いていた紙の端だったかもしれません。'],
  ['舟と岸のあいだ','西の舟着き場と丘の間を、薪や食糧を担いだ人が往復します。やがて花屋になる角にも、舟をつなぐ縄が掛かっていたと考えられます。'],
  ['水の上を歩く','荷運びに使う流れを付け替え、石橋が架かります。古い岸を荷車が横切り、細い水の上には板が渡される。舟の行き先と、歩く人の行き先が入れ替わります。'],
  ['南の市、東の岸','朝市の敷石を磨くのは荷車の車輪。東の河岸の角を削るのは、重い荷物です。門をくぐる荷車と、川を下る舟が、街の違うところに跡をつけます。'],
  ['窓と窓のあいだ','北から引いた水が織工町に届きます。二階の窓から窓へ、布を干す場所が増えました。舟の上から見上げると、川に流れる色まで変わります。'],
  ['橋の向こうにも市が立つ','南門の内側で買い物を済ませても、橋を渡った先にはもう一つの市。丘の上の小さな仕事場から始まった街の暮らしは、とうとう市壁を越えました。']
];
const eras=$('#eras');
eras.innerHTML=ages.map((_,i)=>'<button>'+pad(i)+'　'+table.get('a'+i).title+'</button>').join('');
const stage=choose('#eras',i=>{
  $('#chart').innerHTML=art('a'+i);
  $('#eraNumber').textContent='図 '+pad(i)+'　／　復元案';
  $('#eraTitle').textContent=ages[i][0];
  $('#eraCopy').textContent=ages[i][1];
  $('#before').disabled=!i;
  $('#after').disabled=i===ages.length-1;
  $('#before').onclick=()=>{if(i)stage(i-1);};
  $('#after').onclick=()=>{if(i<ages.length-1)stage(i+1);};
});
stage(3);

// Survey coordinates in metres. A single linear projection keeps north up.
const project=([e,n])=>[Math.round((e+730)*.625),Math.round((-n-365)*.625)];
const xy=key=>project(plan.points[key].slice(1));
const walkNames=['ignis','azurite','chronos'];
const notes=[
 ['石段 → 花屋の角 → パン屋 → 石橋 → 噴水広場','パン屋で二十四秒立ち寄ると、出発から七分二秒で石橋のほぼ中央。噴水まで約五十九メートル。ここで手を振れば、ユスティナに届きます。正門までは寄り道込みで十五分五秒。'],
 ['製本工房 → 小庭園 → 北岸の遊歩道 → 噴水広場','ユスティナは七分で水盤の東へ。橋の上に二人が見えてから、声が届くところまで待ちましょう。到着まで五十六秒。ここから三人で正門まで、あと四百七十二メートルです。'],
 ['魔法器工房 → 共同作業場 → 工房通りとの辻','荷揚げ場近くの寮を出て、工房の朝の支度を横目に西へ。この道は噴水の北を通るので、ほかの二寮と道が重なるのは学園坂の手前、工房通りとの辻です。']
];
const stops=[
 ['gate','学園正門',0,-14],['slopeMid','学園坂',56,1],['cross','工房通りの辻',-75,0],
 ['chronos','クロノス寮',0,-26],['azurite','アズライト寮',-46,-59],
 ['fountain','噴水広場',-62,-5],['ignis','イグニス寮',0,-22],
 ['bridgeS','石橋',40,0],['bakery','蜂蜜パンの店',30,46],['park','小庭園',0,22],['workshop','魔法器工房',-26,-87]
];
function poly(coords,stroke,w,extra=''){
  return '<polyline points="'+coords.join(' ')+'" stroke="'+stroke+'" stroke-width="'+w+'" stroke-linecap="round" stroke-linejoin="round" fill="none" '+extra+'/>';
}
function drawMap(which){
 let svg='<rect width="810" height="496" fill="#ede8d5"/><path d="M-10 255 Q190 260 208 140 T420 90 Q485 163 850 178 V-5 H-5Z" fill="#ced9ba"/>';
 // Faint hatching marks the hill. Only routes from the survey are drawn as roads.
 svg+='<defs><pattern id="shading" patternUnits="userSpaceOnUse" width="7" height="7"><path d="M-2 2L2 -2M0 7L7 0M5 9L9 5" stroke="#728d681c" stroke-width="1.6"/></pattern></defs>';
 svg+='<path d="M-10 255 Q190 260 208 140 T420 90 Q485 163 850 178 V-5 H-5Z" fill="url(#shading)"/>';
 for(const dy of [12,24,37])svg+='<path d="M-10 255 Q190 260 208 140 T420 90 Q485 163 850 178" transform="translate(0 '+dy+')" fill="none" stroke="#aa9d712e"/>';
 svg+='<text x="118" y="99" font-size="22" fill="#677856" letter-spacing="6">学園の丘</text>';
 svg+='<g stroke="#738366" fill="none" stroke-width="1.6" transform="translate(160 48)"><path d="M-44 25h88M-40 25V8l12-10 12 10v17M-16 25V2L-9-8l9 10 9-10 7 10v23M-6 25V14Q0 3 6 14V25M16 25V8l12-10 12 10v17M-26-1v-12l4-14 4 14V3M18 3v-16l4-14 4 14v12M0 2v-24M-5-18H5M-31 10v10M-25 10v10M25 10v10M31 10v10"/></g>';
 for(const coords of plan.roads) svg+=poly(coords.map(project),'#fffaf0',8);
 for(const [width,coords] of plan.water) svg+=poly(coords.map(project),'#6ba5a9',width*.625);
 const lines=walkNames.map(name=>plan.paths[name].map(xy));
 for(const line of lines) svg+=poly(line,'#fffae8',12)+poly(line,'#a89878',2.5,'stroke-dasharray="5 6"');
 const tint=['#af432d','#205b96','#356845'][which];
 svg+=poly(lines[which],tint,5.5);
 for(const [key,title,dx,dy] of stops) {
  const [x,y]=xy(key),selected=plan.paths[walkNames[which]].includes(key);
  const fill=selected?tint:'#756d55';
  if(Math.abs(dy)>30) svg+=poly([[x,y],[x+dx,y+dy]],fill,1.5);
  svg+='<circle cx="'+x+'" cy="'+y+'" r="'+(selected?7:5)+'" fill="'+fill+'" stroke="#fff8e7" stroke-width="2.5"/>';
  svg+='<text x="'+(x+dx)+'" y="'+(y+dy+6)+'" fill="'+(selected?tint:'#243e3b')+'" text-anchor="middle" font-size="18" font-weight="700" paint-order="stroke" stroke="#f6f0d9" stroke-width="5">'+title+'</text>';
 }
 svg+='<g fill="#274644" text-anchor="middle" font-family="Georgia" font-size="17"><text x="746" y="46">N</text><path d="M746 54l-11 42 11-10 11 10Z"/><path d="M746 61v24l8 7Z" fill="#efe6cd"/><text x="698" y="466">200 m</text><path d="M635 439v6h125v-6" stroke="#274644" stroke-width="2" fill="none"/></g>';
 $('#routes').innerHTML=svg;
}
choose('#paths',i=>{
 const path=plan.paths[walkNames[i]].map(key=>plan.points[key].slice(1));
 const d=path.reduce((sum,a,k)=>k?sum+Math.hypot(...a.map((v,j)=>v-path[k-1][j])):0,0);
 const seconds=Math.round(d/1.1);
 $('#distance').textContent=Math.round(d).toLocaleString('ja-JP')+' m　／　'+Math.floor(seconds/60)+'分'+pad(seconds%60)+'秒';
 $('#steps').textContent=notes[i][0]; $('#meeting').textContent=notes[i][1];
 $('#dormView').dataset.open=['w2','w21','w22'][i];
 drawMap(i);
 const frame=$('.mapframe');
 frame.scrollLeft=(frame.scrollWidth-frame.clientWidth)*[0,.55,1][i];
});

// The index and the reader share one immutable set of asset IDs.
const topic=$('#place'), query=$('#query');
for(const name of ['寮','通り','水辺','空','学園','眺望','図版']) topic.add(new Option(name,name));
const movieTopic={寮:[25,26,34],通り:[1,2,3,4,8,9,10,11,12,13,14,20,21,22,23,24,31,32,33,35,36,39,40,41,42,45,50,51],水辺:[0,5,6,7,18,19,20,21,29,47,49],空:[15,16,17,18,27,28,29,30,37,38,43,44,46,48],学園:[15,38],眺望:[15,27,48]};
const tags={
  f19:'橋 反響 石橋', f20:'白猫喫茶 橋 残響', f21:'通学路 石橋 反響', f22:'白猫喫茶 食器', f35:'白猫喫茶 扉 音響',
  f25:'イグニス寮 食堂', f26:'イグニス寮 出発', f34:'イグニス寮 訓練場 鏡', f41:'蜂蜜パン 窯',f42:'パン屋 朝',
  w2:'寮',w30:'アルヴィナの故郷',step:'復興 北岸 庭園 製本屋',facade:'木組み 建築 製本屋',forest:'故郷',south:'ベルガ洞鉱',city:'地図 全市図 通学路'
};
const normalize=s=>s.normalize('NFKC').toLowerCase().trim();
let filter=0, found=[], shown=0;
const pageSize=18;
function search(){
 const terms=normalize(query.value).split(/\s+/);
 found=pictures.filter(p=>{
  if(![true,kind(p)==='設定画',kind(p)==='3D写真',kind(p)==='図版',p.film,p.audio,saved.has(p.id)][filter]) return false;
  if(topic.value && p.topic!==topic.value && !(p.film&&movieTopic[topic.value]?.includes(+p.id.slice(1))))return false;
  const aliases=[tags[p.id]||'',/^r\d/.test(p.id)?'イグニス寮':'',p.version==='v030'?'パン屋 蜂蜜パン':'',p.topic==='図版'?'地図 復元案':''];
  const label=normalize([desc(p),...aliases].join(' '));
  return terms.every(term=>label.includes(term));
 });
 $('#results').replaceChildren();
 shown=0;
 more();
}
function more(){
 const end=Math.min(shown+pageSize,found.length);
 $('#results').insertAdjacentHTML('beforeend',found.slice(shown,end).map(p=>art(p.id,p.title,true)).join(''));
 shown=end;
 $('#count').textContent=found.length?found.length+'点中 '+shown+'点を表示':filter===6&&!saved.size?'作品を開いて「☆ しおり」を押してください。':'該当する景色がありません。';
 $('#more').hidden=shown>=found.length;
}
const selectFilter=choose('#filters',n=>{filter=n;search();});
query.oninput=topic.onchange=search;
function reset(n=0){topic.value='';query.value='';selectFilter(n);}
$('#reset').onclick=()=>reset();
$('#faves').onclick=()=>reset(6);
$('#more').onclick=more;
const viewer=$('#viewer'), screenBox=$('#screen');
let roll=[], cursor=0;
const sets=[cover,['w2','w21','w22'],hours.map(p=>p.id),ages.map((_,i)=>'a'+i),trays.map((_,i)=>'tray'+(i+2)),[0,1,2,3].map(i=>'s74q'+i),['e1','e0']];
function openWork(btn){
 const id=btn.dataset.open;
 const group=sets.find(s=>s.includes(id));
 if(btn.closest('#results')) roll=found.map(p=>p.id);
 else if(group) roll=group;
 else if(btn.closest('[data-row]')) roll=btn.closest('[data-row]').dataset.row.split(' ');
 else if(table.get(id).topic==='図版') roll=pictures.filter(p=>p.topic==='図版').map(p=>p.id);
 else roll=unique($$('main [data-open]').filter(b=>!b.closest('#album')).map(b=>b.dataset.open));
 cursor=roll.indexOf(id);
 if(cursor<0) {roll=[id];cursor=0;}
 viewer.showModal();
 $('#close').focus({preventScroll:true});
 show();
}
function blank(){
 const movie=$('#screen video');
 if(movie){movie.pause(); movie.removeAttribute('src'); movie.load();}
 screenBox.replaceChildren();
}
function star(){
 const yes=saved.has(roll[cursor]);
 $('#mark').textContent=yes?'★ しおり済':'☆ しおり';
 $('#mark').setAttribute('aria-pressed',yes);
}
function show(){
 blank();
 const p=table.get(roll[cursor]);
 const work=document.createElement(p.film?'video':'img');
 if(p.film){
  work.controls=true; work.playsInline=true; work.poster=url(p,true);
  work.setAttribute('aria-label',p.title);
 }else work.alt=p.title;
 work.src=url(p);
 screenBox.append(work);
 if(p.film) work.play().catch(()=>{});
 $('#mediaTitle').textContent=p.title;
 $('#credit').textContent=[kind(p),p.film?duration(p.sec):p.topic,p.film?(p.audio?'音あり':'音なし'):'',p.version===kind(p)?'':p.version].filter(Boolean).join('　／　');
 $('#mediaNum').textContent=(cursor+1)+' / '+roll.length;
 $('#larger').href=url(p);
 $('#next').disabled=$('#prev').disabled=roll.length<2;
 star();
}
function step(dir){cursor=(cursor+dir+roll.length)%roll.length;show();}
$('#mark').onclick=()=>{
 const id=roll[cursor];
 if(saved.has(id))saved.delete(id);else saved.add(id);
 try{localStorage.setItem(bookmark,JSON.stringify([...saved]));}catch{privateMode();}
 star();
 for(const btn of $$('#results [data-open]')){
  if(btn.dataset.open!==id)continue;
  btn.querySelector('.star')?.remove();
  if(saved.has(id))btn.insertAdjacentHTML('beforeend','<span class="star">★</span>');
 }
};
$('#close').onclick=()=>viewer.close();
viewer.onclose=()=>{blank();if(filter===6)search();};
$('#next').onclick=()=>step(1);
$('#prev').onclick=()=>step(-1);
viewer.onclick=e=>{
 if(e.target!==viewer)return;
 const r=viewer.getBoundingClientRect();
 if(e.clientX<r.left||e.clientX>r.right||e.clientY<r.top||e.clientY>r.bottom)viewer.close();
};
document.addEventListener('click',e=>{
 const btn=e.target.closest('[data-open]');
 if(btn)openWork(btn);
});
document.addEventListener('keydown',e=>{
 if(e.key==='Escape')menu.setAttribute('aria-expanded','false');
 if(!viewer.open || e.target.tagName==='VIDEO' || e.altKey||e.ctrlKey||e.metaKey)return;
 if(e.key==='ArrowRight')step(1);
 if(e.key==='ArrowLeft')step(-1);
});
