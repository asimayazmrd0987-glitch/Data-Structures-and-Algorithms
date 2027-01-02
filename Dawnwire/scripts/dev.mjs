import http from 'node:http';
import {readFileSync} from 'node:fs';
http.setGlobalProxyFromEnv?.();
let server;
http.createServer(async(req,res)=>{
 try{
 if(!server||req.url==='/')server=(await import('../worker/index.js?'+Date.now())).default;
 const response=await server.fetch(new Request('http://localhost'+req.url));
 res.writeHead(response.status,Object.fromEntries(response.headers));res.end(await response.text())
 }catch(e){console.error(e.message);res.writeHead(500);res.end('Error')}
}).listen(Number(process.argv[process.argv.indexOf('--port')+1])||Number(process.env.PORT)||5173,'0.0.0.0')
