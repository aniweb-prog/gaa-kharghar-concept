import sys,glob,cv2,numpy as np
bg,fg,out,q=sys.argv[1:5]
for f in sorted(glob.glob(fg+'*.png')):
    n=f[-7:-4];b=cv2.imread(f'{bg}{n}.ppm');a=cv2.imread(f,-1)
    m=a[:,:,3:4].astype(np.uint16);o=((a[:,:,:3]*m+b*(255-m))/255).astype(np.uint8) if 1 else b
    cv2.imwrite(f'{out}{n}.webp',o,[cv2.IMWRITE_WEBP_QUALITY,int(q)])
