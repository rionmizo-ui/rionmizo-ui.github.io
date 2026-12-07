# 仮想プレイヤー100人の結果をまとめる：python3 tools/panel_report.py <personas.json> <結果フォルダ> <出力.csv>
import json, sys, glob, statistics as st, collections, csv, subprocess, os
pfile, rdir, outcsv = sys.argv[1:4]
P = {p['id']: p for p in json.load(open(pfile))}
here = os.path.dirname(os.path.abspath(__file__))
C = json.loads(subprocess.check_output(['node', '-e', "const L=require('%s/../out/logic.js');console.log(JSON.stringify(L.CAUSES))" % here]))
NAME = {c['id']: c['name'] for c in C}; KIND = {c['id']: c['kind'] for c in C}
R = []
for f in glob.glob(rdir + '/r_*.json'):
    try: R.append(json.loads(open(f).read().strip().splitlines()[-1]))
    except Exception as e: print('NG', f, e)
print('人数', len(R))
rows = []
for r in R:
    p = P[r['id']]; fs = r['fish']; n = len(fs); new = sum(f['isNew'] for f in fs)
    streak = best = 0
    for f in fs:
        streak = 0 if f['isNew'] else streak + 1; best = max(best, streak)
    firstRep = next((i + 1 for i, f in enumerate(fs) if not f['isNew']), None)
    rows.append(dict(id=p['id'], seg=p['seg'], age=p['age'], min=round(r['quitT'] / 60, 1), fish=n, new=new, full=sum(f['full'] for f in fs),
                     early=sum(f['life'] < 15 for f in fs), firstRep=firstRep, maxNoNew=best, evSeen=r['ev']['seen'], evOk=r['ev']['ok'],
                     mini=r['mini'], gest=r['gest'], visit=r['visit'], quit=r['quit'], mash=r['mash'], presses=r['presses'],
                     first3=' / '.join(NAME.get(f['c'], f['c']) for f in fs[:3]), errs=len(r['errs'])))
rows.sort(key=lambda x: x['id'])
with open(outcsv, 'w', newline='') as fh:
    w = csv.DictWriter(fh, fieldnames=list(rows[0].keys())); w.writeheader(); w.writerows(rows)
med = lambda k, rr=rows: st.median([x[k] for x in rr])
print('全体: 遊んだ分(中央値)', med('min'), ' 金魚数', med('fish'), ' 集めたカード', med('new'), ' 満タン率', round(sum(x['full'] for x in rows) / max(1, sum(x['fish'] for x in rows)) * 100), '%')
print('エラーあり', sum(x['errs'] > 0 for x in rows))
print('やめた理由', collections.Counter(x['quit'] for x in rows).most_common())
print('初めての「同じカード」は何匹目か(中央値)', st.median([x['firstRep'] for x in rows if x['firstRep']]))
# 何匹目で新しいカードが出る確率
pos = collections.defaultdict(lambda: [0, 0])
for r in R:
    for i, f in enumerate(r['fish']): pos[i + 1][0] += f['isNew']; pos[i + 1][1] += 1
print('N匹目が新しいカードの率', ' '.join(f"{i}:{100*a/b:.0f}%({b})" for i, (a, b) in sorted(pos.items()) if i in (1, 2, 3, 5, 8, 10, 12, 15, 20, 25)))
# 何分で何％が残っているか
for t in (1, 3, 5, 10, 15, 20, 30):
    print(f'{t}分後も遊んでいる', sum(x['min'] >= t for x in rows), '%' if len(rows) == 100 else f'/{len(rows)}')
print('層ごと')
for seg in dict.fromkeys(x['seg'] for x in rows):
    rr = [x for x in rows if x['seg'] == seg]
    print(f"  {seg}({len(rr)}): {med('min', rr)}分 金魚{med('fish', rr)} カード{med('new', rr)} 飽き退場{sum(x['quit'].startswith('同じ') for x in rr)} いらいら{sum(x['quit'].startswith('すぐ') for x in rr)} イベント正解率{round(100*sum(x['evOk'] for x in rr)/max(1,sum(x['evSeen'] for x in rr)))}% ミニ{sum(x['mini'] for x in rr)}")
cnt = collections.Counter(); firstc = collections.Counter()
for r in R:
    for i, f in enumerate(r['fish']):
        cnt[f['c']] += 1
        if i == 0: firstc[f['c']] += 1
tot = sum(cnt.values())
print('よく見た死因', ' '.join(f"{NAME[c]}{100*v/tot:.1f}%" for c, v in cnt.most_common(12)))
print('1匹目の死因', ' '.join(f"{NAME[c]}{v}" for c, v in firstc.most_common(8)))
print('だれも見なかった死因', [NAME[c] for c in NAME if cnt[c] == 0])
print('しぐさ/お客さんを見た回数(中央値)', med('gest'), med('visit'), ' ミニゲーム参加(中央値)', med('mini'))
