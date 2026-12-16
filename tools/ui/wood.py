"""Procedural walnut for the panel's wood (tools/ui/build-ui/woodtex.jpg). Needs numpy and Pillow."""
import numpy as np
import os
from PIL import Image, ImageFilter
OUT=os.path.join(os.path.dirname(os.path.abspath(__file__)),'build-ui'); os.makedirs(OUT,exist_ok=True)
rng=np.random.default_rng(7)
W,H=3200,1400
def noise(sx,sy,seed):
    r=np.random.default_rng(seed); g=r.random((H//sy+2,W//sx+2)).astype(np.float32)
    im=Image.fromarray((g*255).astype(np.uint8)).resize((W,H),Image.BICUBIC)
    return np.asarray(im,np.float32)/255
n=0.6*noise(900,180,1)+0.3*noise(400,60,2)+0.1*noise(120,20,3)
y=np.arange(H)[:,None].astype(np.float32); x=np.arange(W)[None,:].astype(np.float32)
phase=y*0.06 + n*9 + 2.5*np.sin(x/900+y/400)
rings=(np.sin(phase)+1)/2
rings=rings**4
fine=noise(900,2,5)*0.6+noise(200,1,6)*0.4
fine=np.asarray(Image.fromarray((fine*255).astype(np.uint8)).filter(ImageFilter.GaussianBlur(0.6)),np.float32)/255
v=0.45*rings+0.3*fine+0.25*noise(700,150,9)
light=np.array([150,88,52],np.float32); dark=np.array([72,38,20],np.float32)
img=dark+(light-dark)*(1-v[...,None])
pores=(noise(3,1,11)>0.93)[...,None]*-18
img=np.clip(img+pores,0,255).astype(np.uint8)
Image.fromarray(img).filter(ImageFilter.GaussianBlur(0.5)).save(os.path.join(OUT,'woodtex.jpg'),quality=88)
