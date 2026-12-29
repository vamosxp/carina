# sky.py <out.jpg> - draws app/sky.jpg: the Milky Way unrolled, one turn across and
# joining at its ends, 800 px high, stored as sqrt(light / 3). Needs numpy, scipy, Pillow.
import numpy as np,sys
from PIL import Image
from scipy.ndimage import gaussian_filter,zoom
r=np.random.default_rng(11); W,H=6144,800; full=6283.
def noise(sx,sy,o,p,ridge=False):
    a=np.zeros((H,W),np.float32);amp=1;t=0
    for i in range(o):
        nx,ny=int(sx*2**i),int(sy*2**i)+3
        n=r.random((ny,nx)); pad=4; n=np.hstack([n[:,-pad:],n,n[:,:pad]])
        k=W/nx; z=zoom(n,(H/(ny-2),k),order=3,grid_mode=True,mode='nearest')[:H,int(pad*k):int(pad*k)+W]
        if ridge: z=(1-np.abs(2*z-1))**2
        a+=amp*z;t+=amp;amp*=p
    return a/t if ridge else (a-a.min())/(a.max()-a.min())
y,x=np.mgrid[0:H,0:W].astype(np.float32); v=(y-H/2)/.923
SX=full/1920
w=noise(int(3*SX),1.6,7,.55); v=v+(w-.5)*170
c1=noise(int(6*SX),3,7,.55); c2=noise(int(11*SX),5,6,.6); r1=noise(int(5*SX),2.4,6,.6,1); r2=noise(int(9*SX),4.4,6,.6,1)
wid=185; band=np.exp(-(v/wid)**2); core=np.exp(-(v/115)**2)
depth=2.9*np.exp(-((v+14+90*(c1-.5))/62)**2)*np.clip(r1*1.5-.12,0,2)+1.7*np.exp(-(v/170)**2)*np.clip(r2-.34,0,1)*1.7
seen=lambda k:np.exp(-k*depth)
glow=band*(.16+.95*c2**1.5)*.62+core*(.55+.7*c2)*.85
rgb=np.dstack([(glow*g*.62+core*cw*.36)*seen(k) for g,k,cw in ((.74,.80,1.12),(.62,1.0,.80),(.80,1.22,.62))])
X=(x/W)*full
for px,py,q,a in ((250,60,130,.5),(1150,-70,95,.42),(1900,40,70,.35),(2700,-40,120,.45),(3600,70,90,.4),(4500,-60,130,.5),(5400,20,80,.4)):
    dx=(X-px+full/2)%full-full/2; rgb+=((np.exp(-(dx/q)**2-((v-py)/(q*.66))**2)*np.clip(c2*1.5-.25,0,1))*seen(.4))[...,None]*np.array([.62,.09,.27])*a
edge=np.clip(np.minimum(y,H-1-y)/70,0,1); edge=edge*edge*(3-2*edge)
def stars(n,lo,hi,dens,size):
    L=np.zeros((H,W,3),np.float32); m=n*6; sx=r.integers(0,W,m); sy=r.integers(0,H,m); ok=np.nonzero(r.random(m)<dens[sy,sx])[0][:n]; sx,sy=sx[ok],sy[ok]
    b=lo*(hi/lo)**(r.random(len(sx))**3.2); t=r.random(len(sx))[:,None]; np.add.at(L,(sy,sx),b[:,None]*((1-t)*np.array([.72,.84,1])+t*np.array([1,.9,.76])))
    return np.dstack([gaussian_filter(L[...,i],size,mode='wrap')*(2*np.pi*size*size) for i in range(3)])
rgb+=stars(60000,.05,.6,np.clip(band*seen(.9),0,1),.6)+stars(1500,.3,1.6,np.clip(band*.8,0,1),.8)
rgb*=edge[...,None]
Image.fromarray((np.sqrt(np.clip(rgb/3,0,1))*255).astype('uint8')).save(sys.argv[1],quality=88,optimize=True)
