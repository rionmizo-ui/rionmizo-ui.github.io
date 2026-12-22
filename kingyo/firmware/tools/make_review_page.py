#!/usr/bin/env python3
"""死因カードと生き物を 1 つずつ確かめるページ（review/cards.html）を作る：カード・文章（日英）・死に方の動画・OK／直す・メモ。
使い方（kingyo/firmware で）: python3 tools/make_review_page.py cardshotの実行ファイル cardfaceの実行ファイル 作業フォルダ visitshotの実行ファイル   （ffmpeg と IPA ゴシックが要る）
カードは、ゲームの画面そのまま（文字つき。native/cardface.cpp）。前は絵だけをのせていて「カードに文字が出ていない」と見えた（2026-12-22）"""
import base64, html, io, os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
from PIL import Image, ImageDraw, ImageFont
SHOT, FACE, TMP, VSHOT = sys.argv[1:5]; FPS = 15
txt = open('tools/make_card_prompts40.py', encoding='utf-8').read()
C = re.findall(r"^ \((\d+),'([a-z]+)','([^']*)','([^']*)'", txt, re.M); assert len(C) == 40, len(C)
ns = {}; exec(txt[txt.index('EN = {'):txt.index('NAME_EN_MAX')], ns); EN = ns['EN']
pick = {a: float(b) for a, b in re.findall(r"([a-z]+) ([\d.]+) [12] -?\d+ -?\d+(?=[|\n'])", open('tools/cards_from_game.py', encoding='utf-8').read())}; assert len(pick) == 40, len(pick)
MORE = {'netted': 4, 'dragon': 5.5, 'giant': 5, 'sucked': 4.5, 'stuck': 3.5, 'cat': 3.2, 'nowake': 7, 'abducted': 3.5, 'boiled': 10.5, 'loach': 3.5, 'catfish': 6.5, 'squashed': 2, 'haircut': 4.5, 'fishman': 5, 'frog': 7}
BODY = [c[0] for c in re.findall(r'\{"([a-z]+)", "[^"]+", (?:SUDDEN|ENDING), (\w+)\}', open('src/logic.cpp', encoding='utf-8').read()) if c[1] != 'GONE' or c[0] in ('bubblegone',)]
BODY = [i for i in pick if i in BODY and i != 'overpolished']   # 死体が残って、網ですくう種（27 種）
NET = '網を死体の大きさに合わせて大きくし、はみ出さないようにしました。'
FIX = {'dizzy': '最後の姿の欠けていた胸びれ・しっぽを直し、網の真ん中に入るようにしました。カードも撮り直しました。', 'boiled': '最後に消えていた小さいひれを描き足しました。', 'photo': NET, 'haircut': NET,
       'squashed': 'ふみつぶしたあと、カメは砂の上を歩いて画面の外へ消えます。', 'kicked': 'ガラスにべちゃっとつぶれて × の目 → ずるずるすべる → はがれて、ひっくり返りながら落ちる、に作り直しました。', 'bug': '網の真ん中に入るようにしました。',
       'moss': NET, 'stone': NET, 'split': NET, 'overeat': '大きい網を使い、重そうに 3 回ふんばってから、ゆっくり持ち上げます。', 'giant': '小さくするのをやめて、画面いっぱいの大網が下からせり上がり、重そうに持ち上げます。'}   # 直した所。先頭にならべる（残りは OK から始める）
assert len(BODY) == 27, len(BODY)


LIVE = [('タニシ', 'ガラスをゆっくり下りてきます。', 'からにこもる → 顔を出す → 金魚が背中に乗って、いっしょに下ります。'),   # 生き物（VisKind の順）
    ('カニ', '砂の上を横歩き。ときどき止まります。', 'はさみをカチカチ鳴らして、ごあいさつします。'),
    ('エビ', 'ぴょん、ぴょんと跳ねるように泳ぎます。', '金魚と追いかけっこをします。'),
    ('カメ', '水の上のほうを、のんびり泳ぎます。', '首をのばしてあいさつ → 金魚が背中に乗ります。'),
    ('ドジョウ', '砂の上をくねくね進み、ときどき砂にもぐります。', '砂にもぐって、ばっと出て、金魚をびっくりさせます。'),
    ('ナマズ', '砂の近くをゆっくり泳ぎ、ときどき大あくびをします。', 'あいさつ → 大あくび → 金魚があわてて逃げます。'),
    ('カエル', '水面から飛びこんで、砂の上でぴょんと跳び、最後は水面から帰ります。', 'のどをふくらませて「ケロッ」→ 金魚といっしょに跳びます。')]


def mp4(raw, out, n):
    subprocess.run(['ffmpeg', '-v', 'error', '-y', '-f', 'rawvideo', '-pix_fmt', 'rgb24', '-s', '160x240', '-r', str(FPS), '-i', raw, '-frames:v', str(n), '-vf', 'scale=320:480:flags=neighbor',
                    '-c:v', 'libx264', '-crf', '26', '-preset', 'slow', '-threads', '1', '-pix_fmt', 'yuv420p', '-movflags', '+faststart', out], check=True)
    os.remove(raw); return base64.b64encode(open(out, 'rb').read()).decode()


def live(a):   # 生き物の動画：普段（look）と、仲よしになる時（friend）
    b = f'{TMP}/vis{a[0]}_{a[1]}'; o = subprocess.run([VSHOT, TMP, str(a[0]), a[1], str(1 / FPS)], capture_output=True, text=True, timeout=100, check=True).stdout
    assert a[1] == 'look' or 'friend=1' in o, o
    n = len(open(b + '.txt').readlines()); return mp4(b + '.raw', b + '.mp4', n), n / FPS


def faces():   # ゲームのカードの画面 40 枚（320×480。文字は本体と同じ大きさ）
    subprocess.run([FACE, TMP], check=True, stdout=subprocess.DEVNULL); d = open(f'{TMP}/faces.rgb', 'rb').read(); ids = []; im = []
    for l in open(f'{TMP}/faces.txt', encoding='utf-8'):
        p = l.rstrip('\n').split('\t'); n = int(p[1])
        if p[0] == 'I': ids.append(p[2]); im.append(Image.frombytes('RGB', (160, 240), d[n * 115200:(n + 1) * 115200]).resize((320, 480), 0))
        else: ImageDraw.Draw(im[n]).text((float(p[2]) * 2, float(p[3]) * 2), p[6], font=ImageFont.truetype('/usr/share/fonts/opentype/ipafont-gothic/ipag.ttf', int(p[4])), fill='#' + p[5], anchor='lt')
    return dict(zip(ids, im))


def movie(i):
    o = subprocess.run([SHOT, TMP, i, 'orange', str(1 / FPS), 'full'] + (['net'] if i in BODY else []), capture_output=True, text=True, timeout=100).stdout
    assert f'cause={i}\n' in o, (i, o)
    L = [l.split() for l in open(f'{TMP}/{i}_orange.txt')]; pair = None
    if i in BODY:   # すくう前と、網の中（横は画面の幅のまま。巨大化は画面ぜんぶ）
        k = max(n for n, l in enumerate(L) if l[4] == '1'); d = open(f'{TMP}/{i}_orange.raw', 'rb'); hv = i in ('overeat', 'giant'); hh = 240 if i == 'giant' else 130; pair = Image.new('RGB', (324, hh), 'white')
        for q, n in enumerate((k - round((6.5 if hv else 2.6) * FPS), k - round((3.05 if hv else 1.15) * FPS))):
            d.seek(n * 115200); f = Image.frombytes('RGB', (160, 240), d.read(115200)); y = min(max(int(L[n][2]) - 70, 0), 240 - hh); pair.paste(f.crop((0, y, 160, y + hh)), (q * 164, 0))
        b = io.BytesIO(); pair.resize((648, hh * 2), 0).quantize(128, dither=Image.Dither.NONE).save(b, 'PNG', optimize=True); pair = base64.b64encode(b.getvalue()).decode()
    t = [float(l.split()[0]) for l in open(f'{TMP}/{i}_orange.txt')]; n = len(t) if i in BODY else sum(x <= pick[i] + MORE.get(i, 3) for x in t)
    return mp4(f'{TMP}/{i}_orange.raw', f'{TMP}/{i}.mp4', n), n / FPS, pair


with ThreadPoolExecutor(os.cpu_count()) as ex: mv = dict(zip([c[1] for c in C], ex.map(movie, [c[1] for c in C])))
LK = [(k, m) for k in range(len(LIVE)) for m in ('look', 'friend')]
with ThreadPoolExecutor(os.cpu_count()) as ex: lv = dict(zip(LK, ex.map(live, LK)))
e = html.escape; body = []; lives = []; face = faces()
for k, (name, look, fr) in enumerate(LIVE):   # 生き物はうしろに（2026-12-22 に全部 OK）
    fig = ''.join(f'<figure><video playsinline muted loop controls preload="none" src="data:video/mp4;base64,{lv[k, m][0]}"></video><figcaption>{t}（{lv[k, m][1]:.0f} 秒）</figcaption></figure>' for m, t in (('look', '普段の動き'), ('friend', '仲よしになる時')))
    lives.append(f'''<section data-n="生き物{k + 1}" data-t="{name}" data-v data-ok hidden><h2>生き物{k + 1} {name}</h2><div class="g">{fig}</div>
<dl><dt>普段</dt><dd>{look}</dd><dt>仲よし</dt><dd>{fr}</dd></dl>
''' + ''.join(f'<div class="q" data-k="{q}"><span>{q}</span><button type="button" aria-pressed="false">OK</button><button type="button" aria-pressed="false">直す</button></div>' for q in ('絵', '普段', '仲よし')) + '<label>直したいこと（あれば）<textarea rows="2"></textarea></label></section>')
for no, i, name, line in sorted(C, key=lambda c: c[1] not in FIX):
    b = io.BytesIO(); face[i].quantize(128, dither=Image.Dither.NONE).save(b, 'PNG', optimize=True)
    body.append(f'''<section data-n="{no}" data-t="{e(name)}"{"" if i in FIX else " data-ok"} hidden><h2>No.{no} {e(name)}</h2>{f'<p class="f"><b>直した所</b>　{e(FIX[i])}</p>' if i in FIX else ""}<div class="g"><figure><img alt="{e(name)}のカード" src="data:image/png;base64,{base64.b64encode(b.getvalue()).decode()}"><figcaption>カード（ゲームの画面）</figcaption></figure>
<figure><video playsinline muted loop controls preload="none" src="data:video/mp4;base64,{mv[i][0]}"></video><figcaption>死ぬ時の動き（{mv[i][1]:.0f} 秒）</figcaption></figure></div>{f'<figure class="n"><img alt="すくう前と網の中" src="data:image/png;base64,{mv[i][2]}"><figcaption>すくう前 → 網の中</figcaption></figure>' if i in BODY else ''}
<dl><dt>ひとこと</dt><dd>{e(line)}</dd><dt>英語</dt><dd lang="en">{e(EN[i][0])}<br>{e(EN[i][1])}</dd></dl>
''' + ''.join(f'<div class="q" data-k="{k}"><span>{k}</span><button type="button" aria-pressed="false">OK</button><button type="button" aria-pressed="false">直す</button></div>' for k in ('絵', '文章', '動き'))
        + f'<label>直したいこと（あれば）<textarea rows="2"></textarea></label></section>')
open('review/cards.html', 'w', encoding='utf-8').write('''<!DOCTYPE html><html lang="ja"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>死因カードと生き物の確認</title><meta name="claude:search" content="ゲーム「bye bye 金魚」の死因カード 40 枚を 1 枚ずつ確かめるページ。カードの絵、日本語と英語のひとこと、死ぬ時の動画を見て、絵・文章・動きに OK か直すを選び、メモを書いて結果をコピーする。"><style>
:root{color-scheme:light}*{box-sizing:border-box}[hidden]{display:none!important}body{font-family:system-ui,sans-serif;background:#eaf7f2;color:#2a1408;max-width:720px;margin:0 auto;padding:12px 12px 90px;line-height:1.5}h1{font-size:1.1rem;margin:0}h2{font-size:1.25rem;margin:10px 0}
.g{display:grid;grid-template-columns:1fr 1fr;gap:8px}.f{background:#fff;border-radius:8px;padding:8px 12px;margin:0 0 10px}figure{margin:0}img,video{width:100%;display:block;border-radius:8px;image-rendering:pixelated;background:#1d4d4a}img{image-rendering:auto}figcaption{font-size:.85rem;color:#4b5d57;text-align:center}
.n{margin-top:10px}dl{display:grid;grid-template-columns:auto 1fr;gap:4px 12px;margin:12px 0}dt{color:#4b5d57}dd{margin:0;font-weight:600}.q{display:flex;gap:8px;align-items:center;margin:6px 0}.q span{width:3.5em}
button,textarea,select{font:inherit}button,select{border:2px solid #226e64;background:#fff;color:#226e64;border-radius:8px;min-height:44px;padding:0 16px;cursor:pointer}[aria-pressed=true],.m{background:#226e64;color:#fff}button:disabled{opacity:.4}textarea{width:100%;display:block;padding:8px;border:2px solid #9db8b1;border-radius:8px}
header{display:flex;flex-wrap:wrap;gap:8px;align-items:center;justify-content:space-between}footer{position:fixed;left:0;right:0;bottom:0;background:#fff;border-top:2px solid #226e64;padding:8px 12px;display:flex;gap:8px;justify-content:center}</style></head><body>
<header><h1>死因カードと生き物の確認</h1><select id="s" aria-label="カードを選ぶ"></select></header><p id="p" aria-live="polite"></p>
''' + '\n'.join(body + lives) + '''<label id="o" hidden>結果（ここからコピーできます）<textarea rows="8" readonly></textarea></label>
<footer><button id="b" type="button">前へ</button><button id="a" type="button" class="m">次へ</button><button id="c" type="button">結果をコピー</button></footer>
<script>(function(){var K='kingyo-card-review-8',d={},$=function(i){return document.getElementById(i)};try{d=JSON.parse(localStorage.getItem(K))||{}}catch(e){}
var S=[].slice.call(document.querySelectorAll('section')),cur=Math.min(d.live&&d.cur||0,S.length-1),sel=$('s');
S.forEach(function(s){if(s.hasAttribute('data-ok')&&!d[s.dataset.n]){var r=d[s.dataset.n]={};keys(s).forEach(function(k){r[k]='OK'})}});
function get(s){var n=s.dataset.n;return d[n]||(d[n]={})}function save(){try{localStorage.setItem(K,JSON.stringify(d))}catch(e){}}
function done(s){var r=d[s.dataset.n]||{};return keys(s).every(function(k){return r[k]})}function keys(s){return s.hasAttribute('data-v')?['絵','普段','仲よし']:['絵','文章','動き']}function no(s){return s.hasAttribute('data-v')?s.dataset.n:'No.'+s.dataset.n}function fix(s){var r=d[s.dataset.n]||{};return keys(s).filter(function(k){return r[k]==='直す'})}
function label(){S.forEach(function(s,i){sel.options[i].textContent=(fix(s).length?'△ ':done(s)?'✓ ':'　 ')+no(s)+' '+s.dataset.t});$('p').textContent=S.filter(done).length+' / '+S.length+' 件を確認ずみ'}
S.forEach(function(s){sel.add(new Option(''));[].forEach.call(s.querySelectorAll('.q'),function(q){var B=[].slice.call(q.querySelectorAll('button'));function draw(){B.forEach(function(b){b.setAttribute('aria-pressed',(d[s.dataset.n]||{})[q.dataset.k]===b.textContent)})}
B.forEach(function(b){b.onclick=function(){var r=get(s);if(r[q.dataset.k]===b.textContent)delete r[q.dataset.k];else r[q.dataset.k]=b.textContent;save();draw();label()}});draw()});
var t=s.querySelector('textarea');t.value=(d[s.dataset.n]||{}).memo||'';t.oninput=function(){get(s).memo=t.value;save()}});
function go(i){S.forEach(function(s,j){s.hidden=j!==i;if(j!==i)[].forEach.call(s.querySelectorAll('video'),function(v){v.pause()})});cur=i;d.cur=i;d.live=1;save();sel.selectedIndex=i;$('b').disabled=i===0;$('a').disabled=i===S.length-1;[].forEach.call(S[i].querySelectorAll('video'),function(v){v.currentTime=0;var p=v.play();if(p)p.catch(function(){})});scrollTo(0,0)}
$('b').onclick=function(){go(cur-1)};$('a').onclick=function(){go(cur+1)};sel.onchange=function(){go(sel.selectedIndex)};
$('c').onclick=async function(){var L=['カードと生き物の確認 '+S.filter(done).length+' / '+S.length];S.forEach(function(s){var f=fix(s),m=((d[s.dataset.n]||{}).memo||'').trim();if(f.length||m)L.push(no(s)+' '+s.dataset.t+'：'+(f.length?f.join('・')+'を直す':'メモ')+(m?'「'+m+'」':''))});if(L.length===1)L.push('直す所：なし');var un=S.filter(function(s){return !done(s)}).map(function(s){return s.dataset.n});if(un.length)L.push('まだ見ていない：'+un.join(', '));
var t=L.join('\\n'),x=$('o').querySelector('textarea'),ok=false;x.value=t;$('o').hidden=false;try{await navigator.clipboard.writeText(t);ok=true}catch(e){x.select();try{ok=document.execCommand('copy')}catch(f){}}var c=$('c');c.textContent=ok?'コピーしました':'上の文をコピー';if(!ok)$('o').scrollIntoView();setTimeout(function(){c.textContent='結果をコピー'},2000)};
label();go(cur)})()</script></body></html>''')
print('review/cards.html', os.path.getsize('review/cards.html') // 1024, 'KB', ' '.join(f'{k}:{v[1]:.0f}s' for k, v in mv.items()))
