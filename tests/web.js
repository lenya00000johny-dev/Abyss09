const fs=require('fs'), assert=require('assert').strict;
const html=fs.readFileSync('dist/Abyss09.html','utf8');
const bytes=Buffer.from(html.match(/atob\('([^']+)'\)/)[1],'base64');
assert.deepEqual(bytes,fs.readFileSync('dist/abyss.wasm'));
const api=new WebAssembly.Instance(new WebAssembly.Module(bytes)).exports;
const slots=Object.fromEntries([...fs.readFileSync('dist/rom.h','utf8')
    .matchAll(/#define V_(\w+) (\d+)/g)].map(m=>[m[1],+m[2]]));
const get=(name,i=0)=>api.peek(slots[name]+i);
function tick(k){assert.equal(api.tick(k),0)}
function snapshot(name){
    const data=new Uint8Array(api.memory.buffer,api.render(4),320*248*4);
    assert(data.some(x=>x>0));
    fs.writeFileSync('dist/'+name+'.rgba',data);
}
assert.equal(api.boot(),0);
snapshot('title');
let seed=0x4209,hash=2166136261;
for(let i=0;i<50000;i++){
    seed^=seed<<13;seed^=seed>>>17;seed^=seed<<5;
    tick(api.state()===1?[0,1,2,4,8,1,2,4,8,0,0,0,0,0,0,16][seed&15]:16);
    for(let j=0;j<512;j++)hash=Math.imul(hash^api.peek(j),16777619);
}
console.log('50000 ticks: '+(hash>>>0).toString(16).padStart(8,'0'));
// Independent time-expanded BFS. It only sends legal inputs to the game.
function route(){
    const period=6-get('stage'), start=get('ticks');
    const goal=p=>get('collected')===9?p===get('dock'):get('board',p)===2;
    const queue=[[get('player'),[]]], seen=new Set();
    const patrol=(i,t)=>{
        const phase=([5,17,5][i]+Math.floor(t/period))%28;
        return (3+2*i)*17+1+Math.min(phase,28-phase);
    };
    for(let j=0;j<queue.length;j++){
        const [p,path]=queue[j],t=start+path.length;
        if(goal(p))return path;
        for(const [delta,key] of [[-1,1],[1,2],[-17,4],[17,8],[0,0]]){
            const dest=p+delta, id=dest+187*((t+1)%(28*period));
            if(get('board',dest)===1||seen.has(id))continue;
            if([0,1,2].some(i=>patrol(i,t)===dest||patrol(i,t+1)===dest))continue;
            seen.add(id);queue.push([dest,[...path,key]]);
        }
    }
    throw Error('Unreachable goal');
}
tick(32);
assert.equal(api.steer(100,52),2);
for(let stage=1;stage<=3;stage++){
    assert.equal(get('stage'),stage);
    for(let leg=0;leg<10;leg++){
        for(const k of route())tick(k);
        assert.equal(get('collected'),Math.min(9,leg+1));
        assert.equal(get('lives'),3);
        if(stage===1 && leg===2)snapshot('play');
    }
    console.log('Reef',stage,'ticks',get('ticks'),'score',get('points'));
    assert.equal(api.state(),stage===3?4:5);
    if(stage<3)tick(16);
}
snapshot('win');
console.log('All 27 pearls collected without damage');
