'use strict'
const D=window.QUARTERS, el=id=>document.getElementById(id)
const C=document.querySelector('canvas'), ctx=C.getContext('2d')
const colours=['#398076','#bb552c','#77518a'],fmt=n=>Math.round(n).toLocaleString('ja-JP')
let ward=-1,block=-1,id=-1,x=0,y=0,width=1,height=1,scale=1,span=3400
const name=i=>'P'+String(i+1).padStart(4,'0')
const sum=a=>a.reduce((x,y)=>x+y,0), pct=(n,t)=>(100*n/t).toFixed(1)+'%'
const bar=a=>'<div class="bar">'+a.map((v,k)=>'<span style="background:'+colours[k]+';width:'+100*v/sum(a)+'%"></span>').join('')+'</div>'
const dot=k=>'<i style="background:'+colours[k]+'"></i>'+D.uses[k]
function scope(b){return block>=0?block===b:ward<0||D.blocks[b][1]===ward}
function fit(){
 const pts=D.xy.filter((p,i)=>D.rows[i]&&scope(D.rows[i][0]))
 let a=pts.map(p=>p[0]),b=pts.map(p=>p[1]),l=Math.min(...a),r=Math.max(...a),t=Math.max(...b),d=Math.min(...b)
 x=(l+r)/2;y=(d+t)/2
 span=Math.max(106,(r-l+42)*1.1,(t-d+42)*1.1*width/height)
 if(ward<0){x=0;y=-68;span=Math.max(3500,3240*width/height)}
 if(id>=0){[x,y]=D.xy[id];span=Math.max(130,Math.min(span,224))}
 paint()
}
function paint(){
 const px=Math.min(2,devicePixelRatio||1)
 width=C.clientWidth;height=C.clientHeight
 C.width=Math.round(width*px);C.height=Math.round(height*px)
 scale=width/span
 ctx.setTransform(px*scale,0,0,-px*scale,px*(width/2-scale*x),px*(height/2+scale*y))
 ctx.lineWidth=1/scale
 function line(points,fill){
  ctx.beginPath()
  points.forEach(([a,b],j)=>j?ctx.lineTo(a,b):ctx.moveTo(a,b))
  if(fill){ctx.closePath();ctx.fillStyle=fill;ctx.fill()}
  ctx.stroke()
 }
 ctx.strokeStyle='#ccb485'
 for(const land of D.land)line(land,'#ece4ce')
 ctx.strokeStyle='#c8b895'
 ctx.lineWidth=Math.max(.8/scale,4)
 D.roads.forEach(p=>line(p))
 D.rows.forEach((row,i)=>{
   if(!row)return
   let [a,b,u,v,w,h]=D.xy[i]
   if(Math.abs(a-x)>span/2+23||Math.abs(b-y)>height/scale/2+23)return
   ctx.save();ctx.translate(a,b);ctx.rotate(Math.atan2(-u,v))
   ctx.fillStyle=scope(row[0])?colours[row[1]]:'#c9c7b6'
   ctx.fillRect(-w/2,-h/2,w,h)
   if(i===id||row[8]&&scale>1){
    ctx.strokeStyle=i===id?'#fff6b3':'#4d3834';ctx.lineWidth=(i===id?3:1)/scale
    ctx.strokeRect(-w/2,-h/2,w,h)
   }
   if(row[2]&&scale>1.5){
    ctx.fillStyle='#ffefb4'
    ctx.fillRect(-.87,row[6]*h/2-.94,1.74,1.88)
   }
   ctx.restore()
 })
 ctx.setTransform(px,0,0,px,0,0)
 if(id>=0){
  const [a,b]=D.xy[id];ctx.beginPath()
  ctx.arc(width/2+scale*(a-x),height/2-scale*(b-y),Math.max(12,scale*13),0,Math.PI*2)
  ctx.strokeStyle='#fff6bd';ctx.lineWidth=4;ctx.stroke()
  ctx.strokeStyle='#802d18';ctx.lineWidth=2;ctx.stroke()
 }
 el('label').textContent=(id>=0?name(id):block>=0?D.blocks[block][0]:ward>=0?D.wards[ward]:'全市')+'　｜　横幅 '+fmt(span)+' m　・　区画を選択'
}
function address(i){
 const [b,kind,shape,life,other,n,,,fixed]=D.rows[i]
 const label=D.fixed[i+1]||(fixed===3?'北門の問屋街・裏手':shape?D.shapes[shape]:D.uses[kind]+'の候補地')
 let html='<h3>'+name(i)+'　'+label+'</h3>'
 if(shape){
  html+='<p>'+D.profiles[life]+'　／　'+n+' 棟の外観</p>'
  if(other){
   const scene=['根づいた苗を、掃き清めた玄関先へ一鉢。','子の膝に空いた穴を、隣の人が余り布で繕う。','荷を届けるついでに、読み終えた本を返しに寄る。'][Math.floor(((i+other-1)%3))]
   html+='<p>近所の一案　<button id="next">'+name(other-1)+' '+D.profiles[D.rows[other-1][3]]+' ↗</button></p><p>'+scene+'</p>'
  }
  html+='<p><code>Astrafora.exe --parcel '+(i+1)+'</code></p>'
 }else html+='<p>'+(fixed?'既存の用途を維持。':'将来の用地。現在は遠景用の建物。')+'</p>'
 if(i>=0&&fixed===1&&D.blocks[b][1]===4)html+='<a href="../../chronicles/織工町の住民台帳.md">織工町の住民台帳 ↗</a>　'
 return html+'<a href="../../ecology/buildings.html#id='+name(i)+'">敷地の生態候補 ↗</a>'
}
function show(b=-1,i=-1,r=-1){
 block=b;id=i;ward=b<0?r:D.blocks[b][1]
 const list=D.blocks.filter((o,j)=>scope(j))
 const values=n=>D.uses.map((_,k)=>sum(list.map(row=>row[2][n][k])))
 const a=values(1),area=sum(list.map(t=>t[3][0])),num=sum(a)
 const pop=block>=0?list[0][5]:ward<0?sum(D.people):D.people[ward]
 el('up').hidden=ward<0;el('district').value=ward
 el('msg').textContent=''
 el('title').textContent=b>=0?D.blocks[b][0]+' 街区':ward>=0?D.wards[ward]:'市壁の内側'
 el('area').textContent=b>=0?D.wards[ward]:'LAND USE　/　'+list.length+' 街区'
 el('fig').innerHTML='<p>'+fmt(num)+' 区画　・　住宅外観を '+fmt(sum(list.map(t=>t[4])))+' 棟建造</p>'+bar(a)+'<div class="metrics">'+a.map((v,k)=>'<div>'+dot(k)+'<br><strong>'+pct(v,num)+'</strong><br>'+fmt(v)+' 区画</div>').join('')+'</div>'
 const beds=ward<0?sum(D.students):D.students[ward]
 let detail='<h3>暮らしの密度</h3><p>住宅への配分　'+fmt(pop)+' 人'+(b<0&&beds?'　＋ 寮 '+fmt(beds)+' 人':'')+'<br>住宅用床　約 '+fmt(area)+' ㎡<br>一人あたり　'+(pop?(area/pop).toFixed(1)+' ㎡':'住宅なし')+'</p>'
 if(b>=0)detail+='<p>荷の道まで平均 '+list[0][6]+' m<br>最寄りの岸まで平均 '+list[0][7]+' m</p>'
 else detail+='<p>色のついた一軒を選ぶと、用途と近所づきあいの案を読めます。下の表から街区単位で比較できます。</p>'
 el('detail').innerHTML=i>=0?address(i):detail
 if(el('next'))el('next').onclick=()=>show(b,D.rows[i][4]-1)
 el('compare').innerHTML=[0,1,2].map((n)=>{
  const a=values(n)
  return '<div class="line"><div style="width:52%">'+bar(a)+'</div><small>住宅 '+fmt(a[0])+'　商い '+fmt(a[1])+'</small></div>'
 }).join('')
 document.querySelector('tbody').innerHTML=D.blocks.map((q,j)=>{
   if(ward>=0&&q[1]!==ward)return ''
   const v=q[2][1]
   return '<tr class="'+(b===j?'active':'')+'"><td><button data-b="'+j+'">'+q[0]+'</button> '+D.wards[q[1]]+'</td>'+v.map(n=>'<td>'+n+'　'+pct(n,sum(v))+'</td>').join('')+'<td>'+q[4]+' 棟</td><td>'+fmt(q[3][0])+' ㎡</td><td>'+fmt(q[5])+' 人</td></tr>'
 }).join('')
 history.replaceState(null,'','#'+(i>=0?name(i):b>=0?D.blocks[b][0]:ward>=0?'W'+ward:'all'))
 fit()
}
function search(key){
 key=key.trim().normalize('NFKC').toUpperCase()
 let b=D.blocks.findIndex(q=>q[0]===key)
 if(b>=0){show(b);return}
 let i=/^P?[0-9]+$/.test(key)?Number(key.replace('P',''))-1:-1
 if(D.rows[i]){show(D.rows[i][0],i);return}
 el('msg').textContent='配分対象の住所か街区を指定してください。'
}
el('district').add(new Option('五地区すべて',-1))
D.wards.forEach((n,i)=>el('district').add(new Option(n,i)))
el('district').onchange=e=>show(-1,-1,+e.target.value)
el('search').onsubmit=e=>{e.preventDefault();search(el('addr').value)}
el('reset').onclick=()=>show()
el('up').onclick=()=>id>=0?show(block):block>=0?show(-1,-1,ward):show()
el('zoom').onclick=()=>block<0?fit():show(block)
el('plus').onclick=()=>{span=Math.max(55,span*.61);paint()}
el('minus').onclick=()=>{span=Math.min(6400,span*1.61);paint()}
el('legend').innerHTML=D.uses.map((_,i)=>'<span>'+dot(i)+'</span>').join('')+'<small>淡い灰色は選択範囲外　／　拡大時は既設を縁取り、住宅の正面側に黄点</small>'
document.querySelector('tbody').onclick=e=>{if(e.target.dataset.b!=null){show(+e.target.dataset.b);el('sea').scrollIntoView({block:'nearest'})}}
let start=null
C.onpointerdown=e=>{start=[e.clientX,e.clientY,x,y];C.setPointerCapture(e.pointerId)}
C.onpointermove=e=>{if(start){x=start[2]-(e.clientX-start[0])/scale;y=start[3]+(e.clientY-start[1])/scale;paint()}}
C.onpointercancel=()=>start=null
C.onpointerup=e=>{
 if(!start)return
 const [a,b]=start;start=null
 if(Math.hypot(a-e.clientX,b-e.clientY)>5)return
 let best=18+6/scale,j=-1
 D.xy.forEach(([u,v],i)=>{
  if(!D.rows[i])return
  const d=Math.hypot((e.offsetX-width/2)/scale+x-u,(height/2-e.offsetY)/scale+y-v)
  if(d<best){best=d;j=i}
 })
 if(j>=0)show(D.rows[j][0],j)
}
function init(){
 paint()
 const key=location.hash.slice(1)
 if(/^W[0-4]$/.test(key))show(-1,-1,+key[1])
 else {show();if(key&&key!=='all')search(key)}
}
window.addEventListener('resize',paint)
window.addEventListener('hashchange',init)
init()
