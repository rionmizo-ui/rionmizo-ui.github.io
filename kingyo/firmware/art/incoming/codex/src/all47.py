from draw import *
import re,math,json
N=Image.Resampling.NEAREST
O='#fe8b1a';B='#ffd8b8';A='#bff7ff';U='#2c6983';H='#788ea3';F='#ff7295';V='#82dc58';S='#eee699';J='#333148'
items=[s.split() for s in (root/'src/items.txt').read_text().splitlines()]
text=(root/'prompts.md').read_text()
dims=[tuple(map(int,x)) for x in re.findall(r'Target in-game size (\d+)x(\d+)',text)][::2]
counts=list(map(int,re.findall(r'Sprite sheet: (\d+)',text)))+[1]
for (key,*_),size,n in zip(items,dims,counts):spec[key[:-4]]=(*size,n)
def blank(w,h):return Image.new('RGBA',(w,h))
def scale(f,w,h):return f.resize((w,h),N)
def put(im,f,x,y):im.alpha_composite(f,(x-f.width//2,y-f.height//2))
def fish():return frame('instant',1).crop((3,3,47,43))
def tint(f,color,edge=0,belly=None):
 f=f.copy()
 for x in range(edge,f.width):
  for y in range(f.height):
   r,g,b,a=f.getpixel((x,y))
   if a and r>230 and 99<g<245:ImageDraw.Draw(f).point((x,y),belly if belly and g>180 else color)
 return f
def pens(im):
 d=ImageDraw.Draw(im)
 def e(x,y,a,b,c,k=K,t=1):d.ellipse((x-a,y-b,x+a,y+b),c,k,t)
 def l(p,c=K,t=1):d.line(p,c,t,joint='curve')
 def p(pts,c,k=K):d.polygon(pts,c,k)
 def r(x,y,w,h,c,k=K,t=1):d.rounded_rectangle((x,y,x+w-1,y+h-1),min(3,h//3),c,k,t)
 return e,l,p,r
def eyes(f,mode):
 e,l,p,r=pens(f)
 for x,y in [(6,15),(20,17)]:
  e(x,y,5,5,W)
  if mode=='x':
   for a in [-1,1]:l((x-2,y-2*a,x+2,y+2*a),K,2)
  if mode=='sleep':l((x-4,y,x-2,y+2,x+2,y+2,x+4,y),K,2)
  if mode=='spin':l((x,y,x+1,y,x+1,y-2,x-2,y-2,x-2,y+2,x+3,y+2,x+3,y-3,x-1,y-3))
  if mode=='panic':e(x-1,y-2,2,2,K)
 if mode=='panic':e(12,24,5,5,R);e(12,24,3,3,K)
 return f
def toy(duck,i):
 im=blank(16,13) if duck else blank(10,8)
 e,l,p,r=pens(im)
 if duck:
  y=6-i;e(9,y+3,6,3,Y);e(5,y-1,4,4,Y);e(1,y,1,1,R);e(4,y-2,1,1,K);l((7,y+3,10,y+4,13,y+2),'#a29c17')
 else:
  p((5,4,9,i,8,4,9,7-i),O);e(3,4,3,3,O);e(2,3,1,1,W,W);l((2,3,2,3));l((0,5,2,5),R)
 return im
def render(j,i,art=False):
 key=items[j-1][0][:-4];w,h,n=spec[key];end=i==n
 if j<=5:return frame(key,i)
 im=blank(w,h);e,l,p,r=pens(im);x=w//2;y=h//2
 f=fish();z=ImageDraw.Draw(f)
 def show(a=f,X=x,Y=y,ang=0):
  put(im,a.rotate(ang,expand=True) if ang else a,X,Y)
 def spark(X,Y,c="#fff249"):
  p((X,Y-5,X+1,Y-1,X+4,Y,X+1,Y+1,X,Y+5,X-1,Y+1,X-4,Y,X-1,Y-1),c,U)
 def bubble(X,Y,b=3):
  e(X,Y,b,b,A,U);l((X-1,Y-1,X,Y-1),W)
 def sand(Y):
  p((x-20,Y+11,x-15,Y+5,x-4,Y,x+7,Y+1,x+18,Y+8,x+19,Y+13,x-20,Y+13),S,'#8a8146')
  for k in range(11):e(x-14+k*3,Y+8+k%4,1,1,'#c5ba67',None)
 def bone():
  l((14,y,w-10,y),K,5);l((14,y,w-10,y),W,3)
  for X in range(20,w-11,5):
   for t in (-1,1):l((X,y,X+3,y+t*6),K,4);l((X,y,X+3,y+t*6),W,2)
  p((w-11,y,w-4,y-6,w-4,y+6),W);e(12,y,8,8,W);e(10,y-2,3,3,J);l((6,y+4,13,y+4))
 def wing(X,Y):
  e(X,Y,13,8,W);e(X-10,Y-6,6,6,W);e(X-12,Y-7,1,1,K);p((X-15,Y-7,X-22,Y-4,X-15,Y-3),globals()['Y'])
  t=18 if i in (2,4,9,10) else 5
  p((X-3,Y,X+1,Y-t,X+16,Y-t-3,X+10,Y-5,X+4,Y+1),W)
  l((X+4,Y-4,X+10,Y-t+1),H)
 if j==6:
  if i==2:show(tint(f,J));bone()
  elif i>2:
   show(flip(eyes(tint(f,'#ab5043',31),'x')) if end else f,x,y,0)
   for k in range(4):l((18+3*k,9,17+3*k,5,20+3*k,2),K,2)
  else:show()
  if i<=2:p((12,1,3,12,8,12,4,21,17,8,11,8,16,1),Y)
 if j==7:
  show(scale(eyes(f,'panic'),[36,42,49,46][i-1],36-5*i),[19,22,25,39][i-1],y)
  r(40,17,20,14,H);r(40,16,5,16,U);l((46,20,57,20),A,2)
 if j in (8,23,34):
  q=[44,35,22,9,0,0][i-1] if j==8 else [44,22,0][i-1] if j==34 else [44,32,19,0,0,0][i-1]
  f=tint(f,W,q,A)
  if j==23 and i>=5:
   z=ImageDraw.Draw(f);z.rectangle((0,29,43,39),(0,0,0,0));z.polygon((3,28,3,37,9,33,15,37,22,33,29,37,32,28),A,K)
  show(eyes(f,'x') if j==8 and end else f,x,y-5 if j==23 and end else y)
  if end and j!=23:spark(7,7);spark(43,38);spark(37,5,W)
  if j==34 and not end:r(13+i*6,1,17,8,U);l((15+i*6,9,28+i*6,9),W,3)
 if j==9:
  a=[9,28,14][i-1];show(eyes(f,'panic'),x,[44,43,29][i-1])
  r(18,-4,26,a+8,H);e(30,a,15,10,'#b3bdcd');e(30,a,8,5,F)
  for X in (18,26,34,42):
   e(X,a+7,4,6,'#cbd3df');e(X,a+7,2,3,F);p((X-2,a+11,X,a+16,X+1,a+11),W)
  if end:
   for X in [14,32,44]:bubble(X,50+X%9,2)
 if j==10:
  show(scale(f,34 if i<3 else 24,29 if i<3 else 21),23,[33,40,38,27][i-1],-25 if i==1 else 0)
  if i>1:wing(43,[0,13,25,21][i-1])
  if end:e(43,46,3,6,W);l((41,53,45,42),H)
  if i==1:
   for X in (6,13,38):bubble(X,50,2)
 if j==11:
  show(eyes(f,'spin') if i>=3 else f,x,y,[-90,90,12,0][i-1]) if not end else show(flip(eyes(f,'spin')))
  if end:
   for X in (6,20,34):spark(X,6)
 if j==12:
  if i<=3:show(f if i<3 else f.crop((0,0,23,40)),x if i<3 else 14,y)
  if i>1:
   for k in range(18):
    X=int(23+17*math.cos(k*.35));T=int(y+14*math.sin(k*.35))
    if i==2 and k%4:continue
    if i==3 and X<21:continue
    bubble(X if i!=5 else 4+k*17%41,T if i!=5 else 4+k*13%47,2+k%3)
   if i==4:
    for T in (20,25,31,36):bubble(45,T,2)
 if j==46:
  if i==1:show()
  else:
   a=14+i;b=10+3*i;X=24;T=28
   show(scale(f.crop((31,10,44,35)),13,24),X+a+3,T)
   e(X,8,6,6,O,K,2)
   for u in (-8,8):e(X+u,T+b-1,3,3,O,K,2)
   e(X,T,a,b,O,K,2)
   for v in range(-5,b-1):
    m=int((a-2)*math.sqrt(1-(v/(b-1))**2))
    for u in range(-m,m+1):
     if v>=14-3*i+u*u//50:l((X+u,T+v,X+u,T+v),B)
   for u in (-1,1):e(X+u*(a-2),27,3,3,O,K,2)
   T=24-i*2
   for u in [-8,3]:e(X+u,T,5,5,W);e(X+u,T,1,1,K)
   e(X-3,T+8,5,3,R);l((X-5,T+8,X-1,T+8))
 if j in (13,39):
  if i==1:show()
  else:
   a=min(18,12+2*i) if j==13 else 15+min(i,5) if j==39 else 17+i//2
   b=a if j!=46 else 14+2*i
   X=x-3;T=22 if j==13 else y
   show(scale(f.crop((32,10,44,35)),9,17),X+a+2,T)
   e(X,T,a,b,O,K,2)
   for v in range(1,b-1):
    m=int((a-2)*math.sqrt(1-(v/(b-1))**2))
    if v> b//2-(i if j==46 else 0):l((X-m,T+v,X+m,T+v),B)
   for u in [-10,2]:e(X+u,T-6,5,5,W);e(X+u,T-6,1,1,K)
   e(X-5,T+2,6,3,R);e(X-5,T+2,3,1,K)
   if j==13 and end:l((X,40,X+2,45,X-1,51,X+2,59))
   if j==39 and end:bubble(6,23,4);bubble(4,14,2)
 if j==14:
  for k in range(6):l((2,10+k*5,24,44-k*2,47,10+k*5),U)
  show(scale(eyes(f,'panic'),37,31),x,y,[0,-14,14,0][i-1]);e(x,14,23,9,None,U,2)
  for X in (12,23):bubble(X,20+i*2,2 if end else 1)
 if j in (15,30):
  if j==15 and i<3:show(scale(f,46 if i==1 else 29,28 if i==1 else 38),26 if i==1 else 18,y);l((2,2,2,45),U,2)
  else:
   if end:show(scale(f.crop((30,10,44,35)),16,26),x,29,90)
   else:show(scale(f,35,30),x,[22,32][i-1],90)
   if j==30:sand(36)
   else:
    r(0,35,50,13,A,U);l((2,44,14,38,16,42,25,35,32,41,37,38,48,44),U)
 if j==16:
  e(26,23,17,17,None,K,8);e(26,23,16,16,None,O,6)
  if i==1:r(9,23,18,22,(0,0,0,0),None)
  if i==4:
   for col,t in [(K,9),(O,6)]:l((14,10,27,26,38,35),col,t)
  if i>=3:
   for col,t in [(K,10),(O,6)]:l((12,36,35,12),col,t)
  show(scale((eyes(f,'x') if end else f).crop((0,6,30,33)),23,21),11,12+i*3)
  show(scale(f.crop((32,9,44,35)),12,17),36,36-i*3)
 if j==17:
  show(scale(eyes(f,'x') if end else f,[44,33,24,15,6,14][i-1],38),x,y,-35 if end else 0)
  if i<=4:l((x-[23,18,13,9][i-1],3,x-[23,18,13,9][i-1],46),U,2)
 if j==18:
  show(eyes(f,'sleep'),x,39)
  if i>1:show(scale(tint(fish(),W,0,A),16,12),x,23 if i==2 else 9)
  else:l((13,10,19,10,13,16,19,16),U,2)
 if j==19:
  show(scale(f,39,33),x,22,[-45,-10,26][i-1])
  if end:r(22,40,29,6,A,U);l((25,45,25,51),U,3)
  for X in range(6,48,12):bubble(X,46-X%5,2)
 if j==20:
  p((19,0,31,0,49,48,1,48),'#b8ffb4',G)
  show(scale(eyes(f,'panic'),48-9*i,44-8*i),x,36-6*i,i*33-33)
 if j==21:
  if i>=3:
   r(9,43,41,19,W,U)
   for k in range(12):l((12+k*3,50+k%3*3,13+k*3,51+k%3*3),H)
  show(scale(eyes(f,'x') if end else f,44,40-max(0,i-2)*4),x,35 if i<3 else 29+2*(i-3))
  if i<6:
   T=[5,21,14,19,21][i-1];r(16,-3,24,T+6,W);r(13,T,32,9,'#ffc1c1')
   for k in range(4):r(14+k*7,T+4,7,10,'#ffc1c1')
   if i==1:p((13,10,2,12,3,35,10,29),H)
 if j==22:
  show(scale(eyes(tint(f,'#843f39'),'x') if i>1 else f,44,16+i*3),x,38)
  if i!=2:
   if i==1:p((14,21,7,0,18,7,21,1,35,20),R);p((16,19,13,6,29,19),Y)
   e(x,18,11,11,H,K,2);e(21,16,3,3,J);e(29,22,2,2,U)
  else:
   for X in (12,20,30):l((X,22,X+3,16,X,11),H,2)
 if j==24:
  show(scale(eyes(f,'panic') if i>1 else f,40,33),x,40-i*3,[0,-48,-78][i-1])
  T=[40,26,16][i-1];X=[14,20,26][i-1];l((X,0,X,T,X-3,T+3,X-6,T,X-6,T-3),J,2)
  if i==1:l((4,T-5,9,T-2,6,T+2,12,T+5),F,3)
 if j==25:
  show(tint(eyes(f,'x') if end else f,['#ff6951','#ef413a','#ff1c26','#ff1c26'][i-1],0,'#ff9999'),x,28,12 if end else 0)
  if i>2:
   for X in (10,18,30):l((X,11,X+3,6,X,1),W,2)
 if j==26:
  if end:r(10,13,30,24,J);r(12,15,26,19,A);show(scale(f,21,18))
  else:show(scale(eyes(f,'sleep'),42,37 if i==1 else 18));spark(8,8,W)
 if j==27:
  if i==1:show(f,x,45)
  if i==2:show(f.crop((32,9,44,34)),48,46)
  if i in (4,5,6):
   for k in range(8):e(10+k*5,42+(k*i)%12,7,7,W,H)
   if i==5:
    for X in (7,21,45):e(X,24,3,8,W);l((X,18,X,34),H)
  if i==6:show(scale(f,32,28),36,43)
  if i>=6:
   if i>=8:
    for X in (26,35):l((X,45,X,54,X-4,54),R,2)
   wing(31,44 if i<9 else 34 if i==9 else 24)
  if i<9:
   T=[7,23,21,19,15,10,6,2][i-1];X=12 if i!=3 else 8
   r(X,T,35,24,J);r(X,T+15,35,6,R);r(X-6,T+21,47,5,K)
 if j==28:
  if i==1:show()
  else:
   z.rectangle((0,0,43,4),fill=(0,0,0,0));z.arc((0,5,34,36),214,319,K,2)
   if i>2:z.rectangle((33 if end else 39,0,43,39),fill=(0,0,0,0))
   if end:
    mask=Image.new('L',f.size);ImageDraw.Draw(mask).ellipse((0,5,34,36),255);f.putalpha(mask)
    z.ellipse((0,5,34,36),None,K,2);eyes(f,'x')
   show(f,x+4 if end else x,y)
 if j==29:show(scale(eyes(f,'x') if end else f,42+4*i,36-6*i))
 if j==31:
  show(scale(eyes(f,'panic') if i>1 else f,46 if end else 37,20 if end else 32),x+1,y+3)
  if i==1:l((9,6,12,3,16,4,16,7,13,9,13,10),K,2);e(13,13,1,1,K)
  else:e(-7,y,10 if i==2 else 15,19,J,H,3)
 if j==32:
  if not end:show(f,x,y,[-23,61][i-1]);spark(49,41)
  else:
   e(29,31,27,26,O,K,2);e(29,47,16,7,B,None)
   for X in (15,37):
    e(X,24,9,9,W,K,2);l((X-4,20,X+4,28),K,2);l((X+4,20,X-4,28),K,2)
   e(26,40,10,5,R);e(26,40,5,2,K);e(57,35,10,10,(0,0,0,0),K,2)
 if j==33:
  for k in range(10):
   im.alpha_composite(f.crop((0,k*4,44,k*4+4)),((k*5)%7 if i==1 or art else 3,k*4+3))
  if i==2:
   for k in range(8):r(7+k*11%33,10+k*17%23,7,4,[F,V,U][k%3],None)
  if end:
   for X in range(0,w,3):
    for T in range(X%2*3,h,6):r(X,T,3,3,(0,0,0,0),None)
 if j==35:
  show(tint(eyes(f,'sleep') if end else f,G,44-9*i,V),x,31)
  for k in range(i*4):
   X=43-k*7%(8*i);T=19+k*13%27
   if X<30 and T<40:continue
   e(X,T,4,4,V,G)
  if end:
   r(20,8,5,10,W);e(22,7,8,5,'#e6213c')
   for X in (18,23,27):e(X,6+X%3,1,1,W,W)
   l((32,20,33,12),G,2);e(33,12,4,3,F);e(33,12,1,1,Y)
 if j==36:
  show(tint(f,'#9ca4ae',[44,32,20,9,0,0][i-1],H))
  if i>=5:
   for k in range(14):l((16+k*7%19,25+k%8,17+k*7%19,25+k%8),H)
  if end:l((27,8,23,13,26,18,22,23,25,25,21,35),J)
 if j==37:
  show(f,x,22 if i>1 else y)
  if i>=2:
   e(20,35,10,9,O);e(20,40,7,3,B,None)
   if i>=4:e(39,37,10,10,O)
   for t in range(2 if i>=5 else 1 if i>=3 else 0):
    X=16+22*t;T=37+(-3 if end and t==0 else 2 if end else 0)
    e(X,T,11,10,O,K,2);e(X,T+6,7,3,B,None)
    for a in (-5,4):e(X+a,T-3,4,4,W);e(X+a+1-2*t,T-3,1,1,K)
    e(X,T+4,5,3,R);l((X-2,T+4,X+2,T+4))
   if end:
    for X in (3,55):l((X,25,X+2,29,X,33),U,2)
 if j==38:
  if not end:show(scale(f,44,39-7*(i-1)))
  if i>=4:bone()
 if j==40:
  T=39+8*min(i,5)
  if i>=5:sand(68)
  if i>1:
   for X in [21,36]:
    l((X,31,X,T-9,X-5,T-4),K,6);l((X,31,X,T-9,X-5,T-4),O,3)
  show(f,x,21)
  if end:
   for t in [-1,1]:
    for col,b in [(K,6),(O,3)]:l((x+14*t,28,x+26*t,36,x+27*t,14),col,b)
 if j==41:
  show(eyes(f,'sleep') if i>=5 else f,x,27,9 if i>=5 else 0)
  if i>=2:
   for a in (0,3):l((28+a,19,30+a,21,28+a,23))
  if i>=3:
   for X in (10,24):e(X,16,6,2,W)
  if i>=4:p((8,35,14,37,22,35,21,42,16,46,12,43),W)
  if end:e(21,5,13,4,None,'#a89915',3);e(21,5,13,4,None,Y,2)
 if j==42:
  if i==1:show()
  else:
   T=18 if end else 27
   pts=[(X,round(27+(12 if i>3 else 3)*math.sin((X-20)/8))) for X in range(22,71)]
   for col,t in [(K,16),(O,12)]:l(pts,col,t)
   show(f.crop((32,10,44,34)),71,pts[-1][1])
   if i>=4:
    for X,D in pts[12::5]:e(X,D,2,3,Y)
   if i>=3:
    for X in [14,26]:l((X,T-7,X+2,T-16,X+6,T-16),K,3);l((X+2,T-12,X+6,T-14),K,2)
   show(scale(f.crop((0,5,32,37)),27,26),19,T)
   if i>=3:l((14,T+5,4,T+10,2,T+17,8,T+15),K,2)
   if i>=5:
    for X,D in pts[16::16]:l((X,D+4,X+4,D+12,X-1,D+12),K,3)
 if j==43:
  show(tint(f,Y,[44,32,22,0,0][i-1],'#fffcba'))
  if end:spark(8,6,W);spark(41,32,W);spark(31,9,W)
 if j==44:
  if i<8:show(scale(f,38,32),x,[15,21,23,25,28,31,34][i-1],-18 if i>=3 else 0)
  sand(32 if i<5 else 36-i)
  if end:
   for X in (17,28):e(X,29,5,5,W);e(X-2,29,1,1,K)
   l((11,24,22,27,33,23),K,2)
 if j==45:
  a=[44,56,72,94,117,120][i-1];show(scale(f if not end else f.crop((0,3,35,37)),a,round(a*.9) if not end else 145))
  if end:l((4,38,17,24,9,22,22,8),A,2)
 if j==47:
  l((0,40,8,37,15,27),K,8);l((0,40,8,37,15,27),F,6);show(scale(eyes(f,'panic'),36,33),30,20)
 return im
def flip(f):return f.transpose(Image.Transpose.FLIP_TOP_BOTTOM)
def scene(j):
 key=items[j-1][0][:-4];n=counts[j-1]
 f=render(j,{6:2,7:3,11:3,12:3,22:1,33:2,46:1}.get(j,n),True)
 if j<=5:return card(key,f)
 im=card('',blank(1,1));e,l,p,r=pens(im)
 X,T={7:(71,39),8:(53,40),9:(60,32),10:(56,34),13:(63,36),14:(55,36),15:(60,46),19:(61,41),20:(63,41),21:(56,40),22:(60,49),24:(64,33),26:(65,61),27:(63,34),28:(72,42),29:(56,62),30:(48,49),31:(77,42),32:(55,41),34:(72,50),36:(63,56),40:(63,41),43:(63,56),44:(63,53),47:(83,39)}.get(j,(63,41))
 if j in (9,10,13,14,19,24,34,42):
  r(-4,-5,135,62,'#abe8fb',None);l((0,56,125,56),W,2)
  for a,b in [(14,15),(94,27)]:
   e(a,b,12,4,W,None);e(a+5,b-4,7,6,W,None)
  for a in [24,35,76,87]:l((a,56,a+4,51,a+9,56),W,2)
 if j==20:p((48,14,77,14,99,73,28,73),'#b8ffb4',G)
 if j==29:
  e(88,42,12,11,V);e(92,39,3,3,W);e(93,39,1,1,K)
 if j==45:f=scale(fish(),122,103)
 if j==26:f=scale(f,80,80)
 if j==30:
  e(87,64,17,5,'#646268');e(76,63,2,2,W);e(76,63,1,1,K)
  for a in range(81,101,5):e(a,62,1,1,J)
 if j==31:
  e(24,41,28,24,J);e(37,45,22,17,F);e(38,45,20,15,'#562439')
  for a in (22,38):e(a,23,6,6,W);e(a+2,23,2,2,K)
  l((19,43,5,51,2,66),K,2);l((27,57,22,64,30,72),K,2)
 if j==47:
  e(31,46,23,21,V,K,2);e(35,48,19,13,'#71203b',K,2)
  for a in (19,40):e(a,28,9,10,V);e(a,27,6,7,W);e(a+2,27,2,3,K)
  for c,t in [(K,9),(F,6)]:l((32,56,51,59,62,55,75,44),c,t)
 put(im,f,X,T)
 if j==6:
  for a in (23,84):p((a+9,15,a,34,a+7,34,a,52,a+18,29,a+10,29,a+16,15),Y)
 if j==7:
  for b in (25,31,45,51):l((25,b,38,b+(39-b)//3),W,2)
 if j==8:r(81,21,7,28,U);r(73,43,23,9,R);r(74,51,21,7,W)
 if j==11:
  for a,b in [(35,24),(51,11),(72,18)]:p((a,b-5,a+2,b-1,a+6,b,a+2,b+2,a+2,b+6,a,b+3,a-4,b+5,a-3,b,a-5,b-2,a-1,b-2),Y)
 if j==12:
  for a,b in [(80,20),(88,14),(94,27)]:e(a,b,4,4,A,U)
 if j==14:l((78,29,108,0),U,5)
 if j==19:r(77,44,53,6,A,U);l((79,48,79,82),U,2)
 if j==20:
  e(63,11,14,10,A);e(63,16,26,6,H,K,2)
  for a in range(44,85,9):e(a,16,2,2,Y)
 if j==21:
  r(85,0,20,29,W);r(80,24,25,15,'#ffbaba')
  for a in range(80,105,6):r(a,32,6,13,'#ffbaba')
 if j==22:p((57,30,43,2,56,11,53,1,70,28),R);p((59,26,52,10,66,25),Y)
 if j==23:p((89,44,86,37,93,26,92,18,101,33,100,42,94,46),'#4876eb');e(94,39,3,5,A,None)
 if j==27:r(44,50,38,24,J);r(44,55,38,6,R);r(39,47,48,7,K)
 if j==28:
  l((14,63,32,47),R,7);e(31,43,10,10,R);p((25,38,24,21,36,36,45,25,40,44),R)
 if j==29:
  e(66,50,26,20,G,K,2);p((58,33,72,33,78,44,68,53,54,48),V);r(38,53,56,6,V)
 if j==32:
  for k in range(6):e(86+k*3,50-k*3+k*k//4,4,5,'#ff5a62')
  e(103,40,7,6,R);e(105,38,2,2,W);l((106,36,109,27,119,23));p((86,49,77,42,79,54,84,56),R)
 if j==34:
  put(im,scale(toy(1,0),32,26),38,44)
  for a,b in [(82,34),(93,42),(85,55),(78,62)]:e(a,b,8,8,W,H)
 if j==38:
  for a in (45,55,65):l((a,55,a+4,61,a+6,57,a+9,63),U,2)
 if j==45:
  for a,t in [(2,1),(124,-1)]:l((a,47,a+t*17,37,a+t*13,32,a+t*23,23),A,2);l((a+t*15,37,a+t*25,40),W)
 if j==46:
  for k in range(13):put(im,toy(0,k%2),63+int(43*math.cos(k*.483)),41+int(29*math.sin(k*.483)))
 return im
def save(name,f):
 f.save(root/(name+'.png'));scale(f,f.width*4,f.height*4).save(root/(name+'_x4.png'))
def build(name):
 j=next(i for i,row in enumerate(items,1) if row[0][:-4]==name.rsplit('_',1)[0])
 if name.endswith('_card'):save(name,scene(j));return
 w,h=dims[j-1];n=counts[j-1];im=blank(w*n,h)
 for i in range(n):im.alpha_composite(render(j,i+1),(i*w,0))
 save(name,im)
if __name__=='__main__':
 for row in items:
  for name in [row[0],row[0][:-4]+'_card']:
   build(name)
   (root/'src'/(name+'.py')).write_text("from all47 import build\nbuild('%s')\n"%name)
 for d,name in enumerate(['baby','rubber_duck']):
  f=toy(d,0);im=blank(f.width*2,f.height);im.alpha_composite(f);im.alpha_composite(toy(d,1),(f.width,0));save(name,im)
