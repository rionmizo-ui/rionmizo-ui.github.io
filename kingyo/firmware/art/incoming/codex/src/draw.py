from PIL import Image,ImageDraw
from pathlib import Path
root=Path(__file__).resolve().parents[1]
K='#1e0a05';W='white';R='#f04a2a';G='#268659';Y='#fff249'
spec=dict(instant=(50,46,6),poison=(50,46,7),frozen=(52,48,6),flower=(50,56,6),burnt=(56,50,6))
def frame(key,i):
 w,h,n=spec[key];last=i==n
 im=Image.new('RGBA',(w,h))
 a,b,c,d,e=[key==j for j in list(spec)[:5]]
 f=Image.new('RGBA',(44,40));z=ImageDraw.Draw(f)
 E=z.ellipse;L=z.line;P=z.polygon
 o,s,t,u='#fe8b1a','#f37017','#ffd8b8','#ffbb60'
 for box in [(18,1,30,14),(30,10,43,22),(30,21,43,34),(7,31,13,38),(21,31,27,38)]:
  E(box,o,K,2)
 E((0,5,34,36),o,K,2)
 P([(2,26),(8,28),(14,29),(21,29),(30,27),(27,31),(23,33),(19,34),(13,34),(8,32),(5,30)],t)
 P([(30,14),(35,15),(39,19),(39,24),(35,28),(29,27)],o)
 for line in [(33,18,41,13),(34,21,40,21),(33,24,41,29),(23,3,21,5),(27,4,25,6)]:L(line,K)
 z.arc((19,13,28,26),345,425,K,2)
 E((6,21,18,27),'#ff2b15',K);E((9,24,15,24),K)
 if last and a:E((9,23,15,25),K)
 if e and i<=4:E((19,22,25,26),'#ef302d')
 for x,y in [(6,15),(20,17)]:
  E((x-5,y-5,x+5,y+5),W,K)
  if last:
   for r in [-1,1]:L((x-2,y-2*r,x+2,y+2*r),K,2)
  else:
   q=0 if a and i>1 else 1
   z.rectangle((x-q,y-q,x,y),K)
 if b and i>1 or c and i>1 or e and i>=5:
  colors,edge=([['#b465da','#7837a7','#eabaff','#edacff'],[44,32,21,0,0,0,0][i-1]] if b else
   (['#bcefff','#75bedf','#eefcff',W],[44,35,20,0,0,0][i-1]) if c else (['#a24a39','#632b28','#d88876','#e28a71'],20 if i==5 else 0))
  pal={Image.new('RGBA',(1,1),v).getpixel((0,0)):col for v,col in zip([o,s,t,u],colors)}
  for x in range(edge,44):
   for y in range(40):
    if f.getpixel((x,y)) in pal:z.point((x,y),pal[f.getpixel((x,y))])
  if b and i>=3:
   for x,y in [(26,14),(29,21),(23,29),(37,17),(15,10),(9,30)]:
    if x>=edge:E((x-1,y-1,x+1,y+1),'#aaff51',G)
  if c:
   for x,y in [(38,12),(24,10),(14,11),(6,11)]:
    if x>=edge:L((x-2,y,x+2,y),W);L((x,y-2,x,y+2),W)
  if e:
   for x in (26,30,34):L((x,16,x-5,25),K,2)
 if a and 3<=i<=5:f=f.rotate(-30*(i-2),expand=True)
 if last and (a or b):f=f.transpose(Image.Transpose.FLIP_TOP_BOTTOM)
 D=ImageDraw.Draw(im);E=D.ellipse;L=D.line
 if c and i>=5:
  D.rounded_rectangle((3,1,48,46),4,'#90dbff' if last else None,'#347cad',2)
  D.rounded_rectangle((5,3,46,44),3,None,W)
 x=w//2+({5:-2,6:2}.get(i,0) if b else 3 if e and i==4 else 0)
 y=36 if d else 28 if e else h//2
 im.alpha_composite(f,(x-f.width//2,y-f.height//2))
 if b and i==1:E((1,25,9,33),'#9844bf',K);E((3,26,5,28),'lime');L((6,30,7,30),'lime')
 if b and last:E((5,15,12,20),'#ff7199',K);L((8,17,11,17),'#a61e53')
 if c:
  if i==1:
   for x in [2,47]:L((x,15,x+2,19,x,23,x+2,27),'#4583af')
  if last:
   for x in [6,11,36]:L((x,12 if x<20 else 43,x+6,6 if x<20 else 37),W,2)
 if d:
  if i==1:E((20,37,30,44),'#ff9676',K)
  else:
   top=[0,18,15,13,11,10][i-1];L((18,23,18,top),G,2)
   E((12,top,17,top+3),'#85dc42',G)
   if i>=3:E((19,top+1,25,top+4),'#85dc42',G)
   if i==4:E((15,8,21,14),'#fa6398',K)
   if i>=5:
    r=i-2
    for dx,dy in [(0,-1),(1,-.4),(.6,.8),(-.6,.8),(-1,-.4)]:
     X=18+round(dx*(r+1));B=top+round(dy*(r+1));E((X-r,B-r,X+r,B+r),'#ff76ad',K)
    E((15,top-3,21,top+3),Y,K)
 if e:
  if i in [2,6]:
   for x in [15,22]:L((x,13,x+2,10,x-1,6,x+1,2),'#687484' if last else '#b8d6e7',2)
  if i==3:
   D.polygon([(14,33),(7,28),(7,31),(0,27),(3,37),(10,38)],'#ef2631',K)
   D.polygon([(12,34),(4,32),(6,36)],Y)
 return im
def card(key,f):
 im=Image.new('RGBA',(126,83),'#94e8e4');D=ImageDraw.Draw(im);E=D.ellipse;L=D.line
 for y,col in [(6,'#d8fffa'),(9,'#96e9e6'),(36,'#7cdedc'),(56,'#63cdd1'),(73,'#eee9a8')]:D.rectangle((0,y,125,82),col)
 for x in range(0,126,19):L((x,11,x+9,11),W)
 for x in [8,15,107,116]:
  for j in [-1,1]:
   y=39+x%17+j*5
   D.polygon([(x,75),(x+4*j,61),(x+2*j,y+7),(x+6*j,y),(x+7*j,63)],'#36ac91',G)
  E((x-5,71,x+6,77),'#97bdbe','#4f8996')
 for x in range(2,125,9):L((x,77+x%5,x+2,77+x%5),'#bbb77b')
 for x,y,r in [(22,30,3),(18,21,2),(98,42,4),(103,31,2)]:
  E((x-r,y-r,x+r,y+r),None,W);L((x-1,y-1,x,y-1),W)
 im.alpha_composite(f,(63-f.width//2,8 if key=='instant' else 42-f.height//2))
 if key=='instant':E((36,17,42,23),None,W)
 if key=='poison':
  E((55,9,70,21),W,K);D.rectangle((59,19,66,23),W,K)
  for x in [59,65]:E((x,14,x+2,17),K)
 if key=='flower':
  for x,y in [(36,27),(81,19),(89,40)]:E((x,y,x+4,y+2),'#ff76ad','#a32660')
 return im
