import {at} from './path.mjs';import fs from 'fs';const [,,n,port,out,...only]=process.argv;const N=+n;let s=at(1).S+'\n';
for(let i=0;i<N;i++){if(only.length&&!only.includes(''+i))continue;const k=at(i/(N-1),+port);s+=[i,...k.c,...k.g,k.fov,k.alt,k.S,k.tod].map(v=>+(+v).toFixed(4)).join(' ')+'\n';}fs.writeFileSync(out,s);
