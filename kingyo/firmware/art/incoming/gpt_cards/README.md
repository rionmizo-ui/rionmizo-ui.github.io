# GPT で作った死因カードの絵（ユーザーが置く所）

- ユーザーの決定（2026-12-22）：**カード 40 枚を全部新しくする**。絵はユーザーが GPT で作る
- 名前は No. で始める（例 `05_burnt.png`）。No. とプロンプトは `kingyo/firmware/art_prompts/CARDS_40.md`（参考画像つきは `CARDS_40.html`）
- 取りこみ：`python3 tools/import_gpt_cards.py` → `art/new/card/preview_gpt.png` を目で見る → `python3 tools/cards_extra2h.py`
- 届いた絵から順に差しかえる。届いていないカードは今の絵のまま
- No.1 即死と No.16 飛び出したは別の死に方。即死に「水面から飛び出す絵」は使わない（ユーザーの指示）
