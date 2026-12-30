from all47 import *
for key,(w,h,n) in spec.items():
 for kind in ['seq','card']:
  name=key+'_'+kind
  im=Image.open(root/(name+'.png'))
  assert im.size==((w*n,h) if kind=='seq' else (126,83))
  assert set(im.getchannel('A').tobytes())==({0,255} if kind=='seq' else {255})
  if kind=='seq':assert len({im.crop((i*w,0,(i+1)*w,h)).tobytes() for i in range(n)})==n
  assert Image.open(root/(name+'_x4.png')).tobytes()==im.resize((im.width*4,im.height*4),Image.Resampling.NEAREST).tobytes()
  print(name,'OK')
for name,w,h in [('baby',10,8),('rubber_duck',16,13)]:
 im=Image.open(root/(name+'.png'))
 assert im.size==(2*w,h) and set(im.getchannel('A').tobytes())=={0,255}
 assert im.crop((0,0,w,h)).tobytes()!=im.crop((w,0,w*2,h)).tobytes()
 assert Image.open(root/(name+'_x4.png')).tobytes()==scale(im,w*8,h*4).tobytes()
 print(name,'OK')
