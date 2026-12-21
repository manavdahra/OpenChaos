"""Shared helpers: read .txc and .png, write .png, resize, keep the original colours."""
import struct,sys,zlib
import numpy as np
def load(path):
    """All texture pages of a .txc file of the game: {page: RGBA array}"""
    f=open(path,'rb').read(); n,=struct.unpack_from('<I',f,0)
    off=struct.unpack_from('<%dI'%n,f,4); ln=struct.unpack_from('<%dI'%n,f,4+4*n)
    out={}
    for i in range(min(n,1408)):
        if not off[i]: continue
        w=np.frombuffer(f[off[i]:off[i]+(ln[i]//2)*2],'<u2')
        if w[0]==0xffff:
            a,W,H,t=map(int,w[1:5]); m=w[5:5+t]; bits=1
            while t>(1<<bits): bits+=1
            s=w[5+t:].astype('>u2').tobytes(); b=np.unpackbits(np.frombuffer(s,'u1'))
            need=W*H*bits; b=np.pad(b,(0,max(0,need-len(b))))[:need].reshape(-1,bits)
            p=m[np.minimum(b.dot(1<<np.arange(bits)[::-1]),t-1)]
        else:
            a,W,H=map(int,w[:3]); p=w[3:3+W*H]
        p=p.astype(int)
        if a: r,g,b_,al=[((p>>s)&15)*17 for s in(8,4,0,12)]
        else: r=((p>>11)&31)*255//31;g=((p>>5)&63)*255//63;b_=(p&31)*255//31;al=0*p+255
        out[i]=np.stack([r,g,b_,al],-1).reshape(H,W,4).astype('u1')
    return out
def png(path,a):
    a=np.ascontiguousarray(a[...,:3]);h,w=a.shape[:2]
    raw=b''.join(b'\0'+a[y].tobytes() for y in range(h))
    c=lambda t,d:struct.pack('>I',len(d))+t+d+struct.pack('>I',zlib.crc32(t+d))
    open(path,'wb').write(b'\x89PNG\r\n\x1a\n'+c(b'IHDR',struct.pack('>IIBBBBB',w,h,8,2,0,0,0))+c(b'IDAT',zlib.compress(raw))+c(b'IEND',b''))
def rd(fn):
    b=open(fn,'rb').read();o=8;d=b''
    while o<len(b):
        n,=struct.unpack('>I',b[o:o+4]);t=b[o+4:o+8]
        if t==b'IHDR': w,h,bd,ct,_,_,il=struct.unpack('>IIBBBBB',b[o+8:o+21])
        if t==b'IDAT': d+=b[o+8:o+8+n]
        o+=12+n
    c={2:3,6:4}[ct];assert bd==8 and not il;d=zlib.decompress(d);s=w*c;prev=[0]*s;out=[]
    for y in range(h):
        f=d[y*(s+1)];r=list(d[y*(s+1)+1:(y+1)*(s+1)])
        for i in range(s):
            a=r[i-c] if i>=c else 0;u=prev[i];q=prev[i-c] if i>=c else 0
            if f==1:r[i]=(r[i]+a)&255
            elif f==2:r[i]=(r[i]+u)&255
            elif f==3:r[i]=(r[i]+(a+u)//2)&255
            elif f==4:
                e=a+u-q;pa,pb,pc=abs(e-a),abs(e-u),abs(e-q)
                r[i]=(r[i]+(a if pa<=pb and pa<=pc else u if pb<=pc else q))&255
        out.append(r);prev=r
    return np.array(out,np.uint8).reshape(h,w,c)
def kern(n,s,fn,r):
    W=np.zeros((n*s,n))
    for i in range(n*s):
        x=(i+.5)/s-.5;b=int(np.floor(x))
        for j in range(b-r+1,b+r+1): W[i,min(max(j,0),n-1)]+=fn(x-j)
    return W/W.sum(1,keepdims=True)
tri=lambda x:max(0,1-abs(x))
lan=lambda x:np.sinc(x)*np.sinc(x/3) if abs(x)<3 else 0
def rs(a,s,fn,r):
    W=kern(a.shape[0],s,fn,r);return np.einsum('ijc,lj->ilc',np.einsum('ij,jkc->ikc',W,a),W,optimize=True)
def box(e,r=5):
    p=np.pad(e,((r,r),(r,r),(0,0)),'edge');n=e.shape[0]
    return sum(p[i:i+n,j:j+n] for i in range(2*r+1) for j in range(2*r+1))/(2*r+1)**2
def fix(x,a,r=5):
    n=a.shape[0]
    for _ in range(2): x=(x+rs(box(a-x.reshape(n,4,n,4,3).mean((1,3)),r),4,tri,1)).clip(0,255)
    return x
