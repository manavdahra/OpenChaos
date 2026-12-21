"""Draws the word POLICE, mirrored like in the game texture."""
from texlib import *
S=4;N=256
Y,X=np.mgrid[0:N*S,0:N*S].astype(float);X=(X+.5)/S;Y=(Y+.5)/S     # 256 space
def seg(U,V,a,b):
    a=np.array(a,float);b=np.array(b,float);d=b-a;k=np.clip(((U-a[0])*d[0]+(V-a[1])*d[1])/max(d@d,1e-9),0,1)
    return np.maximum(np.abs(U-a[0]-k*d[0]),np.abs(V-a[1]-k*d[1]))
def ring(U,V,x0,x1,y0,y1,r,w):     # rounded box outline
    cx,cy=(x0+x1)/2,(y0+y1)/2;qx=np.abs(U-cx)-(x1-x0)/2+r;qy=np.abs(V-cy)-(y1-y0)/2+r
    d=np.hypot(np.maximum(qx,0),np.maximum(qy,0))+np.minimum(np.maximum(qx,qy),0)-r
    return np.abs(d)-w
def draw(img,L,R,T,B,l1,l2,lw,col,bg):
    """L,R,T,B: box of the letters; l1,l2: rows of the two lines; mirrored like the original"""
    U=R-X;V=Y-T;H=B-T;w=2.8;W=R-L                                    # half stroke
    adv=np.array([1,1,.9,.42,1,.9]);gap=3.0;cw=(W-5*gap)/adv.sum();x=0;d=np.full(X.shape,9e9)
    for c,k in zip('POLICE',adv):
        a,b=x+w,x+k*cw-w;t0,m,bt=w,H/2,H-w;x+=k*cw+gap
        if c=='P': e=np.minimum(seg(U,V,(a,t0),(a,bt))-w,ring(U,V,a,b,t0,m+1.5,4,w))
        if c=='O': e=ring(U,V,a,b,t0,bt,5,w)
        if c=='L': e=np.minimum(seg(U,V,(a,t0),(a,bt)),seg(U,V,(a,bt),(b,bt)))-w
        if c=='I': e=seg(U,V,((a+b)/2,t0),((a+b)/2,bt))-w
        if c=='C': e=np.maximum(ring(U,V,a,b,t0,bt,5,w),-np.maximum((a+b)/2-U,np.abs(V-m)-H*.2))
        if c=='E': e=np.minimum.reduce([seg(U,V,(a,t0),(a,bt)),seg(U,V,(a,t0),(b,t0)),seg(U,V,(a,m),(b-1.5,m)),seg(U,V,(a,bt),(b,bt))])-w
        d=np.minimum(d,e)
    for l in(l1,l2): d=np.minimum(d,np.maximum(np.abs(Y-l)-lw,np.maximum(L-X,X-R)))
    m=np.clip(.5-d/1.2,0,1).reshape(N,S,N,S).mean((1,3))[...,None]
    return bg*(1-m)+col*m
