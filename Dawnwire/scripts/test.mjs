import site from '../worker/index.js';
import assert from 'node:assert/strict';
const html=await (await site.fetch(new Request('https://check/'))).text();
const nodes={}, noop=()=>{}, dummy=new Proxy({},{get:()=>noop}),storage=new Map();
globalThis.localStorage={getItem:k=>storage.get(k),setItem:(k,v)=>storage.set(k,v)};
globalThis.document={addEventListener:(name,fn)=>{if(name==='click')document.click=fn},body:{classList:dummy},querySelector:()=>({getContext:()=>({createLinearGradient:()=>dummy,fillRect:noop})}),getElementById:id=>nodes[id]??={value:'',options:[{}],selectedIndex:0,classList:dummy}};
globalThis.window={scrollTo:noop};
globalThis.setInterval=noop;
globalThis.fetch=async()=>{throw Error('offline')};
new Function(html.split('<script>')[1].split('</script>')[0])();
const click=dataset=>document.click({target:{closest:()=>({dataset})}});
assert(nodes.feed.innerHTML.length>100);
console.log('Pick',nodes.feature.innerHTML.match(/<h2>(.*?)<\/h2>/)?.[1]);
nodes.q.value='blood-browser';nodes.q.oninput();assert(nodes.feed.innerHTML.includes('context-dot-dev/blood-browser'));
click({mark:'0'});click({go:'saved'});assert(nodes.feed.innerHTML.includes('context-dot-dev/blood-browser'));
click({open:'0'});click({mark:'0'});assert(nodes.feed.innerHTML.includes('bookmark'));
click({go:'history'});assert(nodes.feed.innerHTML.includes('blood-browser'));
for(let i=0;i<7;i++){click({go:String(i)});assert(nodes.feed.innerHTML.includes('article class='))}
click({go:'home'});click({cat:'3'});assert(!nodes.feed.innerHTML.includes('label t2'));
assert.equal((await site.fetch(new Request('https://check/feed/9'))).status,404);
console.log('Passed: feed, search, save, history, source and topic filters, offline fallback, route limits')
