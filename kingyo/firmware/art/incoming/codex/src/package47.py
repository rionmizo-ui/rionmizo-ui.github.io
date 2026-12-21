from verify import *
from zipfile import ZipFile,ZIP_DEFLATED
data=[]
for i,((key,num,title),(w,h),n) in enumerate(zip(items,dims,counts),1):
 data.append(dict(id=i,title=title.split('：')[0],key=key[:-4],w=w,h=h,n=n))
(root/'manifest.json').write_text(json.dumps(data,ensure_ascii=False,indent=2))
page="""<!doctype html><html lang="ja"><meta charset="utf-8"><meta name="viewport" content="width=device-width, initial-scale=1"><title>金魚の図鑑 • 47</title>
<style>
body{margin:auto;max-width:1100px;background:#faf6ed;color:#182f38;font:16px system-ui;padding:18px}header{position:sticky;top:0;background:#faf6ed;padding:12px 0;z-index:1;display:flex;gap:8px;flex-wrap:wrap}
button,select{font:inherit;color:white;background:#155763;border:0;border-radius:9px;padding:9px 14px}main{display:grid;grid-template-columns:repeat(auto-fit,minmax(min(100%,310px),1fr));gap:16px}article{background:white;border:1px solid #e3ddd3;border-radius:14px;padding:14px}section{height:174px;background:#e5f6f5;border-radius:8px;display:grid;place-items:center}div,img{image-rendering:pixelated}img{display:block;width:100%;margin-top:12px;border-radius:8px}b{color:#cb4126}a{color:#156070}h3{margin:0 0 12px}footer{margin-top:10px;font-size:14px;display:flex;justify-content:space-between}
</style><h1>金魚の図鑑　<b>47</b></h1>変化 220 コマ　／　カード 47 枚
<header><select id="pick"><option value="0">全種を表示</option></select><button id="play">一時停止</button><button id="next">1コマ進む</button><button id="reset">最初から</button></header><main></main>
<script>
let list=DATA, tick=0,playing=true;
for(let a of list){
 let label=String(a.id).padStart(2,'0')+'　'+a.title;
 pick.add(new Option(label,a.id));
 let el=document.createElement('article'), s=Math.min(3,Math.floor(170/a.h)), path='art/incoming/codex/'+a.key;
 el.innerHTML='<h3>'+label+'</h3><section><div></div></section><footer><a href="'+path+'_seq.png">'+a.w+' × '+a.h+'　変化シート</a><span></span></footer><a href="'+path+'_card.png"><img alt="'+a.title+'" src="'+path+'_card.png"></a>';
 document.querySelector('main').append(el);a.el=el;a.sprite=el.querySelector('div');a.s=s;
 a.sprite.style.cssText='width:'+s*a.w+'px;height:'+s*a.h+'px;background:url('+path+'_seq.png) 0 0 / '+s*a.w*a.n+'px '+s*a.h+'px no-repeat'
}
function paint(){for(let a of list){let k=playing?Math.min(tick%(a.n+3),a.n-1):a.k||0;a.k=k;a.sprite.style.backgroundPositionX=-k*a.w*a.s+'px';a.el.querySelector('span').textContent=(k+1)+' / '+a.n}}
function toggle(on){playing=on;play.textContent=on?'一時停止':'再生'}
pick.onchange=()=>{for(let a of list)a.el.hidden=+pick.value!==0&&+pick.value!==a.id;tick=0;for(let a of list)a.k=0;paint();scrollTo(0,0)}
play.onclick=()=>toggle(!playing);next.onclick=()=>{toggle(false);for(let a of list)a.k=(a.k+1)%a.n;paint()};reset.onclick=()=>{tick=0;for(let a of list)a.k=0;paint()};paint();setInterval(()=>{if(playing){tick++;paint()}},300)
</script></html>"""
page=page.replace('DATA',json.dumps(data,ensure_ascii=False)).replace('let list=',"const [pick,play,next,reset]=['pick','play','next','reset'].map(id=>document.getElementById(id));let list=")
(root/'index.html').write_text(page)
with ZipFile(root/'Kingyo47.zip','w',ZIP_DEFLATED) as out:
 out.write(root/'index.html','index.html')
 out.write(root.parents[2]/'CODEX_LOG.md','CODEX_LOG.md')
 for file in [*root.glob('*.png'),*root.glob('src/*.py'),root/'src/items.txt',root/'manifest.json',root/'prompts.md']:
  if file.name!='style_ref_goldfish.png':out.write(file,'art/incoming/codex/'+str(file.relative_to(root)))
