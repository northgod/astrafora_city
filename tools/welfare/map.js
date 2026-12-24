'use strict';
const $=id=>document.getElementById(id);
const {names,chart,cases,years}=window.WELFARE;
// Same order and motifs as Welfare::facade and Care::crest. A facility's
// name, district and selection state never change its identifying mark.
const emblems=[
 {title:'診療所',color:'#17638d',name:'導きの星',paths:[
  ['#fff9e2','M0-8.7 1.3-3.1 3.9-4.5 2.7-1.5 6.4 0 2.7 1.2 3.9 4.2 1.3 2.8 0 7 -1.3 2.8 -3.9 4.2 -2.7 1.2 -6.4 0 -2.7-1.5 -3.9-4.5 -1.3-3.1Z'],
  ['#f6d48d','M-1 8Q-12 4-7-5Q-7 4-1 8M1 8Q12 4 7-5Q7 4 1 8']]},
 {title:'消防詰所',color:'#b34832',name:'鐘',paths:[
  ['#ffdfa0','M-7.5 4.7V3.5C-4 1.8-7-5.5-1.3-6.5V-8H1.3V-6.5C7-5.5 4 1.8 7.5 3.5V4.7ZM-2.1 5.8A2.1 2.1 0 0 0 2.1 5.8Z']]},
 {title:'孤児園',color:'#247153',name:'糸星',paths:[
  ['#fff9e2','M-7.4-7.8 -1-3H-7ZM7.4-7.8 1-3H7Z'],
  ['#ffdb81','M-7.3-2.5 -5.3-2.5 0 5.8 5.3-2.5 7.3-2.5 0 8.6Z M0-5.6 .8-1.9 2.6-2.6 1.9-.8 5.3 0 1.9 .8 2.6 2.6 .8 1.9 0 5 -.8 1.9 -2.6 2.6 -1.9 .8 -5.3 0 -1.9-.8 -2.6-2.6 -.8-1.9Z']]}
];
const title=[...emblems.map(e=>e.title),'全施設'];
const tint=[...emblems.map(e=>e.color),'#f2c987'];
const glyphs=emblems.map(e=>e.paths.map(([fill,d])=>[fill,new Path2D(d)]));
function badge(s){
 const e=emblems[s];
 if(!e)return '';
 return '<svg class="badge" aria-hidden="true" viewBox="-12 -12 24 24"><circle r="11" fill="'+e.color+'" stroke="#f9e8c7"/>'+
  e.paths.map(([color,d])=>'<path fill="'+color+'" d="'+d+'"/>').join('')+'</svg>';
}
const ink='#133441';
const num=n=>n.toLocaleString('ja-JP');
const round=n=>Math.round(n*10)/10;
let pick=0, mode=0, category=3, focusSite=null, pins=[];
const data=()=>cases[pick];
const canvas=$('scene'),ct=canvas.getContext('2d');
const digits=(v,unit,caption)=>'<div><b>'+v+'<i>'+unit+'</i></b><span>'+caption+'</span></div>';
const siteId=(s,i)=>pick===0||!i?(i?[349,374,389][s]+i:[336,341,332][s]):'案';
function viewsFor(s,i){
 const street=siteId(s,i);
 if(street==='案')return null;
 return [street,i?street+53:[337,343,333][s]];
}
function render(){
 const {sites,wards,views,house,pop}=data();
 const v=views[mode],n=sites.map(a=>a.length),total=n.reduce((a,b)=>a+b);
 $('open').setAttribute('aria-pressed',String(!mode));
 $('closed').setAttribute('aria-pressed',String(!!mode));
 document.querySelector('nav').innerHTML=[3,0,1,2].map(s=>'<button aria-pressed="'+(s===category)+'" data-group="'+s+'">'+badge(s)+title[s]+'<span>'+(n[s]??total)+'</span></button>').join('');
 $('caption').textContent=['01  /  HEALING','02  /  FIRE WATCH','03  /  CHILDREN','00  /  THE FIVE BANKS'][category];
 $('heading').textContent=['歩いて通える診療所','一番近い班が出動中なら','家を離れるときの受け皿',mode?'橋が閉じた日の五つの陸地':'五つの陸地で支え合う'][category];
 const mean=house.mean;
 const nf=n[2]*8;
 $('stats').innerHTML=[
  digits(round(pop*2.4/330/n[0]),'件','一軒の一日平均')+digits(v[0].p95,'分','95%が到着')+digits(v[0].rate,'%','12分圏の受診'),
  digits(Math.round(pop*.003),'件','年平均の想定')+digits(v[1].p95,'分','最寄班の95%点')+digits(v[1].in8,'%','実験で8分以内'),
  digits(mean,'人','月末平均')+digits(house.p99,'人','年最大の99%点')+digits(nf,'床','分散配置後'),
  digits(v[0].p95,'分','通院の95%点')+digits(v[1].in8,'%','消防が8分以内')+digits(nf,'床','孤児園の定員')
 ][category];
 $('story').textContent=[
  '看護と搬送を受け持つ人、治療を担う魔法遣いが一組。日々の診療枠は一軒64件とし、残り16件は急な来訪と応援に振り向ける。',
  '水槽車と梯子車で一隊。40年間の試算で出動要請は'+num(v[1].calls)+'件。別の班が補ったのは'+v[1].backup+'件、出られる班がなかったのは'+v[1].missed+'件。',
  '糸星の家と同じ八床を一単位とし、各陸地に少なくとも一軒を置く。相談窓口は住まいの支援と、家で暮らし続けるための支援をどちらも受け持つ。',
  mode?'橋を一本も使えない条件で、陸地ごとに通院先と消防の担当を組み直した。定員の空きは対岸へ融通できない。':'旧市街には住民が集中する。細長い北東河岸は、少ない人口でも端まで車を出すために複数の詰所を置いた。'
 ][category];
 $('places').innerHTML=wards.map((r,i)=>'<tr><td>'+names[i]+'</td><td>'+num(r[0])+'</td>'+r.slice(1,4).map((x,k)=>'<td'+(k===category?' style="color:'+tint[k]+';font-weight:bold"':'')+'>'+x+'</td>').join('')+'</tr>').join('');
 $('explain').textContent='住民数は四捨五入。通院は受診枠を考慮した片道、消防は出動中の班も考慮した推計。色の付いた印を選ぶと、受け持つ範囲が分かります。';
 const legend=emblems.map((e,s)=>category===3||s===category?
  '<span>'+badge(s)+e.title+'の'+e.name+'</span>':'').join('');
 $('key').innerHTML=legend+'<span>'+(category===3?'金縁は既存の三施設':category===2?
  '家を選ぶと最寄りの相談圏を表示。入居先は個々に決める。':
  '濃い点は'+(category===0?'通院に12分':'最寄りの消防に8分')+'を超える区画。施設を選ぶとその担当圏を表示。')+'</span>';
 $('rows').innerHTML=sites.map((g,s)=>g.map((item,i)=>'<tr><td><button data-site="'+s+','+i+'">'+item.name+'</button></td><td>'+item.xy[0]+'</td><td>'+item.xy[1]+'</td><td>'+(viewsFor(s,i)?.join(' / ')??'案')+'</td></tr>').join('')).join('');
 details();draw();capacity();
}
function details(){
 if(!focusSite){
  $('focusBox').innerHTML='<h3>'+['空き枠のある診療所へ','渋滞の前に動ける場所','相談と入居を分けて考える','地図の見どころ'][category]+'</h3><p>'+[
  '徒歩12分圏の住民は坂の診療所だけなら'+data().views[mode][0].original+'%、増設すると'+data().views[mode][0].near+'%。通常枠が埋まると、別の診療所へ回る。',
  '出動中の班がなければ、8分で到達できる出動先は石橋の一隊で'+data().views[mode][1].original+'%、全隊で'+data().views[mode][1].near+'%。',
  '最寄りの家が満員でも、親戚や里親の家、別の地区に居場所を探せる。下の表で定員を比較できる。',
  '金縁の三つは糸星の家、坂の診療所、石橋消防詰所。人口と橋の条件を切り替えて見比べられます。'][category]+'</p>';
  return;
 }
 const [s,i]=focusSite,item=data().sites[s][i],a=data().views[mode][s].load[i];
 const pair=viewsFor(s,i);
 const address=pair?'外観 '+pair[0]+'　室内 '+pair[1]:'配置試案';
 $('focusBox').innerHTML='<div class="place"><h3>'+item.name+'</h3><button id="clear">解除</button></div><p>'+['一日約'+round(a)+'件の受診','年約'+round(a)+'件の第一応援先','相談圏からの平均在園需要 '+a+'人'][s]+'　'+address+'</p><small>東 '+item.xy[0]+' m　北 '+item.xy[1]+' m　'+(i?'区画 P'+String(item.plot+1).padStart(4,'0'):'既存の拠点')+'</small>';
 if(pair&&s===2&&i)$('focusBox').insertAdjacentHTML('beforeend','<p>遊びの視点 '+(447+i)+'　'+['製本板の小劇場','二人でのばした丸パン','二艘の帆舟','端材の軸と紙の風車','三つ目の橋'][i-1]+'</p>');
 $('clear').onclick=()=>{focusSite=null;draw();details()};
}
function capacity(){
 const d=data(),h=d[$('risk').value],units=d.sites[2].length;
 $('life').innerHTML='<p>18歳未満を人口の24%と置くと、子どもは約'+num(h.children)+'人。平均的な一年に次の変化が起きる。</p><table>'+
 [['初めて片親を亡くす',h.first],['残された親を亡くす',h.second],['一度に両親を亡くす',h.joint],['孤児園を利用し始める件数',h.episodes]].map(([l,n])=>'<tr><td>'+l+'</td><td>'+n+(l.includes('件数')?'件':'人')+'</td></tr>').join('')+'</table><p class="note">18歳までに親を亡くす確率は'+h.ever+'%、両親とも失う確率は'+h.by18+'%。全市で片親を亡くした子が約'+num(h.singleStock)+'人、両親を亡くした子が約'+num(h.doubleStock)+'人暮らす推計。</p>';
 $('beds').innerHTML='<div id="load" aria-hidden="true">'+Array.from({length:Math.max(units,Math.ceil(h.p99/8))*8},(_,k)=>'<i class="'+(k<Math.round(h.mean)?'taken':k<h.p99?'high':'')+'"></i>').join('')+'</div><p>月末の平均は<b>'+h.mean+'人</b>。模擬した1万年のうち99%の年で、最も多い月末も<b>'+h.p99+'人</b>以内。</p><p class="note">青が平均、黄土色までが年最大の99%点。ひとまとまりが八床。</p><table><tr><th>家の数</th><th>使えるベッド</th><th>年内に超える確率</th></tr>'+
 [...new Set([Math.max(1,h.raw-1),h.raw,units,h.units])].sort((a,b)=>a-b).map(i=>'<tr><td>'+i+'軒'+(units===i?'（配置案）':'')+'</td><td>'+8*i+'床</td><td>'+(h.overflow[i-1]===0?'観測なし':h.overflow[i-1]+'%')+'</td></tr>').join('')+'</table><p class="note">空床を市全体で融通できる場合。困難期は親の死亡率を1.6倍、入居する割合を1.5倍にした比較。地図の配置は平時のまま。</p>';
 const missing=Math.max(0,h.p99-units*8);
 $('beds').insertAdjacentHTML('beforeend','<p>全市の年最大の99%点には<b>'+h.raw+'軒</b>が必要。予備を含む案は'+h.units+'軒。各陸地で月末の95%をまかなう条件も加えると<b>'+h.districtUnits+'軒</b>になる。</p><p class="note">'+
 (missing?'平時の配置では、全市で融通しても年最大の99%点まであと'+missing+'床。':'平時の配置で全市の99%点を満たす。')+
 ' 陸地別の月末と全市の年間ピークは別々に計算。きょうだいの同時入居や大災害は含まない。</p>');
}
function draw(){
 const {width:w,height:h}=canvas.getBoundingClientRect();
 const res=Math.max(1.5,devicePixelRatio||1);
 canvas.width=Math.round(w*res);canvas.height=Math.round(h*res);
 ct.setTransform(res,0,0,res,0,0);
 const scale=Math.min((w-22)/3400,(h-25)/3200);
 const X=x=>w*.5+x*scale,Y=y=>h*.50-(y+145)*scale;
 const path=ps=>{ct.beginPath();ps.forEach(([x,y],i)=>i?ct.lineTo(X(x),Y(y)):ct.moveTo(X(x),Y(y)))};
 const stroke=(color,size)=>{ct.lineWidth=size;ct.strokeStyle=color;ct.stroke()};
 const fill=c=>{ct.fillStyle=c;ct.fill()};
 const dot=(x,y,r)=>{ct.beginPath();ct.arc(x,y,r,0,2*Math.PI)};
 const label=(msg,x,y,size,c,align='center')=>{ct.font='600 '+size+'px "Yu Mincho",serif';ct.fillStyle=c;ct.textAlign=align;ct.fillText(msg,x,y)};
 const bar=(x,y,u,v,c,size)=>{ct.beginPath();ct.moveTo(x,y);ct.lineTo(u,v);stroke(c,size)};
 const texture=ct.createLinearGradient(0,0,w,h);
 texture.addColorStop(0,'#234f5a');texture.addColorStop(1,'#12394b');
 ct.fillStyle=texture;ct.fillRect(0,0,w,h);
 for(let k=-2500;k<=2500;k+=500){
  bar(X(k),0,X(k),h,'#fcebd215',.7);bar(0,Y(k),w,Y(k),'#fcebd215',.7);
 }
 for(const [j,g] of chart.land.entries()){
  path(g);ct.closePath();stroke('#ecdfb474',4.4);fill(['#e9dec5','#ded4b8','#d5d4b6','#e5d4b6','#e7cda3'][j]);stroke('#a79774',1.25);
 }
 ct.save();ct.beginPath();
 chart.land.forEach(ps=>{ps.forEach(([x,y],i)=>i?ct.lineTo(X(x),Y(y)):ct.moveTo(X(x),Y(y)));ct.closePath()});
 ct.clip();
 for(const g of chart.roads){path(g);stroke('#b99971',2.6);stroke('#faf3de',1.75)}
 const d=data();
 for(let j=0;j<chart.plots.length;j++){
  const [x,y]=chart.plots[j],s=focusSite?focusSite[0]:category,i=focusSite?focusSite[1]:null;
  const stat=d.views[mode][s],on=focusSite&&stat.owner[j]===i;
  const late=!focusSite&&s<2&&stat.mins[j]>(s?80:120);
  const m=Math.max(.48,Math.min(1.35,scale*6))*(late?1.7:on?1.37:1);
  ct.fillStyle=on?tint[s]:late?'#973f31':focusSite?'#56432726':'#75593252';
  ct.fillRect(X(x)-m,Y(y)-m,2*m,2*m);
 }
 ct.restore();
 for(let g of chart.bridges){
   path(g);stroke('#193342',4);stroke(mode?'#ec8a67':'#ffebc3',2);
   if(mode){let [a,b]=g[0],[u,v]=g[g.length-1];const x=X((a+u)/2),y=Y((b+v)/2);dot(x,y,5);fill('#8f3725');bar(x-2.3,y-2.3,x+2.3,y+2.3,'#fff3db',1.1);bar(x+2.3,y-2.3,x-2.3,y+2.3,'#fff3db',1.1)}
 }
 const font=w>530?12:10;
 for(const [name,a,b] of [['北門',-470,1452],['東門',1720,125],['西門',-1730,-124],['南門',0,-1781]]){
    if(Math.abs(a)>1680&&w<540)continue;
    label(name,X(a),Y(b),font,'#f7e9cb');
 }
 for(const [name,x,y] of [['旧 市 街',-684,289],['学 園',-154,-228],['西 河 岸',-911,-583],['南 東 低 地',730,-1238],['北 東 河 岸',1248,871],['織 工 町',1091,-216]]){
   if(w<560&&name.length>5)continue;
   ct.font='bold '+font+'px "Yu Mincho",serif';ct.lineWidth=3;ct.strokeStyle='#f5e9d1';ct.textAlign='center';
   ct.strokeText(name,X(x),Y(y));label(name,X(x),Y(y),font,'#5d4733');
 }
 dot(X(0),Y(0),5);fill('#fff6dd');stroke('#937344',1.1);label('✦',X(0),Y(0)+4,13,'#815728');
 pins=[];
 d.sites.forEach((g,s)=>{
   if(s!==category&&category!==3)return;
   g.forEach((v,i)=>{
    let x=X(v.xy[0]),y=Y(v.xy[1]);
    pins.push({x,y,s,i,v});
   });
 });
 const r=Math.max(5.8,Math.min(9.4,scale*50));
 // On a narrow map, keep each mark legible and draw a leader to the true site.
 // Check every earlier mark after each move, including the school gate pair.
 for(let k=1;k<pins.length;k++){
  const p=pins[k],placed=pins.slice(0,k),ox=p.x,oy=p.y;
  const free=(x,y)=>placed.every(q=>Math.hypot(q.x-x,q.y-y)>=2*r+1.2+(!q.i?2.4:0)+(!p.i?2.4:0));
  if(free(ox,oy))continue;
  search:for(let offset=1;offset<=6*r;offset++)for(let n=0;n<16;n++){
   const a=n*Math.PI/8,x=ox+offset*Math.cos(a),y=oy+offset*Math.sin(a);
   if(free(x,y)){p.x=x;p.y=y;break search}
  }
  bar(ox,oy,p.x,p.y,'#77674c',1.45);
 }
 for(const {x,y,s,i} of pins){
  const sel=focusSite&&s===focusSite[0]&&i===focusSite[1];
  ct.globalAlpha=focusSite&&!sel?.44:1;
  if(sel||!i){dot(x,y,r+(sel?5.3:2.4));fill(sel?'#fff1ce':'#fbc463');stroke('#503d27',1)}
  dot(x,y,r);fill(tint[s]);stroke('#fff7d9',1.05);
  ct.save();ct.translate(x,y);ct.scale(r/11,r/11);
  for(const [color,shape] of glyphs[s]){ct.fillStyle=color;ct.fill(shape)}
  ct.restore();
  ct.globalAlpha=1;
 }
 label('N',31,24,13,'#f3d4a2');bar(31,30,31,64,'#f8dfa8',1);
 ct.beginPath();ct.moveTo(31,28);ct.lineTo(24,49);ct.lineTo(31,44);ct.lineTo(38,49);ct.closePath();fill('#f3d4a2');
 bar(21,h-24,21+scale*500,h-24,'#f8e9c9',2);
 for(let i of [0,250,500])bar(21+scale*i,h-27,21+scale*i,h-21,'#f8e9c9',1.3);
 label('500 m',21,h-32,11,'#f3e3c6','left');
 label('計画図  ·  '+(mode?'全橋閉鎖':'平常時'),w-15,h-16,11,'#efdfbd','right');
}
function hit(e){
 let box=canvas.getBoundingClientRect(),x=e.clientX-box.left,y=e.clientY-box.top;
 return pins.map(p=>({...p,d:Math.hypot(p.x-x,p.y-y)})).sort((a,b)=>a.d-b.d).find(p=>p.d<14)
}
canvas.onpointermove=e=>{
 const p=hit(e);$('tip').hidden=!p;
 if(p){$('tip').textContent=p.v.name;$('tip').style.left=Math.max(3,Math.min(canvas.clientWidth-207,p.x+10))+'px';$('tip').style.top=Math.max(0,p.y-39)+'px'}
};
canvas.onpointerleave=()=>$('tip').hidden=true;
canvas.onclick=e=>{const p=hit(e);focusSite=p?[p.s,p.i]:null;details();draw()};
$('rows').onclick=e=>{const b=e.target.closest('button');if(!b)return;focusSite=b.dataset.site.split(',').map(Number);category=focusSite[0];render();canvas.scrollIntoView({block:'center'})};
$('risk').onchange=capacity;
document.querySelector('nav').onclick=e=>{let b=e.target.closest('button');if(!b)return;category=+b.dataset.group;focusSite=null;render()};
$('pop').onchange=e=>{pick=+e.target.value;focusSite=null;render()};
$('open').onclick=()=>{mode=0;render()};
$('closed').onclick=()=>{mode=1;render()};
new ResizeObserver(draw).observe(canvas);
render();
