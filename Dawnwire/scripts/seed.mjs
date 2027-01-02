import {collect} from '../worker/index.js';
import {readFileSync,writeFileSync} from 'node:fs';
const results=await Promise.all(Array.from({length:7}, async (_,k)=>{
 let rows=await collect(k).catch(e=>{console.log(k,e.message);return []});
 console.log(k,rows.length,rows[0]?.title,rows.find(x=>x.title.includes('blood-browser'))?.title);
 return {at:Date.now(),rows}
}));
if(results.every(x=>x.rows.length))writeFileSync('worker/index.js',readFileSync('worker/index.js','utf8').replace(/^const initial=.*; \/\/ SNAPSHOT$/m,()=>'const initial='+JSON.stringify(results)+'; // SNAPSHOT'))
