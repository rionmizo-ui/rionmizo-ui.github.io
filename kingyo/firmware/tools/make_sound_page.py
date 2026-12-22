#!/usr/bin/env python3
"""音を決めるための試聴ページ（sound/listen.html）を作る。音は本体と同じ計算（native/soundshot.cpp）の WAV から。
使い方（kingyo/firmware で）: python3 tools/make_sound_page.py WAVのフォルダ   （ffmpeg が要る）"""
import base64, html, re, subprocess, sys
G = [('曲', [('b_main','水槽（遊んでいる間ずっと）'),('b_card','死因カード'),('b_tense','ピンチ用。作ってあるが今は鳴らない → 猫・UFO などの間に使う案'),('b_happy','うれしい時用。作ってあるが今は鳴らない → お客さんが来ている間に使う案')]),
 ('いつも鳴る音', [('s_boot','スタート'),('s_plop','新しい金魚が水に入る'),('s_drop','ごはんを入れる'),('s_chapon','粒が水に落ちる'),('s_eat','食べる'),('s_mogu','もぐもぐ'),('s_munch','ほおばる'),('s_gulp','のみこむ'),('s_brush','そうじ'),('s_net','網を入れる'),('s_pet','ふれあい・よろこぶ'),('s_nope','今はできない・失敗'),('s_blink','図鑑で選ぶ・小さい合図'),('s_card','カードが出る・なかよし'),('s_fanfare','成功・大きくいいこと'),('s_grow','大きくなる・変身')]),
 ('金魚のしぐさ', [('s_bubble','泡'),('s_pop','ぽんと出る'),('s_puff','ふくらむ'),('s_jump','ジャンプ'),('s_splash','水しぶき'),('s_boing','芸の始まり'),('s_dance','ダンス'),('s_smug','どや顔'),('s_yawn','あくび'),('s_hic','しゃっくり'),('s_sneeze','くしゃみ'),('s_pu','ぷるぷる・ぷっ'),('s_bonk','ぶつかる'),('s_koton','砂や床に落ちる')]),
 ('事件・死に際', [('s_death','死んだ時'),('s_zap','感電・UFO・停電・ガラスが割れる'),('s_suck','吸い込まれる・丸のみ'),('s_meow','猫・板前'),('s_ribbit','カエル')]),
 ('作ってあるが、今は鳴らない音', [('s_hint','ヒント'),('s_buzz','ブー'),('s_tweet','鳥'),('s_quack','アヒル'),('s_snore','いびき'),('s_spin','回転'),('s_twinkle','キラキラ')])]
d = sys.argv[1]; e = html.escape; out = []
have = {('b_' if a else 's_') + b for a, b in [(0, n) for n in re.findall(r'is\("([a-z]+)"\)', open('src/audio.cpp').read())] + [(1, n) for n in re.findall(r'^  \{"([a-z]+)", \d+, W_', open('src/audio.cpp').read(), re.M)]}
assert have == {k for _, v in G for k, _ in v}, have ^ {k for _, v in G for k, _ in v}
for t, rows in G:
    out.append(f'<h2>{e(t)}</h2>')
    for k, where in rows:
        af = 'volume=4' + (',silenceremove=stop_periods=-1:stop_duration=0.6:stop_threshold=-55dB' if k[0] == 's' else ',afade=t=out:st=18.5:d=1.5')
        mp3 = subprocess.run(['ffmpeg', '-v', 'error', '-i', f'{d}/{k}.wav', '-af', af, '-ac', '1', '-b:a', '48k', '-f', 'mp3', '-'], capture_output=True, check=True).stdout
        out.append(f'<div class="r" data-k="{k[2:]}"><button class="p" type="button" aria-label="{e(where)} を鳴らす">▶</button><div class="w">{e(where)}<small>{k[2:]}</small></div>'
                   + '<div class="c">' + ''.join(f'<button type="button" aria-pressed="false">{x}</button>' for x in ('いい', '直す', 'いらない')) + f'</div><audio preload="none" src="data:audio/mpeg;base64,{base64.b64encode(mp3).decode()}"></audio></div>')
open('sound/listen.html', 'w', encoding='utf-8').write('''<!DOCTYPE html><html lang="ja"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>bye bye 金魚 の音</title><style>
:root{color-scheme:light}body{font-family:system-ui,sans-serif;background:#eaf7f2;color:#2a1408;max-width:720px;margin:0 auto;padding:16px 16px 110px;line-height:1.5}h1{font-size:1.35rem}h2{font-size:1.05rem;margin:24px 0 6px}
.r{display:flex;flex-wrap:wrap;align-items:center;gap:8px;background:#fff;border-radius:10px;padding:8px;margin:6px 0}.w{flex:1 1 180px;min-width:0}small{display:block;color:#5d6f69}.c{display:flex;gap:4px}
button{font:inherit;border:2px solid #226e64;background:#fff;color:#226e64;border-radius:8px;min-height:44px;padding:0 10px;cursor:pointer}.p{width:48px;background:#226e64;color:#fff}.c [aria-pressed=true]{background:#226e64;color:#fff}
footer{position:fixed;left:0;right:0;bottom:0;background:#fff;border-top:2px solid #226e64;padding:10px 16px;display:flex;gap:12px;align-items:center;justify-content:center}textarea{width:100%;box-sizing:border-box;height:8em;font:inherit}</style></head><body><h1>bye bye 金魚 の音</h1>
<p>▶ で聞いて、「いい・直す・いらない」を選びます。最後に「結果をコピー」を押して、チャットに貼ってください。選ばなかった音は今のままにします。音の形は本体と同じ計算ですが、本体は小さいスピーカーなので低い音は弱く聞こえます。</p>
''' + '\n'.join(out) + '''<p id="o" hidden><label>結果（ここからコピーできます）<textarea readonly></textarea></label></p><footer><span id="n" aria-live="polite"></span><button class="p" style="width:auto" id="copy" type="button">結果をコピー</button></footer>
<script>(function(){var K='kingyo-sound',s={};try{s=JSON.parse(localStorage.getItem(K))||{}}catch(e){}var rows=[].slice.call(document.querySelectorAll('.r')),now=null;
function stop(){if(now){now.a.pause();now.a.currentTime=0;now.b.textContent='▶';now=null}}
function show(){rows.forEach(function(r){[].forEach.call(r.querySelectorAll('.c button'),function(b){b.setAttribute('aria-pressed',s[r.dataset.k]===b.textContent)})});document.getElementById('n').textContent=Object.keys(s).length+' / '+rows.length+' 個'}
rows.forEach(function(r){var b=r.querySelector('.p'),a=r.querySelector('audio');b.onclick=function(){var same=now&&now.a===a;stop();if(same)return;now={a:a,b:b};b.textContent='■';a.play().catch(stop)};a.onended=stop;
[].forEach.call(r.querySelectorAll('.c button'),function(c){c.onclick=function(){if(s[r.dataset.k]===c.textContent)delete s[r.dataset.k];else s[r.dataset.k]=c.textContent;try{localStorage.setItem(K,JSON.stringify(s))}catch(e){}show()}})});
document.getElementById('copy').onclick=async function(){var t='音の結果\\n'+['いい','直す','いらない'].map(function(v){return v+'：'+(rows.filter(function(r){return s[r.dataset.k]===v}).map(function(r){return r.dataset.k}).join('、')||'なし')}).join('\\n');var o=document.getElementById('o'),x=o.querySelector('textarea');x.value=t;o.hidden=false;var ok=false;try{await navigator.clipboard.writeText(t);ok=true}catch(e){x.select();try{ok=document.execCommand('copy')}catch(f){}}this.textContent=ok?'コピーしました':'下の文をコピー';if(!ok)o.scrollIntoView();var c=this;setTimeout(function(){c.textContent='結果をコピー'},2000)};show()})()</script></body></html>''')
