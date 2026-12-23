// Deterministic one-minute model. Mass is always an integer number of kg.
// The shore, the dispatch pads and the two directions of the gate are finite.
(function(root){
'use strict';
const places = ['北門・問屋街と住宅街','北東の商業区案','西の製粉・工房口','学園の車寄せ','職人街の辻','三寮・商店街口','南の朝市','東の工房街口'];
const goods = ['青果・乳製品','穀物・乾物','薪・木材','金物・紙・布'];
// Percent of each commodity sent to each district. Schools and dorms
// are recipients of the same supply, not extra people.
const shares = [[12,24,4,6,4,12,30,8],[12,16,28,5,3,10,20,6],
                [24,10,16,4,15,7,11,13],[10,21,8,7,19,4,6,25]];
const cfg = {pop:203000,berths:8,carts:110,load:1200,boat:24000,rate:125,handlers:14,
    river:65,peak:100,fog:0,book:false,overtime:0,twoWay:true,gate:60,days:7,capacity:1,seed:716};
const rooms=[36000,84000,108000,72000];
const round = Math.round;
const stock = ()=>[0,0,0,0], total=a=>a.reduce((b,c)=>b+c,0);
function simulate(options={}){
    const o={...cfg,...options};
    const map=root.riverRoutes;
    if(![2,4,6,8,10].includes(o.berths)||o.gate<=0||o.gate>60||o.days<1||o.days>60||
       [o.carts,o.load,o.handlers,o.rate,o.capacity,o.boat].some(n=>!(n>0)))throw Error('運用条件を確認');
    const mix=o.pop*o.peak/100;
    const demand=[.32*o.river/65,.46*o.river/65,.42,.30].map(k=>round(k*mix));
    let seed=o.seed;
    function jitter(){seed=(Math.imul(seed,1664525)+1013904223)>>>0;return (seed/4294967296-.5)*32}
    const storage=rooms.map(k=>round(k*o.capacity)), inv=stock(), sent=shares.map(r=>r.map(()=>0));
    const wait=[[],[]], piers=Array(o.berths).fill(null), orders=[], byKind=stock();
    const inGate=[],outGate=[], fleet=[], trips=[], days=[], line=[], received=places.map(()=>0);
    const daily=total(demand);
    let off=0,landed=0,paid=0,blocked=0,gateWait=0,worst=0,peakQueue=0;
    let nBusy=0,cycle=0,previous=0;
    // An optional berth appointment delays departure at origin. Publish
    // the slots using nominal unloading rates only. A full store can still
    // make the actual arrival early. Waiting remains in the mass balance.
    const freeSlots=[Array(o.berths/2).fill(240),Array(o.berths/2).fill(240)];
    function slotFor(s){
        if(!o.book)return s.minute;
        const slots=freeSlots[s.k>>1];
        slots.sort((a,b)=>a-b);
        let start=Math.max(s.minute,slots[0]);
        const close=1200+o.overtime;
        if(start%1440>=close)start+=1440-start%1440+240;
        let next=start+12+Math.ceil(s.load/o.rate);
        if(start%1440+next-start>close)next+=1440-close+240;
        slots[0]=next;
        return Math.max(s.minute,start-12);
    }
    // A day is defined from midnight to midnight. No reset of cargo or carts.
    for(let day=0;day<o.days;day++){
        const base=day*1440, startPaid=paid,startTrips=trips.length, startBusy=nBusy;
        const dayOrders=[];
        const before=received.slice();
        let dpeak=0, queueMax=0, upMax=0, stockMax=0, gauge=0;
        demand.forEach((kg,k)=>{
            const boats=Math.ceil(kg/o.boat);
            for(let i=0;i<boats;i++){
                const load=Math.floor(kg/boats)+(i<kg%boats?1:0);
                // Successive lots of the same crop arrive in a convoy window.
                const minute=base+Math.max(240,round(240+((k%2)*19)+i*490/boats+jitter()))+o.fog;
                dayOrders.push({k,minute,left:load,load});
            }
        });
        dayOrders.sort((a,b)=>a.minute-b.minute);
        for(const ship of dayOrders){
            ship.eta=slotFor(ship);
            orders.push(ship);
        }
        let cursor=0;
        for(let min=0;min<1440;min++){
            const time=base+min;
            while(cursor<dayOrders.length&&dayOrders[cursor].minute<=time){
                const ship=dayOrders[cursor++];
                wait[ship.k>>1].push(ship);byKind[ship.k]+=ship.load;
            }
            if(min>=240&&min<1200+o.overtime)for(let i=0;i<piers.length;i++){
                const q=wait[i<o.berths/2?0:1];
                if(!piers[i]&&q.length&&q[0].eta<=time){
                    const s=piers[i]=q.shift();
                    s.pier=i;s.from=time;s.tie=12;worst=Math.max(worst,time-s.minute);
                }
                const boat=piers[i];
                if(!boat)continue;
                nBusy++;
                if(boat.tie){boat.tie--;continue}
                const k=boat.k;
                const moved=Math.min(boat.left,o.rate,storage[k]-inv[k]);
                if(!moved)blocked++;
                inv[k]+=moved;off+=moved;boat.left-=moved;byKind[k]-=moved;
                if(!boat.left){boat.to=time+1;piers[i]=null}
            }
            for(let j=fleet.length-1;j>=0;j--){
                const cart=fleet[j];
                if(cart.gateAt===time)inGate.push(cart);
                if(cart.returnAt===time)outGate.push(cart);
                if(cart.paidAt===time){paid+=cart.kg;received[cart.dest]+=cart.kg}
                if(cart.home===time)fleet.splice(j,1);
            }
            const atGate=inGate.length+outGate.length;
            gauge=Math.max(gauge,atGate);
            function pass(q,out){
                if(!q.length)return;
                const trip=q.shift();
                if(out){
                    trip.back=time;
                    trip.home=time+trip.runBack+6;
                    gateWait+=time-trip.returnAt;
                }else{
                    trip.enter=time;trip.paidAt=time+trip.runIn+10;
                    trip.returnAt=trip.paidAt+trip.emptyIn;
                    gateWait+=time-trip.gateAt;
                }
            }
            if(Math.floor((time+1)*o.gate/60)>Math.floor(time*o.gate/60)){
                if(o.twoWay){pass(inGate,false);pass(outGate,true)}
                else if(inGate.length&&(!outGate.length||inGate[0].gateAt<=outGate[0].returnAt))pass(inGate,false);
                else pass(outGate,true);
            }
            // The apron has loading pads on both sides. One cart per pad.
            const pads=[0,0];
            for(const a of fleet)if(a.depart>time)pads[a.side]++;
            if(min>=300&&min<1250+o.overtime){
                for(let loop=0;loop<4&&fleet.length<o.carts;loop++){
                    const k=(cycle+loop)%4,side=k>>1;
                    if(pads[side]>=Math.floor((o.handlers+1-side)/2)||!inv[k])continue;
                    // Dispatch complete cartloads unless that lot has finished for today.
                    if(inv[k]<o.load&&(byKind[k]||min<840)&&min<1220+o.overtime)continue;
                    const kg=Math.min(inv[k],o.load);
                    let dest=0;
                    for(let r=1;r<places.length;r++)
                        if((sent[k][r]+kg*.5)/shares[k][r]<(sent[k][dest]+kg*.5)/shares[k][dest])dest=r;
                    sent[k][dest]+=kg;
                    const [m,rise,fall]=map.measures[dest][side];
                    const trunk=map.measures[0][side][0]-155;
                    const gateMinutes=Math.ceil(trunk/65);
                    const depart=time+10;
                    const trip={k,side,kg,dest,start:time,depart,gateAt:depart+gateMinutes,
                        runIn:Math.ceil((m-trunk)/65+rise*.21),emptyIn:Math.ceil((m-trunk)/84+fall*.14),
                        runBack:Math.ceil(trunk/84)};
                    fleet.push(trip);trips.push(trip);landed+=kg;inv[k]-=kg;pads[side]++;
                }
                cycle=(cycle+1)%4;
            }
            const upstream=o.book?wait[0].filter(s=>s.eta>time).length+wait[1].filter(s=>s.eta>time).length:0;
            upMax=Math.max(upMax,upstream);
            const outside=wait[0].length+wait[1].length-upstream;
            peakQueue=Math.max(peakQueue,outside);
            queueMax=Math.max(queueMax,outside);
            dpeak=Math.max(dpeak,fleet.length);
            stockMax=Math.max(stockMax,total(inv));
            if(day===o.days-1&&min%5===0){
                const state=piers.map(b=>b?b.k+1:0);
                line.push({min,ships:state,pads,inv:inv.slice(),waiting:outside,upstream,gate:atGate,
                    sails:total(byKind),loaded:landed-paid,enroute:fleet.length,delivered:paid-startPaid,
                    received:received.map((n,i)=>n-before[i])});
            }
        }
        const left=daily*(day+1)-paid;
        if(cursor!==dayOrders.length||off-landed!==total(inv)||left!==total(byKind)+total(inv)+landed-paid||
           paid!==total(received)||inv.some((n,i)=>n<0||n>storage[i]))throw Error('mass balance');
        days.push({day:day+1,daily,paid:paid-startPaid,left,delta:left-previous,atSea:total(byKind),
            inStore:total(inv),onRoad:landed-paid,cartTrips:trips.length-startTrips,queueMax,upMax,dpeak,stockMax,gauge,
            use:(nBusy-startBusy)/((960+o.overtime)*o.berths),received:received.map((n,i)=>n-before[i])});
        previous=left;
    }
    const last=days.at(-1), first=(o.days-1)*1440;
    const vessels=orders.filter(a=>a.minute>=first).length;
    return {o,demand,daily,storage,days,last,line,vessels,paid,trips:trips.filter(a=>!a.home||a.home>first),
        first,peakQueue,gateWait,blocked,worst,orders,waitCount:wait[0].length+wait[1].length};
}
root.Wholesale={cfg,simulate,goods,places,shares,rooms};
})(globalThis);
