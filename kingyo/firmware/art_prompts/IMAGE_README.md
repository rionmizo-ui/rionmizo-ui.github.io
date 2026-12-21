# 画像生成 AI 用のプロンプト

ChatGPT・Gemini などの画像生成にそのまま貼る。**毎回、参考の金魚の絵を添付する**。添付する参考の絵：`art/ref_for_ai/adult44_idle_x10.png`（横向き）・`adult44_front_x10.png`（正面）・`adult44_swim_x10.png`（泳ぎ）

画像生成 AI はぴったりのドット数で出せないことが多い。出てきた絵は `kingyo/firmware/art/incoming/<日付>/` に置けば、クラウドの Claude がマス目に合わせて縮め、色をそろえてゲームに入れる。

見方：項目ごとに「英語のプロンプト」と「日本語訳」がある。**貼るのは英語のほう**（日本語訳は中身の確認用）。どれも省略なしで、そのままコピペできる。

（`python3 tools/make_art_prompts.py` で作る。手で書きかえない）

| 区分 | ファイル | 項目数 |
|---|---|---|
| 2. 金魚の基本 | [IMAGE_1_fish.md](IMAGE_1_fish.md) | 24 |
| 3. 死因 47 種 | [IMAGE_2_deaths.md](IMAGE_2_deaths.md) | 94 |
| 4. お客さん | [IMAGE_3_visitors.md](IMAGE_3_visitors.md) | 13 |
| 5. イベントの道具 | [IMAGE_4_props.md](IMAGE_4_props.md) | 20 |
| 6. アイコン・図鑑・タイトル | [IMAGE_5_icons.md](IMAGE_5_icons.md) | 137 |
