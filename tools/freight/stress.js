'use strict';
// Pair each design with the same 20 sequences of arrival times. Fixed
// demand within a sequence. Report the actual evening carry, not a mean rate.
const assert=require('node:assert/strict');
require('./routes.js');
require('./freight.js');
for(const [name,cfg] of Object.entries({
    present:{berths:2},four:{berths:4},basic:{},sixDense:{pop:380000,berths:6},
    dense:{pop:380000},rush:{pop:380000,peak:130},
    longer:{pop:380000,peak:130,overtime:60},book:{pop:380000,peak:130,overtime:60,book:true},more:{pop:380000,peak:130,berths:10},
    fog:{pop:380000,fog:240},fogLong:{pop:380000,fog:240,overtime:60},
    joint:{pop:380000,gate:40,twoWay:false},split:{pop:380000,gate:40},
    cartLimit:{pop:380000,carts:40}
})){
    const carry=[],queues=[],held=[],ends=[],daily=[],vehicles=[];
    for(let i=0;i<20;i++){
        const sim=Wholesale.simulate({...cfg,days:28,seed:716+i*471});
        assert.equal(sim.daily*28,sim.paid+sim.last.left);
        ends.push(sim.last.left);
        for(const day of sim.days){
            carry.push(day.left);queues.push(day.queueMax);held.push(day.upMax);vehicles.push(day.dpeak);
            daily.push(day.paid);
        }
    }
    carry.sort((a,b)=>a-b);
    console.log(name,JSON.stringify({
        clear:carry.filter(m=>m===0).length,n:carry.length,
        p95_kg:carry[Math.ceil(.95*carry.length)-1],max_kg:Math.max(...carry),
        worstEnd_kg:Math.max(...ends),maxQueue:Math.max(...queues),maxHeld:Math.max(...held),
        maxCarts:Math.max(...vehicles),avg_kg:Math.round(daily.reduce((a,b)=>a+b)/daily.length)
    }));
}
