// one shot: cabin window -> over the clouds -> dusk descent -> night runway
const cr=(K,t)=>{let i=0;while(i<K.length-2&&t>K[i+1][0])i++;const g=j=>K[Math.max(0,Math.min(K.length-1,j))],a=g(i-1),b=g(i),c=g(i+1),d=g(i+2),h=c[0]-b[0],u=Math.min(1,Math.max(0,(t-b[0])/h));
 return b.slice(1).map((_,k)=>{k++;const m1=i===0?(c[k]-b[k])/h:(c[k]-a[k])/(c[0]-a[0]),m2=i+2>K.length-1?0:(d[k]-b[k])/(d[0]-b[0]);const u2=u*u,u3=u2*u;return(2*u3-3*u2+1)*b[k]+(u3-2*u2+u)*h*m1+(-2*u3+3*u2)*c[k]+(u3-u2)*h*m2;});};
const ss=(a,b,x)=>{x=Math.min(1,Math.max(0,(x-a)/(b-a)));return x*x*(3-2*x);};
const C=[[0,-.78,.68,6.62],[.05,-.8,.68,6.6],[.12,-1.3,.63,6.22],[.165,-1.82,.62,6.11],[.2,-2.6,.66,6.05],[.27,-15,3.6,1],[.36,-31,5.5,-27],[.48,-42,8,4],[.6,-27,13,40],[.72,-5,10,58],[.85,6,6,50],[.94,2,3.2,54],[1,0,.2,62]];
const T=[[0,-6,.52,6.2],[.05,-6,.5,6.1],[.12,-8,.2,5],[.165,-11,0,3.6],[.2,-14,.2,1],[.27,-5,.8,-13],[.36,0,0,-3],[.48,0,0,0],[.6,0,0,-4],[.72,0,-1,-14],[.85,0,-2,-30],[.94,0,-.6,-45],[1,0,1,-60]];
export const at=(t,port)=>{let c=cr(C,t),g=cr(T,t);const o=ss(.19,.34,t);if(port){const m=1+o*.95;c=c.map(v=>v*m);const q=1-ss(.03,.15,t);const w=[-1.95,.62+.42*q,6.1],d=w.map((v,i)=>v-c[i]),l=5/Math.hypot(...d);g=g.map((v,i)=>v*(1-q)+(c[i]+d[i]*l)*q);}
 const alt=2850*(1-ss(.46,.93,t))+5.4+.0,S=26000*t;return{t,c,g,fov:port?62-o*4:52-o*10,alt,S,tod:ss(.34,.8,t),shade:ss(0,.05,t)};};
