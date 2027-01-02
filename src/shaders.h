#pragma once
// GLSL 330
static const char* GL_COMMON = R"GLSL(#version 330 core
uniform mat4 uVP; uniform float uTime; uniform vec3 uR, uF, uUp; uniform vec4 uCam; // ur, vr, W, H
uniform float uS0; uniform sampler2D uCells;
const float ZR = 128.0;
float h21(vec2 p){ uvec2 q=uvec2(ivec2(floor(p))+ivec2(40000)); uint n=q.x*1597334677u^q.y*3812015801u; n^=n>>15; n*=2246822519u; n^=n>>13; return float(n&0xFFFFFFu)/16777215.0; }
float vn(vec2 p){ vec2 i=floor(p),f=fract(p); f=f*f*(3.-2.*f); return mix(mix(h21(i),h21(i+vec2(1,0)),f.x),mix(h21(i+vec2(0,1)),h21(i+vec2(1,1)),f.x),f.y); }
float fb(vec2 p){ return vn(p)*.55+vn(p*2.1+7.3)*.3+vn(p*4.3+3.1)*.15; }
float bayer(vec2 p){ ivec2 i=ivec2(p)&3; int m[16]=int[16](0,8,2,10,12,4,14,6,3,11,1,9,15,7,13,5); return (float(m[i.y*4+i.x])+.5)/16.; }
vec4 cellAt(ivec2 c){ return texelFetch(uCells, c&127, 0); }
float cellTop(ivec2 c){ return cellAt(c).g*255./12.; }
vec3 worldPos(vec2 fc, float d){ float rr=(fc.x-uCam.z*.5+uCam.x)/16.; float q=((uCam.w-fc.y)-uCam.w*.5+uCam.y)/12.; float s=-(d*2.-1.)*ZR+uS0; return uR*rr+uF*((s+q)*.5)+vec3(0,(s-q)*.5,0); }
float sOf(float d){ return -(d*2.-1.)*ZR+uS0; }
vec2 windOff(vec2 p, vec2 dir, float amp){ float g=vn(p*.09-dir*uTime*.55)*1.3; float s=sin(uTime*2.1+p.x*.7+p.y*.9)*.45+sin(uTime*3.7+p.x*1.7-p.y)*.2; return dir*(g*g*1.1+s*.35*(0.4+g))*amp; }
vec3 matiz(float h){ return clamp(abs(fract(h+vec3(0.,.6667,.3333))*6.-3.)-1.,0.,1.); }
float vn3(vec3 p){ float z=floor(p.z), f=fract(p.z); f=f*f*(3.-2.*f); return mix(vn(p.xy+z*19.7),vn(p.xy+z*19.7+19.7),f); }
// peles animadas dos metais (Vtx.layer >= 200, ver enum Pele em data.h): p = posicao local, fr = quanto a face olha para a camera, s = semente
vec4 pele(vec4 c, uint k, vec3 p, float fr, float s){
  if(c.a>.93) return c; float t=uTime; vec3 q=floor(p*26.)/26.; float l=dot(c.rgb,vec3(.30,.52,.18));
  if(k==1u){ float h=floor((q.y*1.5+q.x*1.1-q.z*.9+fr*.55+s+t*.10)*12.)/12.; c.rgb=mix(c.rgb,matiz(h)*(.42+l*.85)+.10,.80); c.a=max(c.a,.16+.22*step(.86,fract(q.y*1.3-q.x*.8+t*.45+s))); }
  else if(k==2u){ float a=vn3(q*4.5+vec3(s*7.,t*.12,0.)), b=vn3(q*7.+vec3(3.1,-t*.16,s*5.)); vec3 g=mix(vec3(.10,.05,.32),vec3(.44,.12,.70),smoothstep(.25,.62,a)); g=mix(g,vec3(1.,.40,.80),smoothstep(.52,.80,b)*.85); g=mix(g,vec3(.25,.62,1.),smoothstep(.60,.86,a)*.75); float st=h21(floor(p.xy*30.+p.z*21.)+s*91.); float tw=step(.945,st)*(.55+.55*sin(t*3.+st*400.)); c.rgb=g*(.70+l*.9)+max(tw,0.); c.a=max(c.a,.36+max(tw,0.)*.5); }
  else if(k==3u){ float a=abs(vn3(q*6.+s*9.)-.5), b=abs(vn3(q*11.+4.7+s*5.)-.5); float f=max(smoothstep(.095,.02,a),smoothstep(.065,.015,b)*.8); float pu=.74+.26*sin(t*2.1+q.y*5.+s*6.); vec3 lava=mix(vec3(1.,.26,.04),vec3(1.,.86,.36),f*f); c.rgb=mix(c.rgb*.66,lava,f*pu); c.a=max(c.a*.45,f*pu*.92); }
  else if(k==4u){ float w=sin(q.x*7.+q.z*6.+sin(q.y*4.+t*.9+s*6.)*1.4+t*.7); float v=fract(q.y*.9+w*.16+t*.10+s); vec3 g=mix(vec3(.10,.95,.62),vec3(.16,.70,1.),smoothstep(.2,.5,v)); g=mix(g,vec3(.74,.34,1.),smoothstep(.55,.85,v)); g=mix(g,vec3(.10,.95,.62),smoothstep(.9,1.,v)); c.rgb=g*(.40+l*.60+.28*smoothstep(.2,1.,w)); c.a=max(c.a,.32+.38*smoothstep(.1,1.,w)); }
  else if(k==5u){ float w=fract(q.y*1.15+abs(q.x)*.35+abs(q.z)*.35-t*.55+s); float f=smoothstep(.0,.12,w)*smoothstep(.42,.14,w); c.rgb=mix(c.rgb,c.rgb*1.3+vec3(.20),f); c.a=max(c.a,.18+f*.62); }
  else if(k==6u){ float r=max(smoothstep(.62,.10,fr)*.9,smoothstep(.24,.55,l)), a=vn3(q*6.+vec3(0.,t*.35,s*8.)); vec3 b=vec3(.05,.03,.11)+vec3(.12,.03,.26)*smoothstep(.5,.8,a); vec3 e=mix(vec3(.44,.20,1.),vec3(.94,.56,1.),a); c.rgb=mix(b,e,r); c.a=r*(.42+.30*sin(t*2.4+q.y*7.+s*6.)); }
  else if(k==7u){ float h=floor((fr*1.1+q.y*.7+q.x*.5+s+t*.04)*9.)/9.; c.rgb=mix(c.rgb,matiz(h)*.36+.64,.58)*(.70+.40*l+.12*fr); }
  else if(k==8u){ float a=abs(vn3(q*5.5+s*9.)-.5); float f=smoothstep(.060,.02,a)*step(.40,vn3(q*3.+7.)); float sp=step(.955,h21(floor(p.xy*28.+p.z*17.)+s*31.)); c.rgb=mix(c.rgb,vec3(1.,.80,.34)*(.66+.6*fr),max(f,sp)); c.a=max(c.a,sp*(.35+.35*sin(t*2.6+p.y*30.))); }
  else if(k==9u){ float w=fract(q.y*.8+q.x*.5+q.z*.3-t*.34+s); float f=smoothstep(.0,.06,w)*smoothstep(.24,.08,w); c.rgb=mix(c.rgb,vec3(1.,.97,.84),f*.85); c.a=max(c.a,.22+f*.70); }
  else if(k==10u){ float d=length(q.xy-vec2(.10,.20))+vn3(q*3.+s*6.)*.55+q.z*.4; float b=fract(d*5.5); float f=step(.5,b)*.55+step(.82,b)*.45; c.rgb=mix(c.rgb*.70,c.rgb*1.20+vec3(.17),f); }
  else if(k==11u){ float a=abs(vn3(q*5.+s*9.)-.5); float f=smoothstep(.080,.02,a); float pu=.5+.5*sin(t*1.7-q.y*6.+s*6.); c.rgb=mix(c.rgb*.76,vec3(.72,1.,.36),f*(.45+.55*pu)); c.a=max(c.a*.55,f*(.25+.65*pu)); }
  else if(k==12u||k==15u){ vec2 u=vec2(q.x+q.z*.7,q.y)*8.; vec2 g=floor(u), f2=fract(u); float r=h21(g+floor(s*37.)); float ln=(r<.5?step(abs(f2.x-.5),.17):step(abs(f2.y-.5),.17))*step(.16,r)*step(r,.90); float gl=smoothstep(.30,.0,fract(g.y*.09+g.x*.05-t*.32+r*.25)); vec3 o=k==12u?vec3(1.,.80,.36):vec3(.62,.94,1.); c.rgb=mix(c.rgb,o*(.62+.6*gl),ln); c.a=max(c.a,ln*(.24+.70*gl)); }
  else if(k==13u){ float a=vn3(q*5.+vec3(0.,-t*.8,s*8.)); float f=smoothstep(.35,.72,a); c.rgb=mix(c.rgb*.72,c.rgb*1.1+vec3(.24,.29,.32),f); c.a=max(c.a,.26+.45*f); }
  else if(k==14u){ float a=vn3(vec3(q.x*6.,q.y*3.2+t*.35,q.z*6.)+s*7.); float f=smoothstep(.55,.61,a); c.rgb=mix(c.rgb,vec3(.86,.90,.98)*(.55+.55*fr),f); }
  return c; }
)GLSL";

static const char* VS_PROP = R"GLSL(
layout(location=0) in vec3 aPos; layout(location=1) in vec3 aNrm; layout(location=2) in uint aBone; layout(location=3) in vec4 aCol; layout(location=4) in vec2 aUV; layout(location=5) in vec2 aCard; layout(location=6) in uvec2 aLF;
#ifdef SKIN
uniform vec4 uB[96]; uniform vec4 uTint; uniform vec4 uMisc; uniform vec4 uExtra; // misc: flash, em, freeze, fade
#else
layout(location=7) in vec4 iPos; layout(location=8) in vec4 iMisc; layout(location=9) in vec4 iTint; layout(location=10) in vec4 iEx;
#endif
uniform vec4 uWind; uniform vec4 uPush[16]; uniform int uNPush;
out vec3 vN; out vec4 vCol; out vec2 vUV; flat out uvec2 vLF; out vec3 vW; out vec3 vL; flat out vec4 vX; flat out vec3 vO; flat out float vT;
uniform vec4 uCut;
void main(){
  vec3 p=aPos, n=aNrm; float sc=1.; vT=-900.;
#ifdef SKIN
  int b=int(aBone)*3; vec4 h=vec4(p,1.); p=vec3(dot(uB[b],h),dot(uB[b+1],h),dot(uB[b+2],h)); n=vec3(dot(uB[b].xyz,n),dot(uB[b+1].xyz,n),dot(uB[b+2].xyz,n)); sc=length(vec3(uB[b].x,uB[b+1].x,uB[b+2].x));
  vCol=vec4(aCol.rgb*uTint.rgb,aCol.a); vX=vec4(uMisc.x,uMisc.y,uMisc.z,uMisc.w); vO=vec3(uB[0].w,uB[1].w,uB[2].w);
#else
  p*=vec3(iMisc.x,iMisc.y,iMisc.x); float c=cos(iPos.w),s=sin(iPos.w); p=vec3(c*p.x+s*p.z,p.y,-s*p.x+c*p.z); n=vec3(c*n.x+s*n.z,n.y,-s*n.x+c*n.z); sc=iMisc.x;
  float sw=float(aLF.y>>4)/15.; vec3 o=iPos.xyz; 
  if(sw>0.){ vec2 w=windOff(o.xz+p.xz*.35,uWind.xy,uWind.z); p.xz+=w*sw*.32; p.y-=dot(w,w)*sw*.03;
    p.xz+=vec2(sin(uTime*2.7+p.x*3.+p.y*2.+o.x),cos(uTime*2.3+p.z*3.+o.z))*sw*.035*uWind.z; }
  if(iMisc.z>0.){ p.x+=sin(uTime*55.+p.y*3.)*iMisc.z*.09*min(p.y,1.5); }
  p+=o; vCol=vec4(aCol.rgb*iTint.rgb,aCol.a); vX=vec4(iMisc.w,iEx.x,iEx.z,iTint.a); vO=o; if(iEx.w>0.) vT=iEx.w>.998?900.:clamp(dot(o,uF)+o.y+iEx.w*12.75-uCut.w,-400.,400.); /* profundidade do objeto inteiro em relacao ao heroi (900 = objeto baixo): o mundo tem 2304 de lado, valor absoluto passava do 900 */
#endif
  if((aLF.y&8u)!=0u) p+=(uR*aCard.x+uUp*aCard.y)/32.*sc;
  vN=n; vUV=aUV; vLF=aLF; vW=p; vL=aPos; gl_Position=uVP*vec4(p,1.);
}
)GLSL";
static const char* FS_PROP = R"GLSL(
in vec3 vN; in vec4 vCol; in vec2 vUV; flat in uvec2 vLF; in vec3 vW; in vec3 vL; flat in vec4 vX; flat in vec3 vO; flat in float vT;
uniform sampler2DArray uMat; uniform sampler2D uCards; uniform float uNight; uniform vec4 uCut; uniform float uCutY; uniform float uSnow; uniform float uGhost;
layout(location=0) out vec4 o0; layout(location=1) out vec4 o1;
void main(){
  vec4 c=vCol; uint m=vLF.y&7u;
#ifndef SHADOWPASS
  float by=bayer(gl_FragCoord.xy);
  float fd=vX.w; bool baixo=vT>800.; if(fd<.995 && by>fd) discard;
  if(uCut.z>0.){ float t=dot(vW,uF)+vW.y-uCut.w, y=vW.y-uCutY; bool ob=vT>-800.&&!baixo, fr=ob&&vT>1.1; /* arvore a frente some inteira; a de tras so perde o pedaco sobre o heroi */
    if(y>.35 && t>(fr?.2:1.1) && !(baixo && t>y*2.+.1)){ vec2 d=(gl_FragCoord.xy-uCut.xy)/uCut.z; float r=length(d); if(by>(ob&&!fr?smoothstep(.30,.50,r):smoothstep(.66,1.,r))) discard; } }
  if(uGhost>0. && by>uGhost) discard;
#endif
  if((vLF.y&8u)!=0u){ vec4 t=texture(uCards,vUV); if(t.a<.5) discard; c.rgb*=t.r*1.9+.05; }
  else if(vLF.x>0u && vLF.x<200u){ vec3 t=texture(uMat,vec3(vUV/64.,float(vLF.x))).rgb; c.rgb*=t*2.; }
#ifndef SHADOWPASS
  vec3 n=normalize(vN); if(dot(n,uF+vec3(0,1,0))<0.) n=-n;
  if(vLF.x>=200u){ float s=0.;
#ifndef SKIN
    s=h21(floor(vO.xz)+3.);
#endif
    c=pele(c,vLF.x-200u,vL,clamp(dot(n,normalize(uF+vec3(0,1,0))),0.,1.),s); }
  float e=c.a; if(m==4u) e*=uNight; else if(m!=7u) e*=mix(.58,1.,uNight); e=max(e,vX.y);
  if(uSnow>0. && n.y>.45 && m!=3u && m!=4u){ float k=step(1.-uSnow*(n.y-.2),vn(floor(vW.xz*8.)*.4)*.5+.35); c.rgb=mix(c.rgb,vec3(.86,.9,.98),k); }
  c.rgb=mix(c.rgb,vec3(.62,.85,1.)*(.55+.45*dot(c.rgb,vec3(.4))),vX.z*.75);
  c.rgb=mix(c.rgb,vec3(1.),clamp(vX.x,0.,1.)); e=max(e,vX.x*.8);
  o0=vec4(c.rgb,e); o1=vec4(n*.5+.5,(float(m)+.5)/8.);
#endif
}
)GLSL";

static const char* VS_TERR = R"GLSL(
layout(location=0) in vec3 aPos; layout(location=1) in vec3 aNrm; layout(location=2) in uint aKind; layout(location=3) in uvec4 aM; layout(location=4) in vec2 aUV; layout(location=5) in ivec2 aCell;
uniform vec2 uBack0, uBack1; uniform float uBackT;
out vec3 vN; out vec3 vW; flat out uint vK; flat out uvec4 vM; out vec2 vUV; out float vDark; flat out ivec2 vC;
float should(vec2 dir, ivec2 c, float H, bool bl){ for(int d=1;d<=4;d++){ ivec2 q=c+ivec2(round(dir*float(d))); vec4 k=cellAt(q); if(k.b*255.<128. && (!bl||(k.r*255.>39.5&&k.r*255.<127.5))) { return min(H,float(d)-(bl?.52:.66)); } } return H; }
void main(){
  vec3 p=aPos; vK=aKind; vM=aM; vUV=aUV; vN=aNrm; vC=aCell; vDark=float(aM.z)/255.;
  if(aKind>=2u && aM.w>0u){ // parede natural: aM.w = altura*24; base = y - altura
    float H=float(aM.w)/24.; bool bl=aM.x>=101u&&aM.x<128u; float h0=should(uBack0,aCell,H,bl); float h1=uBackT>0.?should(uBack1,aCell,H,bl):h0; float hh=mix(h0,h1,uBackT);
    p.y+=(hh-H)*aUV.y; // aUV.y = altura relativa do vertice (0..1)
  }
  vW=p; gl_Position=uVP*vec4(p,1.);
}
)GLSL";
static const char* FS_TERR = R"GLSL(
in vec3 vN; in vec3 vW; flat in uint vK; flat in uvec4 vM; in vec2 vUV; in float vDark; flat in ivec2 vC;
uniform sampler2DArray uTiles; uniform float uRank[176]; uniform vec3 uMasm; uniform vec3 uTinta[64]; uniform vec4 uCut; uniform float uCutY; uniform float uSnow,uWet;
layout(location=0) out vec4 o0; layout(location=1) out vec4 o1;
const float RKM[16]=float[16](6.1,8.3, 9.1,44., 42.,45., 9.5,12.1, 6.7,43., 41.,46., 24.5,6.9, 6.3,47.);
float RK(int g){ return g<176?uRank[g]:(g>=184&&g<200?RKM[g-184]:5.); } /* a ordem dos pisos das masmorras mora aqui: a tabela de fora ja encheu */
vec4 tile(int layer, ivec2 t){ vec4 c=texelFetch(uTiles, ivec3(((t.x%64)+64)%64,t.y-48*int(floor(float(t.y)/48.)),layer),0) /* resto de numero negativo muda de placa para placa: conta com floor */; if(layer>=184) c.rgb*=uMasm; return c; }
int typeAt(ivec2 tx, float lvl, int own){ if(RK(own)>=40.) return own; vec2 tc=(vec2(tx)+.5)/vec2(16.,12.); float a=vn(vec2(tx)*.23), b=vn(vec2(tx)*.23+31.7); vec2 w=tc+(vec2(a,b)-.5)*.85+(vec2(h21(vec2(tx)),h21(vec2(tx)+9.))-.5)*.16; ivec2 c=ivec2(floor(w)); vec4 k=cellAt(c); if(k.b*255.>=128.||abs(k.g*255./12.-lvl)>.3) return own; int t=int(k.r*255.+.5); if(RK(t)>=40.) return own; return t; }
void main(){
#ifndef SHADOWPASS
  float by=bayer(gl_FragCoord.xy);
  if(uCut.z>0.){ float t=dot(vW,uF)+vW.y; if(t>uCut.w+1.1 && vW.y>uCutY+.45){ vec2 d=(gl_FragCoord.xy-uCut.xy)/uCut.z; if(by>smoothstep(.66,1.,length(d))) discard; } }
  vec3 n=normalize(vN); vec4 c; float e=0.; float mc=0.; ivec2 tx=ivec2(floor(vW.xz*vec2(16.,12.)+.001));
  if(vK==0u){
    float lvl=vW.y; int own=int(vM.x); int t=typeAt(tx,lvl,own); c=tile(t,tx); if(vM.w>0u) c.rgb*=uTinta[vM.w]; if(vM.y>0u) c.rgb*=mix(vec3(1.),uTinta[vM.y],vDark);
    float r0=RK(t); int tn=typeAt(tx+ivec2(0,-1),lvl,own), ts=typeAt(tx+ivec2(0,1),lvl,own), te=typeAt(tx+ivec2(1,0),lvl,own), tw=typeAt(tx+ivec2(-1,0),lvl,own);
    if(tn!=t && RK(tn)>r0) c.rgb*=.66; else if(ts!=t && RK(ts)<r0) c.rgb*=.78; else if((te!=t&&RK(te)<r0)||(tw!=t&&RK(tw)<r0)) c.rgb*=.86; else if(ts!=t && RK(ts)>r0) c.rgb*=1.1;
    float big=fb(vec2(tx)/vec2(16.,12.)*.11); float mid=vn(vec2(tx)/vec2(16.,12.)*.6+5.); if(r0>20.){ c.rgb*=mix(vec3(.86,.9,.95),vec3(1.14,1.06,.92),big); c.rgb*=.93+.14*floor(mid*3.)/2.; } else c.rgb*=.92+.16*big;
    if(uSnow>0.){ float k=step(1.-uSnow,vn(vec2(tx)*.13)*.6+h21(vec2(tx))*.4); c.rgb=mix(c.rgb,vec3(.84,.89,.97),k*step(.5,n.y)); }
    float wet=uWet*(.75+.25*mid); c.rgb*=1.-.28*wet; e=c.a<.99?(1.-c.a)*2.:0.;
  } else if(vK==1u){
    ivec2 s=ivec2(floor(vUV)); float fr=2.5+3.5*h21(vec2(s.x,vC.x*7+vC.y))+1.5*sin(float(s.x)*.9); 
    if(float(s.y)<fr && RK(int(vM.x))>20.){ c=tile(int(vM.x),ivec2(s.x,s.y)); c.rgb*=float(s.y)>fr-1.2?.6:.88; } else { c=tile(int(vM.y),s); if(float(s.y)<fr+1.2 && RK(int(vM.x))>20.) c.rgb*=.62; }
    if(uSnow>0.&&float(s.y)<2.+2.*h21(vec2(s.x,3.))) c.rgb=mix(c.rgb,vec3(.84,.89,.97),step(.3,uSnow));
    e=c.a<.99?(1.-c.a)*2.:0.;
  } else if(vK==2u){
    c=tile(int(vM.x),tx); c.rgb*=mix(1.,.10,vDark); e=c.a<.99?(1.-c.a)*2.*(1.-vDark):0.;
  } else {
    ivec2 s=ivec2(floor(vec2(vUV.x, vW.y*-12.))); c=tile(int(vM.y),s); c.rgb*=mix(1.,.08,vDark); e=c.a<.99?(1.-c.a)*2.*(1.-vDark):0.;
  }
  o0=vec4(c.rgb,min(e,1.)); o1=vec4(n*.5+.5,(mc+.5)/8.);
#endif
}
)GLSL";

static const char* VS_GRASS = R"GLSL(
layout(location=0) in vec2 aQ; layout(location=1) in vec3 iP; layout(location=2) in uvec4 iA; layout(location=3) in vec4 iC;
uniform vec4 uWind; uniform vec4 uPush[16]; uniform int uNPush;
out vec2 vUV; out vec3 vC; out float vT; flat out float vE; out vec3 vW;
void main(){
  float w=float(iA.y)/16., h=float(iA.z)/16.; vec3 p=iP+uR*(aQ.x-.5)*w; float t=aQ.y;
  vec2 wd=windOff(iP.xz,uWind.xy,uWind.z); vec2 off=wd*.30*h;
  for(int i=0;i<uNPush;i++){ vec2 d=iP.xz-uPush[i].xz; float l=length(d); float r=uPush[i].w; if(l<r && abs(iP.y-uPush[i].y)<1.5) off+=d/max(l,.05)*(1.-l/r)*.55; }
  p+=uUp*t*h; p.xz+=off*t; p.y-=dot(off,off)*.35*t; 
  float idx=float(iA.x); vUV=vec2((mod(idx,16.)+aQ.x)/16.,(floor(idx/16.)+1.-aQ.y)/16.); if((iA.w&1u)!=0u) vUV.x=(mod(idx,16.)+1.-aQ.x)/16.;
  vec3 c=iC.rgb; float md=floor(iC.a*255.+.5);
  vec2 g=floor(iP.xz*vec2(16.,12.))/vec2(16.,12.);
  if(md==1.){ float big=fb(g*.11), mid=vn(g*.6+5.); c*=mix(vec3(.86,.9,.95),vec3(1.14,1.06,.92),big)*(.93+.14*floor(mid*3.)/2.); }
  vC=c; vT=t; vE=md==2.?1.:(md==3.?-1.:0.); vW=p; gl_Position=uVP*vec4(p,1.);
}
)GLSL";
static const char* FS_GRASS = R"GLSL(
in vec2 vUV; in vec3 vC; in float vT; flat in float vE; in vec3 vW; uniform sampler2D uCards; uniform float uSnow;
layout(location=0) out vec4 o0; layout(location=1) out vec4 o1;
void main(){ vec4 t=texture(uCards,vUV); if(t.a<.5) discard; vec3 c; float e=0.;
  if(vE>.5){ c=(t.g>.5?vC:vec3(.22,.24,.22))*(t.r*1.6+.1); e=t.g>.5?t.r*.55:0.; } else if(vE<-.5){ c=(t.g>.5?vC:vec3(.36,.46,.24))*(t.r*1.9+.05); } else { c=vC*(mix(t.r,.50,.38)*1.9+.05); }
  if(uSnow>0.) c=mix(c,vec3(.84,.89,.97),step(1.05-uSnow*.8,vT));
  o0=vec4(c,e); o1=vec4(.5,1.,.5,6.5/8.); }
)GLSL";

static const char* VS_FULL = R"GLSL(
out vec2 vUV; void main(){ vec2 p=vec2((gl_VertexID<<1)&2,gl_VertexID&2); vUV=p; gl_Position=vec4(p*2.-1.,0.,1.); }
)GLSL";
static const char* FS_SUN = R"GLSL(
in vec2 vUV; out vec4 o; uniform sampler2D uG0,uG1,uDepth; uniform sampler2DShadow uShadow; uniform mat4 uLVP; uniform vec3 uSun,uSunCol,uAmbS,uAmbG; uniform float uShadowK,uCloud; uniform vec2 uCloudOff; uniform float uCave; uniform vec4 uCut;
float occ(vec3 P, vec3 n){ // oclusao pelas celulas vizinhas
  ivec2 c=ivec2(floor(P.xz+n.xz*.06)); vec2 f=P.xz+n.xz*.06-vec2(c); float a=1.; float y=P.y+.12;
  float e=step(y,cellTop(c+ivec2(1,0))-.05), w=step(y,cellTop(c+ivec2(-1,0))-.05), s=step(y,cellTop(c+ivec2(0,1))-.05), t=step(y,cellTop(c+ivec2(0,-1))-.05);
  float r=.55; a*=1.-e*.42*smoothstep(1.-r,1.,f.x); a*=1.-w*.42*smoothstep(r,0.,f.x); a*=1.-s*.3*smoothstep(1.-r,1.,f.y); a*=1.-t*.5*smoothstep(r,0.,f.y);
  if(e+t<.5) a*=1.-step(y,cellTop(c+ivec2(1,-1))-.05)*.35*smoothstep(r,0.,length(vec2(1.-f.x,f.y))); if(w+t<.5) a*=1.-step(y,cellTop(c+ivec2(-1,-1))-.05)*.35*smoothstep(r,0.,length(f)); 
  return a; }
void main(){
  ivec2 px=ivec2(gl_FragCoord.xy); float d=texelFetch(uDepth,px,0).r; if(d>=1.){ o=vec4(0); return; }
  vec4 g1=texelFetch(uG1,px,0); vec3 n=normalize(g1.xyz*2.-1.); float m=floor(g1.a*8.); vec3 P=worldPos(gl_FragCoord.xy,d);
  float ao=m==1.?1.:occ(P,n); vec3 L=mix(uAmbG,uAmbS,n.y*.5+.5)*ao; float sp=0.;
  if(uShadowK>0.){
    float nl=dot(n,uSun); if(m==1.) nl=nl*.45+.45; else if(m==6.) nl=max(uSun.y,.35)*.95; else if(m==3.) nl=nl*.75+.2; nl=max(nl,0.);
    vec3 Q=P+n*.07+uSun*.05; vec4 s=uLVP*vec4(Q,1.); vec3 u=s.xyz*.5+.5; float sh=0.; 
    vec2 ts=1./vec2(textureSize(uShadow,0)); 
    if(u.x>0.&&u.x<1.&&u.y>0.&&u.y<1.){ sh=texture(uShadow,vec3(u.xy,u.z-.0009)); if(m==1.||m==6.){ sh=(sh+texture(uShadow,vec3(u.xy+ts*vec2(2.,1.),u.z-.0012))+texture(uShadow,vec3(u.xy+ts*vec2(-1.,2.),u.z-.0012)))/3.; } } else sh=1.;
    float cl=1.; if(uCloud>0.){ float k=fb((floor(P.xz*4.)/4.)*.035+uCloudOff); cl=1.-uCloud*smoothstep(.46,.62,k); }
    float q=nl; q=floor(q*4.+.35+ (bayer(gl_FragCoord.xy)-.5)*.35)/4.; q=mix(q,nl,.35);
    if(uCut.z>0.) sh=mix(sh,1.,.52*(1.-smoothstep(.40,1.08,length((gl_FragCoord.xy-uCut.xy)/uCut.z)))); L+=uSunCol*q*mix(1.,sh,uShadowK)*cl; 
    if(m==2.||m==5.){ vec3 V=normalize(uF+vec3(0,1,0)); vec3 hv=normalize(V+uSun); sp=pow(max(dot(n,hv),0.),m==2.?14.:26.)*sh*cl; }
  }
  o=vec4(L,sp);
}
)GLSL";
static const char* VS_LIGHT = R"GLSL(
uniform vec4 uRect; void main(){ vec2 p=vec2(gl_VertexID&1,gl_VertexID>>1); gl_Position=vec4(mix(uRect.xy,uRect.zw,p),0.,1.); }
)GLSL";
static const char* FS_LIGHT = R"GLSL(
out vec4 o; uniform sampler2D uG1,uDepth; uniform vec3 uLP,uLC; uniform float uLR; uniform int uLS;
void main(){
  ivec2 px=ivec2(gl_FragCoord.xy); float d=texelFetch(uDepth,px,0).r; if(d>=1.) discard; vec3 P=worldPos(gl_FragCoord.xy,d); vec3 L=uLP-P; float l=length(L); if(l>uLR) discard;
  vec4 g1=texelFetch(uG1,px,0); vec3 n=g1.xyz*2.-1.; float m=floor(g1.a*8.); float a=1.-l/uLR; a=a*a*(1.+.6*a);
  float nl=dot(n,L/max(l,.01)); if(m==1.) nl=nl*.4+.6; else if(m==6.) nl=.75; else if(m==3.) nl=nl*.65+.4; else nl=nl*.78+.24; nl=max(nl,0.);
  if(nl<=0.) discard; float sh=1.;
  if(uLS>0){ vec3 A=P+n*.1; vec2 dd=uLP.xz-A.xz; float D=length(dd); int N=int(clamp(D*3.,2.,26.)); float j=bayer(gl_FragCoord.xy)*.9; ivec2 lc=ivec2(floor(uLP.xz)); ivec2 pc=ivec2(floor(A.xz));
    for(int i=0;i<N;i++){ float t=(float(i)+j)/float(N); vec3 q=mix(A,uLP,t); ivec2 c=ivec2(floor(q.xz)); if(c==lc||c==pc) continue; float top=cellTop(c); if(q.y<top-.02){ sh*=.0; break; } } }
  vec3 V=normalize(uF+vec3(0,1,0)); float sp=0.; if(m==2.||m==5.){ sp=pow(max(dot(n,normalize(V+L/l)),0.),12.)*a*1.4*max(uLC.r,max(uLC.g,uLC.b))*sh; }
  o=vec4(uLC*a*nl*sh,sp);
}
)GLSL";
static const char* FS_BLOB = R"GLSL(
out vec4 o; uniform sampler2D uG1,uDepth; uniform vec4 uBl; uniform float uBk;
void main(){ ivec2 px=ivec2(gl_FragCoord.xy); float d=texelFetch(uDepth,px,0).r; if(d>=1.) discard; vec3 P=worldPos(gl_FragCoord.xy,d); vec3 n=texelFetch(uG1,px,0).xyz*2.-1.; if(n.y<.6||P.y>uBl.y+.12||P.y<uBl.y-1.2) discard; float r=length(P.xz-uBl.xz)/uBl.w; if(r>1.) discard; float k=(1.-smoothstep(.55,1.,r))*uBk; o=vec4(vec3(1.-k),1.); }
)GLSL";
static const char* FS_RESOLVE = R"GLSL(
in vec2 vUV; out vec4 o; uniform sampler2D uG0,uG1,uDepth,uLight; uniform vec3 uFogC; uniform float uFog,uFogH; uniform vec2 uWindV; uniform vec3 uSunCol,uAmbS; uniform float uCave; uniform float uWet; uniform float uPasso;
float S(ivec2 p){ return sOf(texelFetch(uDepth,clamp(p,ivec2(0),ivec2(uCam.zw)-1),0).r); }
void main(){
  ivec2 px=ivec2(gl_FragCoord.xy); float d=texelFetch(uDepth,px,0).r; if(d>=1.){ o=vec4(.012,.010,.018,1.); return; }
  vec4 g0=texelFetch(uG0,px,0), g1=texelFetch(uG1,px,0); vec3 n=g1.xyz*2.-1.; float m=floor(g1.a*8.); vec4 LL=texelFetch(uLight,px,0); vec3 L=LL.rgb; { float mx=max(L.r,max(L.g,L.b)); if(mx>1.25) L*=(1.25+(mx-1.25)/(1.+(mx-1.25)*1.45))/mx; }
  float lum=max(max(L.r,L.g),max(L.b,.0001)); lum=max(max(L.r,L.g),max(L.b,.0001)); float N=9.; float g=sqrt(lum); float q=floor(g*N+.5+(bayer(gl_FragCoord.xy)-.5)*.55)/N; q=mix(q,g,.35); L*=clamp(q*q/lum,.0,3.);
  vec3 c=g0.rgb*L; { float mc=max(c.r,max(c.g,c.b)); if(mc>.62) c*=(.62+(mc-.62)/(1.+(mc-.62)*2.1))/mc; }
  // contornos
  float s0=S(px); float dm=0.; float near=0.; ivec2 D[4]=ivec2[4](ivec2(0,1),ivec2(1,0),ivec2(0,-1),ivec2(-1,0)); float hi=0.; float e[4];
  for(int i=0;i<4;i++){ ivec2 k=px+D[i]; float s=S(k); float df=s0-s; vec4 k1=texelFetch(uG1,clamp(k,ivec2(0),ivec2(uCam.zw)-1),0); float mk=floor(k1.a*8.); 
    float th=m==1.&&mk==1.?1.3:(m==6.?99.:.24); if(m!=6.&&mk==6.&&m==0.) th=max(th,.6); th*=uPasso; e[i]=smoothstep(th,th*1.5,df);
    if(abs(df)<.24*uPasso && m!=1. && m!=6.){ vec3 nn=k1.xyz*2.-1.; float up=n.y-nn.y; if(i==2||i==0) hi=max(hi,smoothstep(.25,.6,up)); else hi=max(hi,.6*smoothstep(.25,.6,abs(n.x-nn.x))*step(.0,n.y-nn.y+.01)); } }
  dm=max(max(e[0],e[1]),max(e[2],e[3]));
  if((m==0.||m==2.||m==5.)&&dm>.5){ // peca fina (cabo, lamina, galho): o lado da luz fica aceso, so o outro escurece
    float r2=s0-S(px+ivec2(2,0)), l2=s0-S(px-ivec2(2,0)), d2=s0-S(px-ivec2(0,2)); float hx=max(e[1],e[3]), hy=max(e[0],e[2]);
    if(e[1]>.5&&e[3]>.5) hx=.40; else if(e[3]>.5&&r2>.24*uPasso) hx=.0;
    if(e[0]>.5&&e[2]>.5) hy=.40; else if(e[0]>.5&&d2>.24*uPasso) hy=.0;
    dm=max(hx,hy); }
  float ek=m==1.?.62:(m==3.?.36:.44); c=mix(c,c*ek*vec3(.94,.9,1.08),dm); c*=1.+hi*(uPasso>1.5?.15:.32)*(1.-dm);
  c+=LL.a*vec3(1.,.95,.85)*(m==5.?1.0:.62)*(.35+g0.rgb*.65);
  c+=g0.rgb*g0.a*g0.a*1.35; 
  if(uFog>0.){ vec3 P=worldPos(gl_FragCoord.xy,d); float base=cellTop(ivec2(floor(P.xz)))-0.; vec4 ck=cellAt(ivec2(floor(P.xz))); if(ck.b*255.>=128.) base=P.y; float hy=max(P.y-min(base,P.y),0.); vec2 w=floor(P.xz*8.)/8.; float f=fb(w*.16+uWindV*uTime*.10)*.65+fb(w*.42-uWindV*uTime*.17+4.)*.35; f=smoothstep(.30,.78,f)*exp(-hy/uFogH)*uFog; f=floor(f*10.+bayer(gl_FragCoord.xy)*.9)/10.; vec3 fl=uFogC*(uAmbS*1.1+uSunCol*.45+LL.rgb*.55); c=mix(c,fl,clamp(f,0.,.86)); }
  o=vec4(c,1.);
}
)GLSL";
static const char* VS_WATER = R"GLSL(
layout(location=0) in vec3 aPos; layout(location=1) in vec2 aFlow; layout(location=2) in uvec4 aK; out vec3 vW; out vec2 vF; flat out uvec4 vK; out float vShore; out float vTom;
void main(){ vW=aPos; vF=aFlow; vK=aK; vShore=float(aK.z)/255.; vTom=float(aK.w)/255.; gl_Position=uVP*vec4(aPos,1.); }
)GLSL";
static const char* FS_WATER = R"GLSL(
in vec3 vW; in vec2 vF; flat in uvec4 vK; in float vShore; in float vTom; out vec4 o; uniform sampler2D uScene,uDepth,uLight; uniform vec3 uSky,uDeep,uSunCol,uAmbS,uSun; uniform float uNight,uRain; uniform vec2 uWindV; uniform vec4 uRip[24]; uniform int uNRip;
float S(ivec2 p){ return sOf(texelFetch(uDepth,p,0).r); }
void main(){
  ivec2 px=ivec2(gl_FragCoord.xy); float sw=dot(vW,uF)+vW.y; float sd=S(px); if(sd>sw+.02) discard;
  vec2 q=floor(vW.xz*vec2(16.,12.))/vec2(16.,12.); vec3 li=texelFetch(uLight,px,0).rgb; vec3 amb=uAmbS*1.0+uSunCol*.55; uint kd=vK.x;
  if(vK.y==1u){ // queda d'agua
    float x=floor((dot(vW.xz,uR.xz))*16.); float y=floor(vW.y*12.+uTime*26.); float n=h21(vec2(x,floor(y/7.)))*.6+h21(vec2(floor(x/2.),floor(y/11.)))*.4; vec3 c=mix(uDeep*2.2,vec3(.75,.88,.95),step(.45,n)*.6+.25); if(kd==1u) c=mix(vec3(.55,.10,.03),vec3(1.2,.55,.12),n); else c*=amb; if(kd==2u) c*=vec3(.55,.75,.35); o=vec4(c,1.); return; }
  if(kd==1u){ float t0=uTime; // lava
    vec2 p=q*.55+vec2(uTime*.05,uTime*.03); float n=fb(p+fb(p*1.7-uTime*.06)*1.2); float cr=smoothstep(.42,.60,n); cr=floor(cr*4.+bayer(gl_FragCoord.xy)*.8)/4.; vec3 c=mix(vec3(.17,.035,.03),vec3(.95,.23,.035),cr); float ho=smoothstep(.60,.74,n); ho=floor(ho*3.+bayer(gl_FragCoord.xy)*.8)/3.; c=mix(c,vec3(1.18,.60,.13),ho); float ed=vShore+(vn(q*3.+t0*.2)-.5)*.35; if(ed>.80) c=vec3(1.25,.72,.20); else if(ed>.62) c=mix(c,vec3(1.0,.32,.05),.6); o=vec4(c,1.); return; }
  vec3 P0=worldPos(gl_FragCoord.xy,texelFetch(uDepth,px,0).r); float th=max(vW.y-P0.y,0.);
  if(kd==5u){ // mar de nuvens das Ilhas Partidas
    vec2 p=q*vec2(.105,.15)+uWindV*uTime*.016+vec2(uTime*.010,uTime*.003); float a0=fb(p*1.9-uTime*.014), n=fb(p+a0*.9), m=fb(p*3.1+vec2(-uTime*.026,uTime*.012)), n2=fb(p+vec2(-.07,.11)+a0*.9); float v=n*.78+m*.34; v=floor(v*9.+bayer(gl_FragCoord.xy)*.85)/9.;
    vec3 c=mix(vec3(.085,.125,.235),vec3(.265,.345,.480),smoothstep(.30,.48,v)); c=mix(c,vec3(.475,.525,.615),smoothstep(.47,.66,v)); float bo=clamp((n-n2)*7.,-1.,1.); bo=floor(bo*3.+bayer(gl_FragCoord.xy)*.6)/3.; vec3 lz=amb*1.02+li*.55; c*=1.+bo*.26; c*=lz; c+=uSunCol*vec3(.40,.25,.10)*max(bo,0.)*smoothstep(.40,.62,v)*.40;
    float nb=vShore+(m-.5)*.9; c=mix(c,vec3(.50,.55,.64)*lz,clamp(smoothstep(.55,1.05,nb)*.42,0.,1.)); float al=clamp(smoothstep(-.10,.85,th+(m-.5)*.8),.30,1.); c=mix(texelFetch(uScene,px,0).rgb,c,al); o=vec4(c,1.); return; }
  vec2 fl=vF; float t=uTime; vec2 mv=length(fl)>.01?fl*t*1.2:uWindV*t*.25;
  float a=vn(q*vec2(1.6,2.6)-mv*1.3+vec2(t*.21,0.)), b=vn(q*vec2(2.3,3.7)+vec2(-t*.33,t*.12)-mv), r=a+b-1.;
  float rip=0.; for(int i=0;i<uNRip;i++){ float l=length(q-uRip[i].xy); float w=uRip[i].z*2.2; if(l<w+.2){ rip+=smoothstep(.14,.0,abs(l-w))*(1.-uRip[i].z)*uRip[i].w; } }
  if(uRain>0.){ vec2 cc=floor(q*1.7); float ph=h21(cc)*7.; float tt=fract(t*.9+ph); vec2 ce=(cc+.3+.4*vec2(h21(cc+3.),h21(cc+5.)))/1.7; float l=length(q-ce); rip+=smoothstep(.09,.0,abs(l-tt*.42))*(1.-tt)*uRain; }
  ivec2 of=ivec2(round(vec2(r*2.6+rip*2.,b*1.4-.7))); ivec2 qx=clamp(px+of,ivec2(0),ivec2(uCam.zw)-1); if(S(qx)>sw+.02) qx=px; vec3 un=texelFetch(uScene,qx,0).rgb;
  vec3 deep=uDeep; float ab=1.35; if(kd==2u){ deep=vec3(.10,.13,.05); ab=4.; } else if(kd==3u){ deep=vec3(.13,.05,.28); ab=2.; } else if(kd==4u){ deep=vec3(.30,.03,.05); ab=4.; } float tom=kd>1u?smoothstep(0.,1.,vTom+(vn(q*.9)-.5)*.5*(1.-abs(vTom*2.-1.))):1.; deep=mix(uDeep,deep,tom); ab=mix(1.35,ab,tom);
  vec3 body=deep*(amb*1.35+li*.6); float dk=1.-exp(-th*ab); vec3 c=mix(un*mix(vec3(1.),vec3(.72,.95,1.02),min(th*2.,1.)),body,clamp(dk,0.,.93));
  // reflexo em espaco de tela
  vec3 rf=uSky*(amb*.75+.06); float hit=0.; int ox=int(round(r*2.2+rip*3.)); for(int i=1;i<=46;i++){ ivec2 k=px+ivec2(ox,i*3+int(bayer(gl_FragCoord.xy)*2.)); if(k.y>=int(uCam.w)||k.x<0||k.x>=int(uCam.z)) break; float sk=S(k); if(sk>sw+.04){ if(sk<sw+7.){ rf=texelFetch(uScene,k,0).rgb*.86; hit=1.; } break; } }
  float fr=kd==2u?.18:.36; if(hit>.5) fr+=.12; c=mix(c,rf,fr);
  // cristas, brilho e espuma
  float cr=step(.44,r); c+=cr*uSky*amb*.16; float gl=step(.985,h21(floor(q*vec2(16.,12.)/vec2(2.,1.))+floor(t*3.)))*step(.12,r); c+=gl*(uSunCol*1.1+uSky*uNight*.35);
  c+=rip*(amb*.45+.06); float fw=vShore+(.5-vn(q*3.1+vec2(t*.35,-t*.2)))*.34+sin(t*1.1+vn(q*.7)*6.)*.05; float fe=smoothstep(.98,1.02,fw), fl2=smoothstep(.84,.88,fw)*step(.50,vn(q*vec2(5.3,7.1)+vec2(-t*.45,t*.3))), f2=smoothstep(.70,.72,fw)*(1.-smoothstep(.76,.78,fw)); if(kd==0u) c=mix(c,vec3(.72,.84,.88)*min(amb*.92+li*.6,vec3(1.02)),max(max(fe*.62,fl2*.34),f2*.20));
  if(kd==3u){ float st=step(.992,h21(floor(q*vec2(16.,12.)))); c+=tom*st*vec3(.8,.7,1.2)*(.6+.6*sin(t*2.+q.x*9.)); }
  if(kd==2u){ float bb=vn(q*2.7+vec2(t*.05)); c=mix(c,vec3(.20,.27,.08)*(amb+li*.6),step(.66,bb)*.75*tom); }
  o=vec4(c,1.);
}
)GLSL";
static const char* VS_PART = R"GLSL(
layout(location=0) in vec2 aQ; layout(location=1) in vec4 iP; layout(location=2) in vec4 iC; layout(location=3) in uvec4 iT; layout(location=4) in vec2 iS;
out vec2 vQ; out vec4 vC; flat out uvec4 vT; out vec3 vW;
void main(){ float s=iP.w/32.; float a=float(iT.w)/255.*6.2831853; vec2 q=(aQ*2.-1.)*iS; vec2 r=vec2(cos(a)*q.x-sin(a)*q.y,sin(a)*q.x+cos(a)*q.y); vec3 p=iP.xyz; vQ=aQ*2.-1.; vC=iC; vT=iT; vW=p;
  vec4 c=uVP*vec4(p,1.); vec2 pxc=floor((c.xy*.5+.5)*uCam.zw)+.0; if(iP.w<3.5){ c.xy=(pxc+ .5*fract(iP.w*.5+.001)*0.)/uCam.zw*2.-1.; } c.xy+=r*iP.w/uCam.zw; gl_Position=c; }
)GLSL";
static const char* FS_PART = R"GLSL(
in vec2 vQ; in vec4 vC; flat in uvec4 vT; in vec3 vW; out vec4 o; uniform sampler2D uLight; uniform vec3 uAmbS,uSunCol; uniform sampler2D uCards;
void main(){ float a=vC.a; vec3 c=vC.rgb; float l=length(vQ); uint t=vT.x&15u; 
  if(t==1u){ if(l>1.) discard; float k=1.-l; k=k*k; k=floor(k*7.+bayer(gl_FragCoord.xy)*.9)/7.; a*=k; }
  else if(t==2u){ float k=smoothstep(.22,.0,abs(l-.8)); if(k<=.05) discard; a*=k; }
  else if(t==3u){ if(abs(vQ.x)+abs(vQ.y)*1.6>1.) discard; c*=vQ.y>0.?1.1:.8; }
  else if(t==4u){ if(min(abs(vQ.x),abs(vQ.y))>.16+.2*(1.-l)) discard; }
  else if(t==5u){ if(l>1.) discard; if(bayer(gl_FragCoord.xy)>a*(1.35-l*.6)) discard; a=1.; c*=.86+.22*step(.1,vQ.y-vQ.x*.3); }
  else if(t==6u){ if(abs(vQ.x)>.9) discard; a*=.4+.6*(vQ.y*.5+.5); }
  else if(t==8u){ vec2 q=vec2(vQ.x*1.18,vQ.y*1.18+.12); float h=q.x*q.x+q.y*q.y-.72; if(h*h*h-q.x*q.x*q.y*q.y*q.y>0.) discard; c*=vQ.y>.15&&vQ.x<-.1?1.35:vQ.y<-.3?.78:1.; }
  else if(t==9u){ float w=.66*sqrt(max(0.,1.-vQ.y*vQ.y))*(.66+.34*vQ.y); if(abs(vQ.x)>w||(vQ.y>.6&&abs(vQ.x)<(vQ.y-.6)*.7)) discard; c*=abs(vQ.x)<w*.45?1.16:.84; }
  else if(t==10u){ float k=abs(fract(atan(vQ.y,vQ.x)/1.04720+.5)-.5)*1.0472*l; if(l>1.||!(k<.13||(abs(l-.62)<.12&&k<.30))) discard; }
  else if(t==11u){ int R[16]=int[16](31213,23415,29847,11962,24429,18863,31597,22189,30030,19418,14827,27502,23213,31143,11626,21866); ivec2 g=ivec2(clamp(floor((vQ*.5+.5)*vec2(3.,5.)),vec2(0.),vec2(2.,4.))); if(((R[int(vT.x>>4u)]>>(g.y*3+g.x))&1)==0) discard; }
  else if(t==12u){ float w=.36*sqrt(max(0.,1.-vQ.y*vQ.y)); if(abs(vQ.x)>w) discard; c*=abs(vQ.x)<.07?.70:fract(vQ.y*3.+abs(vQ.x)*2.)<.25?.86:1.12; }
  else if(t==13u){ if(l>1.) discard; float hl=step(length(vQ-vec2(-.36,.38)),.24); a*=max(max(smoothstep(.62,.92,l)*.85,hl),.12); c=mix(c,vec3(1.),hl*.8); }
  else if(t==14u){ float w=.50*(1.-vQ.y*vQ.y); if(abs(vQ.x)>w) discard; c*=abs(vQ.x)<.10?.72:vQ.x>0.?1.14:.92; }
  else if(t==15u){ vec2 b=vec2(vQ.x,vQ.y+.22)/vec2(.86,.52); if(length(b)<1.) c*=(fract(vQ.x*2.1+.35)<.42)?.18:1.; else if(min(length((vQ-vec2(-.18,.50))/vec2(.30,.42)),length((vQ-vec2(.30,.44))/vec2(.26,.36)))<1.) c=vec3(.92,.96,1.); else discard; }
  if(vT.y>0u){ vec3 L=texelFetch(uLight,ivec2(gl_FragCoord.xy),0).rgb; c*=min(max(L,(uAmbS+uSunCol*.5)*.8),vec3(1.6)); }
  if(vT.z>0u){ o=vec4(c*a*(float(vT.z)/64.),0.); } else o=vec4(c*a,a); }
)GLSL";
static const char* VS_FX = R"GLSL(
layout(location=0) in vec3 aPos; layout(location=1) in vec4 aCol; out vec4 vC; void main(){ vC=aCol; gl_Position=uVP*vec4(aPos,1.); }
)GLSL";
static const char* FS_FX = R"GLSL(
in vec4 vC; out vec4 o; void main(){ float m=max(vC.r,max(vC.g,vC.b)); float q=m>0.?floor(m*8.+bayer(gl_FragCoord.xy)*.8)/8./m:0.; o=vec4(vC.rgb*q,vC.a); }
)GLSL";
static const char* FS_BLOOM = R"GLSL(
in vec2 vUV; out vec4 o; uniform sampler2D uT; uniform vec2 uD; uniform int uMode;
void main(){ vec2 t=1./vec2(textureSize(uT,0)); if(uMode==0){ vec3 c=vec3(0); for(int i=0;i<4;i++){ vec2 k=vec2((i&1)*2-1,(i>>1)*2-1)*.5; vec3 s=min(texture(uT,vUV+k*t).rgb,vec3(3.)); float l=max(s.r,max(s.g,s.b)); c+=s*smoothstep(.72,1.25,l); } o=vec4(c*.25,1.); return; }
  if(uMode==2){ vec3 c=vec3(0); for(int i=0;i<4;i++){ vec2 k=vec2((i&1)*2-1,(i>>1)*2-1)*.5; c+=texture(uT,vUV+k*t).rgb; } o=vec4(c*.25,1.); return; }
  vec3 c=texture(uT,vUV).rgb*.227; float w[4]=float[4](.194,.121,.054,.016); for(int i=0;i<4;i++){ vec2 k=uD*t*(float(i)+1.); c+=(texture(uT,vUV+k).rgb+texture(uT,vUV-k).rgb)*w[i]; } o=vec4(c,1.); }
)GLSL";
static const char* FS_FINAL = R"GLSL(
in vec2 vUV; out vec4 o; uniform sampler2D uScene,uB1,uB2,uB3; uniform vec4 uBlit; uniform float uGam,uBloom,uSat,uCon,uExp,uVig,uHurt,uFlash,uFade,uDesat,uDof,uWarp; uniform vec3 uTL,uTH,uFlashC; uniform vec2 uWin;
void main(){
  vec2 lp=vUV*uWin/uBlit.z+uBlit.xy; if(uWarp>0.) lp+=vec2(sin(lp.y*.09+uTime*3.),cos(lp.x*.08+uTime*2.6))*uWarp*3.; vec2 q0=lp-.5, uv=uBlit.w>0.?(floor(q0)+.5+clamp((fract(q0)-.5)*uBlit.z+.5,0.,1.))/uCam.zw:(floor(lp)+.5)/uCam.zw, ub=lp/uCam.zw; 
  vec3 c=texture(uScene,uv).rgb; float ed=abs(vUV.y-.5)*2.; float df=uDof*smoothstep(.62,1.,ed); if(df>0.){ vec3 s=vec3(0); float w=0.; for(int i=0;i<12;i++){ float a=float(i)*2.4; float r=sqrt(float(i)+.5)*.62*df; vec2 k=vec2(cos(a),sin(a))*r; s+=texture(uScene,(floor(lp+k)+.5)/uCam.zw).rgb; w+=1.; } c=mix(c,s/w,smoothstep(0.,.35,df)); }
  vec3 b=texture(uB1,ub).rgb*.55+texture(uB2,ub).rgb*.75+texture(uB3,ub).rgb*.95; c+=b*uBloom; c*=uExp; 
  c=c/(1.+max(vec3(0.),c-.72)*.62); float l=dot(c,vec3(.299,.587,.114)); c=mix(vec3(l),c,uSat*(1.-uDesat)); c=(c-.42)*uCon+.42; c=max(c,vec3(0.)); c*=mix(uTL,uTH,smoothstep(.05,.75,l));
  vec2 vv=(vUV-.5)*vec2(1.05,1.15); float v=dot(vv,vv); c*=1.-uVig*smoothstep(.10,.62,v); c=mix(c,vec3(.55,.03,.05),uHurt*smoothstep(.12,.55,v)); c=pow(max(c,vec3(0.)),vec3(uGam)); c=mix(c,uFlashC,uFlash); c*=1.-uFade; o=vec4(c+(h21(gl_FragCoord.xy)-.5)/255.,1.); }
)GLSL";
static const char* VS_ICON = R"GLSL(
layout(location=0) in vec3 aPos; layout(location=1) in vec3 aNrm; layout(location=3) in vec4 aCol; layout(location=4) in vec2 aUV; layout(location=5) in vec2 aCard; layout(location=6) in uvec2 aLF; uniform mat4 uIM; uniform float uIS;
out vec3 vN; out vec4 vC; out vec2 vUV; out vec3 vL; flat out uvec2 vLF; void main(){ vL=aPos; vec4 p=uIM*vec4(aPos,1.); float k=length(uIM[0].xyz); if((aLF.y&8u)!=0u) p.xy+=aCard/32.*k; vN=mat3(uIM)*aNrm; vC=aCol; vUV=aUV; vLF=aLF; gl_Position=vec4(p.xy,-p.z*.2,1.); }
)GLSL";
static const char* FS_ICON = R"GLSL(
in vec3 vN; in vec4 vC; in vec2 vUV; in vec3 vL; flat in uvec2 vLF; uniform sampler2DArray uMat; uniform sampler2D uCards; uniform vec4 uTint; layout(location=0) out vec4 o0; layout(location=1) out vec4 o1;
void main(){ vec4 c4=vec4(vC.rgb*uTint.rgb,vC.a); vec3 n=normalize(vN); if(n.z<0.) n=-n; if(vLF.x>=200u && (vLF.y&8u)==0u) c4=pele(c4,vLF.x-200u,vL,n.z,.37); vec3 c=c4.rgb; uint m=vLF.y&7u; if((vLF.y&8u)!=0u){ vec4 t=texture(uCards,vUV); if(t.a<.5) discard; c*=t.r*1.9+.05; } else if(vLF.x>0u && vLF.x<200u) c*=texture(uMat,vec3(vUV/64.,float(vLF.x))).rgb*2.;
  vec3 L=normalize(vec3(-.55,.75,.6)); float d=max(dot(n,L),0.); d=floor(d*4.+.5)/4.; vec3 k=c*(vec3(.46,.45,.56)+vec3(.80,.75,.66)*d); if(m==2u||m==5u) k+=pow(max(dot(n,normalize(L+vec3(0,0,1))),0.),12.)*vec3(.55,.52,.46); k=mix(k,c*1.15,min(c4.a*1.2,1.)); o0=vec4(k,1.); o1=vec4(n*.5+.5,gl_FragCoord.z); }
)GLSL";
