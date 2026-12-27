// 线性 HDR 空间。主相机使用左手坐标，Y 轴向上。
cbuffer Params:register(b0) {
 float4 eye,side,top,front; // w: lens,aspect,width,height
 float4 ctrl; // time,background,bloom,exposure
 float4 info; // sample weight, steps, light count, seed
 float4 lamp[16],tone[16];
 float4 origin,base,edge,anim,jitter;
};
Texture3D<float> field:register(t0);
Texture2D tex:register(t1);
Texture2D small:register(t2);
Texture2D mid:register(t3);
Texture2D wide:register(t4);
SamplerState wrapL:register(s0);
SamplerState clampL:register(s1);
static const float PI=3.14159265;
struct Screen{float4 p:SV_POSITION;float2 uv:TEXCOORD;};
Screen screenVS(uint i:SV_VertexID){
 Screen o;o.uv=float2((i<<1)&2,i&2);
 o.p=float4(o.uv*float2(2,-2)+float2(-1,1),0,1);return o;
}
float3 ray(float2 uv){
 float2 xy=(uv-.5+jitter.xy)*float2(2*side.w,-2);
 return normalize(front.xyz*eye.w+side.xyz*xy.x+top.xyz*xy.y);
}
float n(float3 p){return field.SampleLevel(wrapL,(p+.5)/64,0);}
float fb(float3 p){
 return n(p)*.51+n(p*2.04+13)*.265+n(p*4.13-5)*.14+n(p*8.37)*.085;
}
float hash(float2 p){float3 k=frac(p.xyx*float3(.1031,.1030,.0973));k+=dot(k,k.yzx+33.33);return frac((k.x+k.y)*k.z);}
float2 rot(float2 p,float a){float s,c;sincos(a,s,c);return float2(c*p.x-s*p.y,s*p.x+c*p.y);}
float3 sky(float3 d){
 float h=d.y,az=atan2(d.x,d.z);
 float3 p=float3(az*3,h*7,.7);
 float3 color=lerp(float3(.078,.162,.23),float3(.006,.013,.046),saturate(1.6*h+.12));
 float clouds=fb(p*1.83+float3(.012*ctrl.x,0,0));
 color*=.29+1.25*smoothstep(.31,.78,clouds);
 float3 moon=normalize(float3(-.58,.29,1));
 float md=length(d-moon);
 color+=float3(.25,.48,.78)*(.016/(.025+md*md*6)+.6*(1-smoothstep(.044,.047,md)))*smoothstep(.18,.62,clouds);
 float2 star=float2(az,h)*360;
 color+=smoothstep(.996,1,hash(floor(star)))*exp(-20*dot(frac(star)-.5,frac(star)-.5))*smoothstep(.02,.28,h);
 [unroll]for(int i=0;i<3;++i){
  float f=fb(float3(az*(6+i*3),10*i+11,h*2));
  float ridge=.017-.029*i+(f-.32)*(.30-.046*i);
  color=lerp(color,float3(.019,.041,.066)*(1.5-.49*i)*(.66+.5*f),1-smoothstep(ridge-.002,ridge+.002,h));
 }
 float horizon=exp(-abs(h)*17);
 float needle=az*245;
 float lineHeight=.002+.026*hash(floor(needle))*(1-abs(frac(needle)-.5)*2)+.042*(n(float3(az*26,1,7))-.56);
 color*=1-.39*(1-smoothstep(lineHeight-.003,lineHeight+.003,h));
 return lerp(color*.61,float3(.013,.031,.054)*(.77+.45*clouds),horizon);
}
float4 scenePS(Screen input):SV_Target{
 if(ctrl.y>0.5)return float4(0,0,0,ctrl.y>1.5?0:1);
 float3 rd=ray(input.uv);
 if(rd.y>=-.002)return float4(sky(rd),1);
 float t=-eye.y/rd.y;
 float3 p=eye.xyz+rd*t;
 float r=length(p.xz);
 float2 tile=p.xz*float2(1.18,1.5);
 tile+=.024*float2(fb(float3(p.xz*3,2)),fb(float3(p.zx*4,4)));
 tile.x+=.5*floor(tile.y);
 float3 q=float3(p.xz*3,3.4);
 float f=fb(q), grain=n(q*11);
 float2 g=frac(tile)-.5;
 float2 seam=.5-abs(g);
 float m=min(seam.x,seam.y)+.027*(f-.5);
 float fade=saturate(1-t/44);
 float stone=smoothstep(-.008,.035,m);
 float h=hash(floor(tile));
 float3 N=normalize(float3((n(q*1.4)-.5)*.17+(grain-.5)*.115,1,(n(q*2.72+2)-.5)*.16+(n(q*9)-.5)*.07)
     +float3(sign(g.x)*step(seam.x,seam.y),0,sign(g.y)*step(seam.y,seam.x))*.26*(1-stone));
 float3 albedo=float3(.085,.122,.16)*(.19+h*.34+f*.8+grain*.23)*(.31+.69*stone);
 float rim=min(abs(r-3.34),min(abs(r-3.44),abs(r-3.72)));
 float a=atan2(p.z,p.x);
 float ticks=abs(frac(a*30/PI+.5)-.5);
 float engrave=max(1-smoothstep(.009,.024,rim),step(ticks,.03)*step(abs(r-3.58),.1));
 albedo=lerp(albedo,float3(.32,.23,.13)*(.4+grain),engrave);
 float3 c=albedo*(.058+.048*f)+float3(.001,.003,.008)*(.4+f);
 float3 R=reflect(rd,N);
 c+=float3(.011,.026,.043)*pow(saturate(dot(R,normalize(float3(-.45,.4,1)))),18)*(.5+grain)*stone;
 [loop]for(int i=0;i<(int)info.z;++i){
  float3 L=lamp[i].xyz-p;
  float dist2=dot(L,L);
  float3 l=normalize(L);
  float diff=saturate(dot(l,N));
  float spec=pow(saturate(dot(R,l)),24+90*h)*stone;
  float3 light=tone[i].rgb*lamp[i].w;
  c+=light*((albedo*diff*1.52+spec*.61+float3(.008,.009,.011))/(1+.51*dist2));
  float rad=length(L.xz)/tone[i].w;
  float sigil=exp(-95*abs(rad-1.45))+exp(-125*abs(rad-1.52));
  c+=light*sigil*.036*(.35+f);
 }
 float fog=smoothstep(8,25,t);
 c*=.75+.29*grain+.23*(fb(q*.24)-.55);
 return float4(lerp(c,float3(.013,.031,.054)*(.78+.37*fb(float3(rd.x*8,rd.y*19,ctrl.x*.025))),fog),1);
}
// 吸积盘 / 恒星日冕 / 星轨环。anim.w: 0=blackhole, 1=sun, 2=ring; jitter.z: pitch(rad), jitter.w: roll(rad)。
float4 disk(float2 p,float u,float seed,float strength){
 p=rot(p,anim.x+jitter.w-.21);
 float size=.016+smoothstep(.018,.34,u)*(1-smoothstep(.705,.885,u));
 if(anim.w>0.5)size=.04+smoothstep(.01,.24,u)*(1-smoothstep(.82,.98,u));
 p/=size;
 float r=length(p);
 float pAbs=abs(jitter.z);
 float lensAmt=1-smoothstep(0,1.15,pAbs);
 float yScale=lerp(1.0/3.55,1.0,sin(min(pAbs,PI*.5)));
 float squash=1.0/yScale;
 // 恒星日冕核心 (style == "sun")
 if(anim.w>.5 && anim.w<1.5){
  float sphereR=.78;
  float inside=saturate(1-(r/sphereR)*(r/sphereR));
  float z=sqrt(inside);
  float3 N=float3(p/sphereR,z);
  float spin=anim.y*u*1.85;
  float3 sp=float3(N.x*cos(spin)-N.z*sin(spin),N.y,N.x*sin(spin)+N.z*cos(spin));
  float gran=fb(sp*4.4+float3(seed,u*1.4,0));
  float fil=fb(sp*9.8-float3(0,u*2.2,seed));
  float sunspot=smoothstep(.28,.54,gran*.7+fil*.35);
  float limb=pow(z,.62);
  float coreMask=1-smoothstep(sphereR-.035,sphereR+.025,r);
  float3 plasma=lerp(base.rgb*.22,edge.rgb*1.45,sunspot);
  plasma+=float3(1,.92,.72)*pow(saturate(gran*.82+fil*.38),5.2)*1.5*limb;
  float coronaD=max(0,r-sphereR);
  float ang=atan2(p.y,p.x+.00001);
  float rays=fb(float3(cos(ang)*4.4,sin(ang)*4.4,r*2.4-u*1.8+seed));
  float prom=exp(-abs(r-.99-.22*sin(ang*3+u*2.5))*13)*smoothstep(.34,.78,rays);
  float3 halo=lerp(edge.rgb,base.rgb,smoothstep(.0,.88,coronaD))*(exp(-coronaD*4.6)*(.40+1.18*rays)+prom*1.7);
  float3 col=(plasma*coreMask*(.48+.85*limb)+halo*(1-coreMask*.72))*strength;
  return float4(col,saturate((coreMask*.95+exp(-coronaD*4.8)*.32)*min(strength*2.2,1)));
 }
 // 镂空星轨 / 轮盘环 (style == "ring")
 else if(anim.w>=1.5){
  float2 q=p;
  q.y=p.y*squash;
  float d=length(q);
  float a=atan2(q.y,q.x+.00001);
  float w=a+anim.y*u*3.6;
  float2 radDir=float2(cos(w),sin(w));
  float band=fb(float3(radDir*4.2,d*8+seed));
  float rim1=exp(-abs(d-1.32)*28);
  float rim2=exp(-abs(d-1.66)*18);
  float rim3=exp(-abs(d-1.95)*42);
  float tick=pow(abs(cos(w*12)),18)*smoothstep(1.22,1.3,d)*(1-smoothstep(1.74,1.82,d));
  float spoke=pow(abs(cos(w*4)),40)*smoothstep(.52,.65,d)*(1-smoothstep(1.26,1.34,d));
  float arc=smoothstep(.92,1.25,d)*(1-smoothstep(1.75,2.28,d))*(.16+.95*band*band);
  float3 col=(base.rgb*(arc*.75+rim2*.95+spoke*.85)+edge.rgb*(rim1*2.1+rim3*1.2+tick*1.85))*strength;
  float alpha=saturate((rim1*.55+rim2*.32+tick*.42+arc*.18)*min(strength*1.8,1));
  return float4(col,alpha);
 }
 else{
 // 默认引力透镜黑洞 (style == "default")
 float core=1-smoothstep(.736,.757,r);
 float2 q=p;
 q.y=(p.y+.56*lensAmt*exp(-p.x*p.x*.58))*squash;
 float d=length(q);
 float a=atan2(q.y,q.x+.00001);
 float w=a+2.3*log(d+.21)+anim.y*u*6.5/(.4+d*.53);
 float2 radial=float2(cos(w),sin(w));
 float band=fb(float3(radial*3.6,d*7+seed));
 float filament=n(float3(radial*9,d*29+seed+2*band));
 float density=(.036+pow(saturate(band*1.61-.22),3)*2.14)*(.35+filament*1.45);
 float annulus=smoothstep(.48,.91,d)*(1-smoothstep(1.32,2.68,d));
 float frontDisk=lerp(1.,(1-smoothstep(-.36,-.11,p.y))*smoothstep(-.48,.45,q.y+1.2),lensAmt);
 float visible=lerp(1-core,1.,frontDisk);
 float3 hue=lerp(edge.rgb,base.rgb,smoothstep(1.04,2.35,d));
 float3 col=hue*annulus*density*visible*(.32+2*saturate(.52-.37*p.x));
 float lens=abs(r-.765);
 float warp=n(float3(normalize(p+1e-6)*4,r*28+u*3));
 col+=edge.rgb*(exp(-lens*8)*(.3+warp*1.5)+exp(-lens*91)*4)*(1-core);
 col+=hue*(.16+warp)*exp(-abs(r-.9)*8)*saturate(p.y*4)*lensAmt;
 col+=float3(1,.8,.55)*annulus*visible*exp(-abs(d-.99)*6)*density;
 col*=strength;
 return float4(col,saturate(core*min(strength*3,1)+annulus*visible*.39));
 }
}
// 前向体积积分。密度决定消光，温度控制自发光，逐步积累透射率。
float4 fire(float3 ro,float3 rd,float u,float seed,float strength,float2 pixel){
 float f=smoothstep(.01,.27,u);
 float radius=.16+f*1.48+.68*u;
 ro-=float3(0,.16+.62*f+1.46*u*u,0);
 float b=dot(ro,rd),disc=b*b-dot(ro,ro)+radius*radius;
 if(disc<=0)return 0;
 float reach=sqrt(disc),dt=2*reach/info.y;
 float t=max(-b-reach,0)+dt*hash(floor(pixel));
 float3 sum=0;float tr=1;
 [loop]for(int i=0;i<(int)info.y;++i){
  float3 v=(ro+t*rd);float3 x=v/radius;
  if(v.y+(.16+.62*f+1.46*u*u)+origin.y/origin.w>0){
   float3 q=x*3.4+float3(seed,-u*3.7,seed*.43);
   float turbulence=fb(q+1.05*n(q*.74+u));
   float dd=1-length(x)+1.22*(turbulence-.665);
   float den=saturate(dd*5.5);
   float heat=saturate(.93+dd*.46+1.78*(turbulence-.53)-u*1.76-.21*x.y);
   float opacity=1-exp(-dt*den*6.2);
   float3 flame=base.rgb*heat*heat*2.4+edge.rgb*pow(heat,5)*4.1+pow(heat,10)*float3(2.3,1.3,.68);
   float3 ash=float3(.024,.032,.046)*(.55+.5*x.y)*(.2+turbulence);
   sum+=tr*opacity*(ash+flame*smoothstep(.16,.54,heat)*strength);
   tr*=1-opacity;
  }
  if(tr<.008)break;
  t+=dt;
 }
 float fade=smoothstep(0,.045,u)*(1-smoothstep(.61,1,u))*saturate(strength*5);
 return float4(sum*fade,(1-tr)*fade);
}
float4 volumePS(Screen input):SV_Target{
 float3 rd=ray(input.uv),ro=(eye.xyz-origin.xyz)/origin.w;
 float u=base.w;
 if(edge.w==5)return fire(ro,rd,u,info.w,anim.z,input.p.xy);
 float3 c=ro+rd*(-dot(ro,front.xyz)/dot(rd,front.xyz));
 float2 p=float2(dot(c,side.xyz),dot(c,top.xyz));
 return disk(p,u,info.w,anim.z*smoothstep(0,.14,u)*(1-smoothstep(.82,.895,u)));
}
struct InV{float4 pos:POSITION;float4 color:COLOR;float4 uv:TEXCOORD;};
struct OutV{float4 pos:SV_POSITION;float4 color:COLOR;float4 uv:TEXCOORD;float3 world:TEXCOORD1;nointerpolation float mode:TEXCOORD2;};
OutV geoVS(InV v){
 OutV o;float3 p=v.pos.xyz-eye.xyz;
 float z=dot(p,front.xyz);
 o.pos=float4(dot(p,side.xyz)*eye.w/side.w,dot(p,top.xyz)*eye.w,z-.06,z);
 o.pos.xy-=jitter.xy*float2(2,-2)*z;
 o.color=v.color;o.uv=v.uv;o.world=v.pos.xyz;o.mode=v.pos.w;return o;
}
float4 geoPS(OutV v):SV_Target{
 float4 uv=v.uv;float x=uv.x,y=uv.y;
 float3 color=v.color.rgb;float a=v.color.w;float mode=v.mode;
 if(mode==4){
  float3 N=normalize(cross(ddx(v.world),ddy(v.world)));
  float3 view=normalize(eye.xyz-v.world);
  float fres=pow(1-abs(dot(N,view)),3);
  float3 R=reflect(-view,N);
  float3 q=v.world*3.4+R*2;
  float mist=fb(q);
  float veins=exp(-abs(mist-.568)*91);
  float facet=abs(dot(N,normalize(float3(-.6,.65,.34))));
  float bary=min(1-uv.x-uv.y,min(uv.x,uv.y));
  float seam=1-smoothstep(.0,.014,bary);
  float shadow=smoothstep(.18,.66,mist);
  float3 c=color*color*(.026+1.24*pow(facet,4)+.18*shadow+fres*.22)*(.23+.87*uv.z);
  c+=float3(.0,.024,.061)*shadow;
  c+=lerp(float3(.61,.91,1),lerp(float3(1,1,1),color,.45),.38)*(.12*veins+seam*.36+pow(saturate(uv.z),6)*1.3+pow(saturate(R.y),14)*.25);
  return float4(c*a,saturate(a*1.1));
 }
 float w=1-saturate(abs(y));
 float f=0;
 if(mode==0)f=(exp(-y*y*23)+.19*w*w)*saturate(6*(1-abs(x)));
 else if(mode==1){
  float d=dot(uv.xy,uv.xy);
  f=(exp(-6*d)*.14+exp(-44*d)*1.8)*saturate(1-d);
 }else if(mode==2||mode==3||mode==5){
  float3 p=float3(x*9-uv.z*3,y*1.63,uv.w+uv.z);
  float noise=fb(p+float3(n(p*2),0,n(p)));
  float f2=n(p*float3(1.53,8,1));
  float detail=fb(p*float3(4,4,1)+float3(0,noise*3,uv.z*.4));
  float wisps=pow(saturate((noise-.26)*2.3),2);
  float core=exp(-abs(y-.17*(noise-.5))*28);
  if(mode==2){
   f=pow(w,.6)*wisps*(.24+f2*2.32)*smoothstep(.39,.68,detail+w*.21)*smoothstep(.03,.32,w+noise*.64-.46);
   color=lerp(color,1.,.62*core);f+=core*1.6;
  }else if(mode==3){
   float foam=smoothstep(.67,1.05,y+noise*.45+(detail-.5)*.89)*smoothstep(.21,.47,noise+f2*.22);
   f=(.09+.69*wisps+.24*f2+foam*1.52)*(.28+.8*detail)*smoothstep(0,.22,w+noise*.25-.12);
   color=lerp(color,float3(.66,1,1),foam*detail*1.36);
   return float4(color*f*a,saturate(f*a*.77));
  }else f=(core*.82+(.11+wisps)*(.4+f2)*w*w)*(.17+1.24*detail);
 }else if(mode==6)f=pow(saturate(1-dot(uv.xy,uv.xy)),3);
 return float4(color*a*f,0);
}
// 逐级降采样提取高光，并在合成时以三个尺度重建光晕。
float4 blurPS(Screen input):SV_Target{
 float2 d=anim.xy;float2 p=input.uv;float4 c=0;
 [unroll]for(int i=-1;i<=1;i++)[unroll]for(int j=-1;j<=1;j++){
  float4 v=tex.SampleLevel(clampL,p+float2(i,j)*d,0);
  if(anim.z>0)v*=smoothstep(.42,1.45,max(v.r,max(v.g,v.b)));
  c+=v*((2-abs(i))*(2-abs(j))*.0625);
 }
 return c;
}
float4 copyPS(Screen input):SV_Target{return tex.SampleLevel(clampL,input.uv,0)*info.x;}
float3 film(float3 c){return saturate((c*(2.51*c+.03))/(c*(2.43*c+.59)+.14));}
float4 finishPS(Screen input):SV_Target{
 float2 p=input.uv;
 float4 c=tex.SampleLevel(clampL,p,0);
 float3 b=small.SampleLevel(clampL,p,0).rgb*.31+mid.SampleLevel(clampL,p,0).rgb*.24+wide.SampleLevel(clampL,p,0).rgb*.19;
 float3 v=(c.rgb+b*ctrl.z)*ctrl.w;
 float vignette=1-.36*dot(p-.5,p-.5);
 v=film(v*vignette);
 v=lerp(12.92*v,1.055*pow(max(0,v),1/2.4)-.055,step(.0031308,v));
 float alpha=1;
 if(ctrl.y>1.5){
  alpha=saturate(max(c.a,max(v.r,max(v.b,v.g))));
  v/=max(alpha,1.0/255);
  // 图集单元边缘留出全透明像素，防止双线性采样串色。
  float2 pad=min(p,1-p);
  float border=min(pad.x,pad.y);
  alpha*=smoothstep(.013,.064,border);
  if(alpha<.5/255) return 0;
 }
 return float4(v+(hash(input.p.xy)-.5)/255,alpha);
}





