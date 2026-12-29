# Gera src/gen_fonts.h: fontes pixel (OFL) rasterizadas no tamanho nativo, 1 bit por pixel
from PIL import Image, ImageDraw, ImageFont
import os
R=os.path.join(os.path.dirname(__file__),"..")
chars="".join(chr(c) for c in range(32,127))+"áàâãäéêëíîïóôõöúüûçñÁÀÂÃÄÉÊËÍÎÏÓÔÕÖÚÜÛÇÑ¡¿ºª–—…·×•«»“”‘’°±½¼"
fonts=[("body","jersey-10",1400/75),("small","silkscreen",8),("head","jacquard-12",21),("title","jacquard-24",43)]
out=["// gerado por tools/mkfonts.py","#pragma once","struct GenGlyph{int cp;short x,y,w,h,ox,oy,adv;};","struct GenFont{const char*name;int texW,texH,ascent,lineH;const GenGlyph*g;int n;const unsigned char*bits;};"]
tab=[]
for key,file,size in fonts:
    f=ImageFont.truetype(f"{R}/third_party/fonts/{file}.ttf",size)
    asc,desc=f.getmetrics(); W=512; x=y=rowh=0; gl=[]; im=Image.new("1",(W,2048),0)
    for ch in chars:
        c=Image.new("1",(100,100),0); d=ImageDraw.Draw(c); d.fontmode="1"; d.text((20,20),ch,font=f,fill=1)
        bb=c.getbbox(); adv=round(f.getlength(ch))
        if not bb: gl.append((ord(ch),0,0,0,0,0,0,adv)); continue
        g=c.crop(bb); w,h=g.size
        if x+w+1>W: x=0; y+=rowh+1; rowh=0
        im.paste(g,(x,y)); gl.append((ord(ch),x,y,w,h,bb[0]-20,bb[1]-20,adv)); x+=w+1; rowh=max(rowh,h)
    H=y+rowh+1; im=im.crop((0,0,W,H)); b=im.tobytes()
    out.append(f"static const GenGlyph gf_{key}_g[]={{"+",".join("{%d,%d,%d,%d,%d,%d,%d,%d}"%g for g in gl)+"};")
    out.append(f"static const unsigned char gf_{key}_b[]={{"+",".join(str(v) for v in b)+"};")
    tab.append(f'{{"{key}",{W},{H},{asc},{asc+desc},gf_{key}_g,{len(gl)},gf_{key}_b}}'); print(key,W,H,"asc",asc,"desc",desc,len(b))
out.append("static const GenFont genFonts[]={"+",".join(tab)+"};")
open(f"{R}/src/gen_fonts.h","w").write("\n".join(out)+"\n")
