import struct,glob,re,subprocess,cv2
for K,N in(('w',108),('m',64)):
    rd=lambda i:open(f'{K}/{i:03d}.webp','rb').read()
    g=[[i for i in range(N) if i%4==0],[i for i in range(N) if i%4==2],[i for i in range(N) if i%4==1],[i for i in range(N) if i%4==3]]
    for n,l in enumerate(g):
        b=[rd(i) for i in l];open(f'out/film/{K}{n}.bin','wb').write(struct.pack('<H',len(l))+b''.join(struct.pack('<HI',i,len(x)) for i,x in zip(l,b))+b''.join(b))
    open(f'out/film/{K}0.webp','wb').write(rd(0));open(f'out/film/{K}1.webp','wb').write(rd(40 if K=='w' else 26))
ids={int(x) for x in re.findall(r'im:(\d+)',open('src/data.js').read())}|{int(x) for x in re.findall(r'top\((\d+),',open('build.mjs').read())}
for i in ids:
    cv2.imwrite(f'out/img/s{i}.webp',cv2.imread(f'w/{i:03d}.webp') if not glob.glob(f'film/p{i:03d}.png') else cv2.imread(f'w/{i:03d}.webp'),[1,1] and [cv2.IMWRITE_WEBP_QUALITY,72])
print(subprocess.getoutput('du -h out/film/*; du -ch out/img/* | tail -1'))
