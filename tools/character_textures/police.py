"""Sharper textures of the police officer (tracker task 142). See README.md."""
import os,sys
from letters import *
P=[1210,1211,1232]+list(range(1253,1260));PAD=16      # texture pages; file number = page - 1152
MODELS=['realesrgan-x4plus','realesr-animevideov3']

def prepare(game,work):
    t=load(os.path.join(game,'clumps','mission2.txc'));os.makedirs(work+'/in',exist_ok=True)
    for p in P: png('%s/in/%d.png'%(work,p),np.pad(t[p][...,:3],((PAD,PAD),(PAD,PAD),(0,0)),'reflect'))
    for m in MODELS: os.makedirs('%s/out/%s'%(work,m),exist_ok=True)

def build(game,work):
    t=load(os.path.join(game,'clumps','mission2.txc'));A={}
    def crop(m,p):
        n=t[p].shape[0];s=4*PAD;return rd('%s/out/%s/%d.png'%(work,m,p))[...,:3][s:s+4*n,s:s+4*n].astype(float)
    for p in P:
        a=t[p][...,:3].astype(float);x4,an=(crop(m,p) for m in MODELS)
        if p in(1232,1259): x=an                      # boots, hands: the other model invents cracks
        elif p in(1210,1211): x=.65*an+.35*x4          # face, head: x4plus alone looks far angrier
        else: x=x4
        if p==1256:                                   # lettering on the back: remove it, sharpen, draw it again
            bg=a.copy();k=np.linspace(0,1,15)[:,None,None];c=slice(20,47)
            bg[24:39,c]=a[23:25,c].mean(0)*(1-k)+a[38:40,c].mean(0)*k
            m=np.zeros((256,256));m[96:156,78:190]=1
            m=box(m[...,None],4);x=x*(1-m)+rs(bg,4,lan,3)*m
            x=fix(x,bg);x=draw(x,84,184,111,141,105.5,146.5,2.0,np.array([232,220,48.]),x)
            A[p]=x;continue
        x=fix(x,a);A[p]=x
        assert abs(x.mean((0,1))-a.mean((0,1))).max()<2,(p,x.mean((0,1))-a.mean((0,1)))
    os.makedirs(work+'/people2',exist_ok=True)
    for p,x in A.items():
        n=x.shape[0];h=bytearray(18);h[2]=2;h[12],h[13]=n&255,n>>8;h[14],h[15]=n&255,n>>8;h[16]=24
        with open('%s/people2/tex%03d.tga'%(work,p-1152),'wb') as f: f.write(bytes(h)+np.rint(x).astype(np.uint8)[::-1,:,::-1].tobytes())
    print('written:',work+'/people2')

if __name__=='__main__':
    if len(sys.argv)!=4 or sys.argv[1] not in('prepare','build'): sys.exit('usage: police.py prepare|build GAME_FOLDER WORK_FOLDER')
    {'prepare':prepare,'build':build}[sys.argv[1]](sys.argv[2],sys.argv[3])
