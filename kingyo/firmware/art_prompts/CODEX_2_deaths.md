# Codex 用のプロンプト：3. 死因 47 種

Codex にそのまま渡す（`codex exec` の引数か、TODO_FOR_CODEX.md の [X#] に貼る）。Codex はプログラムで 1 ドットずつ PNG を作る。

見方：項目ごとに「英語のプロンプト」と「日本語訳」がある。**貼るのは英語のほう**（日本語訳は中身の確認用）。どれも省略なしで、そのままコピペできる。

（`python3 tools/make_art_prompts.py` で作る。手で書きかえない）

## No.1 即死：変化のコマ（`instant_seq`・6 コマ・50×46）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/instant_seq.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 6 frame(s) of exactly 50x46 pixels in one horizontal row (image 300x46), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Frames: 1 normal goldfish, 2 blank stare with dot eyes, 3 tilted 30 degrees, 4 tilted 60 degrees, 5 tilted 90 degrees, 6 upside down (belly up) with X eyes and mouth half open. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_instant.png`. Also write a 4x enlarged preview `art/incoming/codex/instant_seq_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/instant_seq.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 50×46 ドットぴったりを 6 コマ横 1 列（画像は 300×46）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：コマ：1 ふつうの金魚、2 目が点できょとん、3 30° 傾く、4 60°、5 90°、6 ひっくり返っておなかが上・目×・口が半開き。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_instant.png`。4 倍に大きくした確認用 `art/incoming/codex/instant_seq_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.1 即死：カード（`instant_card`・1 コマ・126×83）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/instant_card.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 126x83 pixels in one horizontal row (image 126x83), RGBA. Opaque background: a simple light teal underwater tank scene filling the whole card. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): The goldfish floating belly-up near the water surface, X eyes, one small bubble rising from its mouth. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_instant.png`, `kingyo/firmware/art/ref_game/card_instant.png`. Also write a 4x enlarged preview `art/incoming/codex/instant_card_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/instant_card.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 126×83 ドットぴったりを 1 コマ横 1 列（画像は 126×83）、RGBA。背景は不透明：カード全体にうすい青緑のかんたんな水槽の中。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：水面ちかくでおなかを上にして浮く金魚、目×、口から小さな泡が 1 つ。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_instant.png`, `kingyo/firmware/art/ref_game/card_instant.png`。4 倍に大きくした確認用 `art/incoming/codex/instant_card_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.2 毒入り：変化のコマ（`poison_seq`・7 コマ・50×46）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/poison_seq.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 7 frame(s) of exactly 50x46 pixels in one horizontal row (image 350x46), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Frames: 1 normal goldfish gulping a purple pellet with green dots, 2 body turns slightly purple, 3 half purple with green spots, 4 fully purple with green spots, 5 shivering (body offset left), 6 shivering (offset right), 7 belly up, X eyes, tongue sticking out. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_poison.png`. Also write a 4x enlarged preview `art/incoming/codex/poison_seq_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/poison_seq.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 50×46 ドットぴったりを 7 コマ横 1 列（画像は 350×46）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：コマ：1 紫に緑の点の粒をごっくん、2 体が少し紫に、3 半分紫で緑のぶつぶつ、4 全部紫で緑のぶつぶつ、5 ぶるぶる（左へずれる）、6 ぶるぶる（右へ）、7 おなかが上・目×・舌をぺろっ。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_poison.png`。4 倍に大きくした確認用 `art/incoming/codex/poison_seq_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.2 毒入り：カード（`poison_card`・1 コマ・126×83）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/poison_card.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 126x83 pixels in one horizontal row (image 126x83), RGBA. Opaque background: a simple light teal underwater tank scene filling the whole card. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A purple goldfish with green spots, X eyes and tongue out, with a small skull mark floating above it. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_poison.png`, `kingyo/firmware/art/ref_game/card_poison.png`. Also write a 4x enlarged preview `art/incoming/codex/poison_card_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/poison_card.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 126×83 ドットぴったりを 1 コマ横 1 列（画像は 126×83）、RGBA。背景は不透明：カード全体にうすい青緑のかんたんな水槽の中。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：緑のぶつぶつの紫の金魚、目×で舌を出す、上に小さなドクロ。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_poison.png`, `kingyo/firmware/art/ref_game/card_poison.png`。4 倍に大きくした確認用 `art/incoming/codex/poison_card_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.3 冷凍魚：変化のコマ（`frozen_seq`・6 コマ・52×48）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/frozen_seq.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 6 frame(s) of exactly 52x48 pixels in one horizontal row (image 312x48), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Frames: 1 shivering goldfish, 2 white frost on the tail tip, 3 frost covers half the body, 4 frost covers the whole body (pale blue-white), 5 a faint square ice block forms around it, 6 solid square ice block with the frozen fish inside, X eyes. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_frozen.png`. Also write a 4x enlarged preview `art/incoming/codex/frozen_seq_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/frozen_seq.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 52×48 ドットぴったりを 6 コマ横 1 列（画像は 312×48）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：コマ：1 震える金魚、2 尾の先に白い霜、3 体の半分が霜、4 全身が霜（青白い）、5 まわりにうすい四角い氷、6 はっきりした四角い氷の中に凍った金魚・目×。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_frozen.png`。4 倍に大きくした確認用 `art/incoming/codex/frozen_seq_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.3 冷凍魚：カード（`frozen_card`・1 コマ・126×83）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/frozen_card.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 126x83 pixels in one horizontal row (image 126x83), RGBA. Opaque background: a simple light teal underwater tank scene filling the whole card. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A pale frozen goldfish inside a square block of ice, frost on its eyelashes. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_frozen.png`, `kingyo/firmware/art/ref_game/card_frozen.png`. Also write a 4x enlarged preview `art/incoming/codex/frozen_card_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/frozen_card.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 126×83 ドットぴったりを 1 コマ横 1 列（画像は 126×83）、RGBA。背景は不透明：カード全体にうすい青緑のかんたんな水槽の中。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：四角い氷の中の青白い凍った金魚、まつげに霜。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_frozen.png`, `kingyo/firmware/art/ref_game/card_frozen.png`。4 倍に大きくした確認用 `art/incoming/codex/frozen_card_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.4 頭に開花：変化のコマ（`flower_seq`・6 コマ・50×56）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/flower_seq.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 6 frame(s) of exactly 50x56 pixels in one horizontal row (image 300x56), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Frames: 1 goldfish with puffed cheeks after swallowing a seed, 2 a tiny sprout on top of the head, 3 two leaves, 4 a bud, 5 the flower opens, 6 big flower in full bloom (pink petals with a yellow center, clear outline), fish with X eyes. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_flower.png`. Also write a 4x enlarged preview `art/incoming/codex/flower_seq_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/flower_seq.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 50×56 ドットぴったりを 6 コマ横 1 列（画像は 300×56）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：コマ：1 種を飲んでほっぺがぷく、2 頭のてっぺんに小さな芽、3 双葉、4 つぼみ、5 花が開く、6 大きな花が満開（ピンクの花びらに黄色のまん中、輪郭はっきり）、金魚は目×。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_flower.png`。4 倍に大きくした確認用 `art/incoming/codex/flower_seq_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.4 頭に開花：カード（`flower_card`・1 コマ・126×83）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/flower_card.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 126x83 pixels in one horizontal row (image 126x83), RGBA. Opaque background: a simple light teal underwater tank scene filling the whole card. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A goldfish floating peacefully with a big flower blooming on its head and a few petals falling. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_flower.png`, `kingyo/firmware/art/ref_game/card_flower.png`. Also write a 4x enlarged preview `art/incoming/codex/flower_card_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/flower_card.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 126×83 ドットぴったりを 1 コマ横 1 列（画像は 126×83）、RGBA。背景は不透明：カード全体にうすい青緑のかんたんな水槽の中。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：頭に大きな花を咲かせてのんびり浮く金魚、花びらが少しちる。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_flower.png`, `kingyo/firmware/art/ref_game/card_flower.png`。4 倍に大きくした確認用 `art/incoming/codex/flower_card_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.5 自分もこんがり：変化のコマ（`burnt_seq`・6 コマ・56×50）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/burnt_seq.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 6 frame(s) of exactly 56x50 pixels in one horizontal row (image 336x50), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Frames: 1 cheeks turn bright red, 2 steam rises from the head, 3 the goldfish breathes a flame from its mouth, 4 recoil backward, 5 half grilled brown, 6 fully grilled (toasty brown with black char marks), X eyes, smoke from the head. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_burnt.png`. Also write a 4x enlarged preview `art/incoming/codex/burnt_seq_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/burnt_seq.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 56×50 ドットぴったりを 6 コマ横 1 列（画像は 336×50）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：コマ：1 ほっぺがまっ赤、2 頭から湯気、3 口から火をふく、4 反動で後ろへ、5 半分こんがり茶色、6 全部こんがり（焼き魚の茶色に黒いこげ目）・目×・頭から煙。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_burnt.png`。4 倍に大きくした確認用 `art/incoming/codex/burnt_seq_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.5 自分もこんがり：カード（`burnt_card`・1 コマ・126×83）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/burnt_card.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 126x83 pixels in one horizontal row (image 126x83), RGBA. Opaque background: a simple light teal underwater tank scene filling the whole card. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): Exactly the final grilled look: a toasty brown grilled goldfish with black char marks, X eyes, a wisp of smoke. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_burnt.png`, `kingyo/firmware/art/ref_game/card_burnt.png`. Also write a 4x enlarged preview `art/incoming/codex/burnt_card_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/burnt_card.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 126×83 ドットぴったりを 1 コマ横 1 列（画像は 126×83）、RGBA。背景は不透明：カード全体にうすい青緑のかんたんな水槽の中。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：死ぬ場面の最後と同じ見た目：黒いこげ目のあるこんがり茶色の金魚、目×、煙がひとすじ。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_burnt.png`, `kingyo/firmware/art/ref_game/card_burnt.png`。4 倍に大きくした確認用 `art/incoming/codex/burnt_card_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.6 感電：変化のコマ（`shock_seq`・4 コマ・52×48）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/shock_seq.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 4 frame(s) of exactly 52x48 pixels in one horizontal row (image 208x48), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Frames: 1 normal goldfish with a small lightning bolt, 2 X-ray look (dark body showing a white skeleton), 3 fins standing up stiff, slightly scorched, 4 floating belly up, X eyes, frizzy fins. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_shock.png`. Also write a 4x enlarged preview `art/incoming/codex/shock_seq_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/shock_seq.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 52×48 ドットぴったりを 4 コマ横 1 列（画像は 208×48）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：コマ：1 ふつうの金魚と小さないなずま、2 レントゲン（黒い体に白い骨がすける）、3 ひれがぴんと逆立つ・少しこげる、4 おなかが上・目×・ひれがちりちり。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_shock.png`。4 倍に大きくした確認用 `art/incoming/codex/shock_seq_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.6 感電：カード（`shock_card`・1 コマ・126×83）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/shock_card.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 126x83 pixels in one horizontal row (image 126x83), RGBA. Opaque background: a simple light teal underwater tank scene filling the whole card. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): An X-ray goldfish showing its white skeleton with yellow lightning bolts around it. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_shock.png`, `kingyo/firmware/art/ref_game/card_shock.png`. Also write a 4x enlarged preview `art/incoming/codex/shock_card_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/shock_card.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 126×83 ドットぴったりを 1 コマ横 1 列（画像は 126×83）、RGBA。背景は不透明：カード全体にうすい青緑のかんたんな水槽の中。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：白い骨がすけたレントゲンの金魚、まわりに黄色いいなずま。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_shock.png`, `kingyo/firmware/art/ref_game/card_shock.png`。4 倍に大きくした確認用 `art/incoming/codex/shock_card_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.7 吸い込まれた：変化のコマ（`sucked_seq`・4 コマ・60×48）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/sucked_seq.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 4 frame(s) of exactly 60x48 pixels in one horizontal row (image 240x48), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Frames: 1 surprised goldfish being pulled toward a vacuum nozzle on the right, 2 body stretches long toward the nozzle, 3 stretched even more, 4 half of the body inside the nozzle. Draw the nozzle (grey-blue plastic, 20x14) in every frame. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_sucked.png`. Also write a 4x enlarged preview `art/incoming/codex/sucked_seq_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/sucked_seq.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 60×48 ドットぴったりを 4 コマ横 1 列（画像は 240×48）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：コマ：1 右の掃除機のノズルへ引っぱられてびっくりする金魚、2 体がノズルのほうへ細長くのびる、3 もっとのびる、4 体の半分がノズルの中。ノズル（灰青のプラスチック、20×14）はどのコマにも描く。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_sucked.png`。4 倍に大きくした確認用 `art/incoming/codex/sucked_seq_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.7 吸い込まれた：カード（`sucked_card`・1 コマ・126×83）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/sucked_card.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 126x83 pixels in one horizontal row (image 126x83), RGBA. Opaque background: a simple light teal underwater tank scene filling the whole card. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A goldfish being sucked into a vacuum cleaner nozzle, stretched toward it, with suction lines. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_sucked.png`, `kingyo/firmware/art/ref_game/card_sucked.png`. Also write a 4x enlarged preview `art/incoming/codex/sucked_card_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/sucked_card.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 126×83 ドットぴったりを 1 コマ横 1 列（画像は 126×83）、RGBA。背景は不透明：カード全体にうすい青緑のかんたんな水槽の中。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：掃除機のノズルの前で吸われかけている金魚、ノズルへのびる体、吸いこむ線。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_sucked.png`, `kingyo/firmware/art/ref_game/card_sucked.png`。4 倍に大きくした確認用 `art/incoming/codex/sucked_card_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.8 磨きすぎ：変化のコマ（`overpolished_seq`・6 コマ・52×48・前の絵あり：05）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/overpolished_seq.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 6 frame(s) of exactly 52x48 pixels in one horizontal row (image 312x48), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Frames: 1 normal goldfish, 2 slightly whitened, 3 half white, 4 almost white, 5 pure glossy white, 6 pure white with a bright shine burst and sparkle pixels, X eyes. Goldfish faces left. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/05_overpolished.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_overpolished.png`. Also write a 4x enlarged preview `art/incoming/codex/overpolished_seq_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/overpolished_seq.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 52×48 ドットぴったりを 6 コマ横 1 列（画像は 312×48）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：コマ：1 ふつう、2 少し白く、3 半分白、4 ほぼ白、5 つやつやの真っ白、6 真っ白に強い光とキラキラ・目×。金魚は左向き。前に描いた絵：`kingyo/firmware/art/ref_gpt/05_overpolished.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_overpolished.png`。4 倍に大きくした確認用 `art/incoming/codex/overpolished_seq_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.8 磨きすぎ：カード（`overpolished_card`・1 コマ・126×83・前の絵あり：05）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/overpolished_card.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 126x83 pixels in one horizontal row (image 126x83), RGBA. Opaque background: a simple light teal underwater tank scene filling the whole card. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A pure white, glossy goldfish shining brightly, with a cleaning brush beside it. Goldfish faces left. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/05_overpolished.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_overpolished.png`, `kingyo/firmware/art/ref_game/card_overpolished.png`. Also write a 4x enlarged preview `art/incoming/codex/overpolished_card_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/overpolished_card.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 126×83 ドットぴったりを 1 コマ横 1 列（画像は 126×83）、RGBA。背景は不透明：カード全体にうすい青緑のかんたんな水槽の中。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：真っ白でつやつやに光る金魚と、そばにブラシ。金魚は左向き。前に描いた絵：`kingyo/firmware/art/ref_gpt/05_overpolished.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_overpolished.png`, `kingyo/firmware/art/ref_game/card_overpolished.png`。4 倍に大きくした確認用 `art/incoming/codex/overpolished_card_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.9 猫の手だった：変化のコマ（`cat_seq`・3 コマ・60×64・前の絵あり：22）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/cat_seq.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 3 frame(s) of exactly 60x64 pixels in one horizontal row (image 180x64), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Frames: 1 a big furry cat paw (grey tabby, pink paw pads, visible claws) comes down from above toward the goldfish, 2 the paw grabs the goldfish (fish surprised inside the paw), 3 the paw lifts the fish up with water drops. Goldfish faces left. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/22_cat_paw.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_cat.png`. Also write a 4x enlarged preview `art/incoming/codex/cat_seq_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/cat_seq.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 60×64 ドットぴったりを 3 コマ横 1 列（画像は 180×64）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：コマ：1 太くて大きい猫の手（灰色のしま、ピンクの肉球、爪が見える）が上から金魚へ、2 手が金魚をつかむ（手の中でびっくりする金魚）、3 しずくを落としながら持ち上げる。金魚は左向き。前に描いた絵：`kingyo/firmware/art/ref_gpt/22_cat_paw.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_cat.png`。4 倍に大きくした確認用 `art/incoming/codex/cat_seq_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.9 猫の手だった：カード（`cat_card`・1 コマ・126×83・前の絵あり：22）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/cat_card.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 126x83 pixels in one horizontal row (image 126x83), RGBA. Opaque background: a simple light teal underwater tank scene filling the whole card. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A big furry cat paw grabbing a surprised goldfish and lifting it out of the water. Goldfish faces left. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/22_cat_paw.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_cat.png`, `kingyo/firmware/art/ref_game/card_cat.png`. Also write a 4x enlarged preview `art/incoming/codex/cat_card_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/cat_card.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 126×83 ドットぴったりを 1 コマ横 1 列（画像は 126×83）、RGBA。背景は不透明：カード全体にうすい青緑のかんたんな水槽の中。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：大きな猫の手につかまれて水から出される、びっくりした金魚。金魚は左向き。前に描いた絵：`kingyo/firmware/art/ref_gpt/22_cat_paw.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_cat.png`, `kingyo/firmware/art/ref_game/card_cat.png`。4 倍に大きくした確認用 `art/incoming/codex/cat_card_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.10 鳥のおやつ：変化のコマ（`bird_seq`・4 コマ・64×56・前の絵あり：10・14）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/bird_seq.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 4 frame(s) of exactly 64x56 pixels in one horizontal row (image 256x56), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Frames: 1 goldfish jumping out of the water, 2 a bird (white and grey gull-like, not orange) swoops down, 3 the bird catches the fish in its beak, 4 the bird flies away and one feather drifts down. Goldfish faces left. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/10_bird.png`, `kingyo/firmware/art/ref_gpt/14_bird_carry.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_bird.png`. Also write a 4x enlarged preview `art/incoming/codex/bird_seq_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/bird_seq.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 64×56 ドットぴったりを 4 コマ横 1 列（画像は 256×56）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：コマ：1 水から飛び出す金魚、2 鳥（白と灰色のカモメ風。オレンジは使わない）が急降下、3 くちばしで金魚をくわえる、4 鳥が飛び去り、羽が 1 枚ひらひら落ちる。金魚は左向き。前に描いた絵：`kingyo/firmware/art/ref_gpt/10_bird.png`, `kingyo/firmware/art/ref_gpt/14_bird_carry.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_bird.png`。4 倍に大きくした確認用 `art/incoming/codex/bird_seq_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.10 鳥のおやつ：カード（`bird_card`・1 コマ・126×83・前の絵あり：10・14）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/bird_card.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 126x83 pixels in one horizontal row (image 126x83), RGBA. Opaque background: a simple light teal underwater tank scene filling the whole card. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A bird carrying a goldfish in its beak, one feather falling down. Goldfish faces left. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/10_bird.png`, `kingyo/firmware/art/ref_gpt/14_bird_carry.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_bird.png`, `kingyo/firmware/art/ref_game/card_bird.png`. Also write a 4x enlarged preview `art/incoming/codex/bird_card_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/bird_card.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 126×83 ドットぴったりを 1 コマ横 1 列（画像は 126×83）、RGBA。背景は不透明：カード全体にうすい青緑のかんたんな水槽の中。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：金魚をくわえて飛ぶ鳥、羽が 1 枚落ちてくる。金魚は左向き。前に描いた絵：`kingyo/firmware/art/ref_gpt/10_bird.png`, `kingyo/firmware/art/ref_gpt/14_bird_carry.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_bird.png`, `kingyo/firmware/art/ref_game/card_bird.png`。4 倍に大きくした確認用 `art/incoming/codex/bird_card_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.11 回りすぎ：変化のコマ（`dizzy_seq`・4 コマ・50×48）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/dizzy_seq.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 4 frame(s) of exactly 50x48 pixels in one horizontal row (image 200x48), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Frames: 1 spinning (body pointing up), 2 spinning (body pointing down), 3 wobbling with spiral eyes, 4 upside down with spiral eyes and little stars circling the head. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_dizzy.png`. Also write a 4x enlarged preview `art/incoming/codex/dizzy_seq_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/dizzy_seq.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 50×48 ドットぴったりを 4 コマ横 1 列（画像は 200×48）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：コマ：1 回転（体が上向き）、2 回転（下向き）、3 うず巻き目でふらふら、4 ひっくり返ってうず巻き目・頭のまわりに小さな星。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_dizzy.png`。4 倍に大きくした確認用 `art/incoming/codex/dizzy_seq_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.11 回りすぎ：カード（`dizzy_card`・1 コマ・126×83）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/dizzy_card.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 126x83 pixels in one horizontal row (image 126x83), RGBA. Opaque background: a simple light teal underwater tank scene filling the whole card. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A goldfish with spiral eyes and stars circling its head, wobbling. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_dizzy.png`, `kingyo/firmware/art/ref_game/card_dizzy.png`. Also write a 4x enlarged preview `art/incoming/codex/dizzy_card_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/dizzy_card.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 126×83 ドットぴったりを 1 コマ横 1 列（画像は 126×83）、RGBA。背景は不透明：カード全体にうすい青緑のかんたんな水槽の中。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：うず巻きの目、頭のまわりを星が回る、ふらふらの金魚。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_dizzy.png`, `kingyo/firmware/art/ref_game/card_dizzy.png`。4 倍に大きくした確認用 `art/incoming/codex/dizzy_card_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.12 泡と消えた：変化のコマ（`bubblegone_seq`・5 コマ・50×56）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/bubblegone_seq.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 5 frame(s) of exactly 50x56 pixels in one horizontal row (image 250x56), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Frames: 1 normal goldfish, 2 small bubbles appear on the body surface, 3 half of the body turned into bubbles, 4 only the outline shape remains made of bubbles, 5 the bubbles come apart and drift upward. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_bubblegone.png`. Also write a 4x enlarged preview `art/incoming/codex/bubblegone_seq_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/bubblegone_seq.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 50×56 ドットぴったりを 5 コマ横 1 列（画像は 250×56）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：コマ：1 ふつう、2 体の表面に小さな泡がぽつぽつ、3 体の半分が泡、4 形だけ残ってほとんど泡、5 泡がばらばらにほどけて上へ。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_bubblegone.png`。4 倍に大きくした確認用 `art/incoming/codex/bubblegone_seq_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.12 泡と消えた：カード（`bubblegone_card`・1 コマ・126×83）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/bubblegone_card.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 126x83 pixels in one horizontal row (image 126x83), RGBA. Opaque background: a simple light teal underwater tank scene filling the whole card. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A goldfish dissolving into bubbles from the tail, bubbles rising. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_bubblegone.png`, `kingyo/firmware/art/ref_game/card_bubblegone.png`. Also write a 4x enlarged preview `art/incoming/codex/bubblegone_card_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/bubblegone_card.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 126×83 ドットぴったりを 1 コマ横 1 列（画像は 126×83）、RGBA。背景は不透明：カード全体にうすい青緑のかんたんな水槽の中。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：尾のほうから泡になってほどけていく金魚、泡がのぼる。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_bubblegone.png`, `kingyo/firmware/art/ref_game/card_bubblegone.png`。4 倍に大きくした確認用 `art/incoming/codex/bubblegone_card_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.13 浮いたまま：変化のコマ（`floataway_seq`・4 コマ・50×60）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/floataway_seq.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 4 frame(s) of exactly 50x60 pixels in one horizontal row (image 200x60), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Frames: 1 goldfish starts puffing up, 2 rounder, 3 a perfect round balloon shape (36x36) with tiny fins and tail, 4 a balloon string hangs from its belly. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_floataway.png`. Also write a 4x enlarged preview `art/incoming/codex/floataway_seq_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/floataway_seq.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 50×60 ドットぴったりを 4 コマ横 1 列（画像は 200×60）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：コマ：1 ふくらみはじめる、2 もっとまるく、3 まんまるの風船（36×36）で小さなひれと尾、4 おなかから風船のひもがたれる。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_floataway.png`。4 倍に大きくした確認用 `art/incoming/codex/floataway_seq_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.13 浮いたまま：カード（`floataway_card`・1 コマ・126×83）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/floataway_card.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 126x83 pixels in one horizontal row (image 126x83), RGBA. Opaque background: a simple light teal underwater tank scene filling the whole card. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A round balloon goldfish with a string, floating up into the sky. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_floataway.png`, `kingyo/firmware/art/ref_game/card_floataway.png`. Also write a 4x enlarged preview `art/incoming/codex/floataway_card_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/floataway_card.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 126×83 ドットぴったりを 1 コマ横 1 列（画像は 126×83）、RGBA。背景は不透明：カード全体にうすい青緑のかんたんな水槽の中。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：ひものついた風船の金魚が空へのぼっていく。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_floataway.png`, `kingyo/firmware/art/ref_game/card_floataway.png`。4 倍に大きくした確認用 `art/incoming/codex/floataway_card_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.14 すくえちゃった：変化のコマ（`netted_seq`・4 コマ・50×46）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/netted_seq.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 4 frame(s) of exactly 50x46 pixels in one horizontal row (image 200x46), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Frames of the goldfish panicking inside a fishing net: 1 wide surprised eyes, open mouth, sweat drop, 2 flapping the tail up, 3 flapping the tail down, 4 almost crying. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_netted.png`. Also write a 4x enlarged preview `art/incoming/codex/netted_seq_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/netted_seq.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 50×46 ドットぴったりを 4 コマ横 1 列（画像は 200×46）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：網の中であわてる金魚のコマ：1 目を見開き・口を開け・汗、2 尾を上にばたつかせる、3 尾を下にばたつかせる、4 泣きそう。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_netted.png`。4 倍に大きくした確認用 `art/incoming/codex/netted_seq_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.14 すくえちゃった：カード（`netted_card`・1 コマ・126×83）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/netted_card.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 126x83 pixels in one horizontal row (image 126x83), RGBA. Opaque background: a simple light teal underwater tank scene filling the whole card. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): The usual goldfish panicking inside a fishing net being lifted, water splashing. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_netted.png`, `kingyo/firmware/art/ref_game/card_netted.png`. Also write a 4x enlarged preview `art/incoming/codex/netted_card_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/netted_card.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 126×83 ドットぴったりを 1 コマ横 1 列（画像は 126×83）、RGBA。背景は不透明：カード全体にうすい青緑のかんたんな水槽の中。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：持ち上げられる網の中であわてる、いつもの金魚。水しぶき。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_netted.png`, `kingyo/firmware/art/ref_game/card_netted.png`。4 倍に大きくした確認用 `art/incoming/codex/netted_card_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.15 ガラスに刺さった：変化のコマ（`stuck_seq`・3 コマ・50×48）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/stuck_seq.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 3 frame(s) of exactly 50x48 pixels in one horizontal row (image 150x48), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Frames: 1 swimming fast with the body stretched, 2 head hits the glass and squashes, 3 head stuck into the glass with cracks, only the tail sticking up. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_stuck.png`. Also write a 4x enlarged preview `art/incoming/codex/stuck_seq_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/stuck_seq.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 50×48 ドットぴったりを 3 コマ横 1 列（画像は 150×48）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：コマ：1 体をのばしていきおいよく泳ぐ、2 頭がガラスにぶつかってつぶれる、3 頭がガラスにめりこんでひび、しっぽだけぴんと立つ。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_stuck.png`。4 倍に大きくした確認用 `art/incoming/codex/stuck_seq_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.15 ガラスに刺さった：カード（`stuck_card`・1 コマ・126×83）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/stuck_card.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 126x83 pixels in one horizontal row (image 126x83), RGBA. Opaque background: a simple light teal underwater tank scene filling the whole card. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A goldfish stuck head-first in cracked glass, tail sticking straight up. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_stuck.png`, `kingyo/firmware/art/ref_game/card_stuck.png`. Also write a 4x enlarged preview `art/incoming/codex/stuck_card_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/stuck_card.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 126×83 ドットぴったりを 1 コマ横 1 列（画像は 126×83）、RGBA。背景は不透明：カード全体にうすい青緑のかんたんな水槽の中。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：ひびの入ったガラスに頭から刺さり、しっぽがぴんと立つ金魚。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_stuck.png`, `kingyo/firmware/art/ref_game/card_stuck.png`。4 倍に大きくした確認用 `art/incoming/codex/stuck_card_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.16 結んじゃった：変化のコマ（`knotted_seq`・4 コマ・48×48）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/knotted_seq.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 4 frame(s) of exactly 48x48 pixels in one horizontal row (image 192x48), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Frames: 1 curling up chasing its tail, 2 the body forms a ring, 3 twisting, 4 the body tied into one clear knot, X eyes. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_knotted.png`. Also write a 4x enlarged preview `art/incoming/codex/knotted_seq_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/knotted_seq.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 48×48 ドットぴったりを 4 コマ横 1 列（画像は 192×48）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：コマ：1 しっぽを追って丸くなる、2 体が輪になる、3 ねじれる、4 体がはっきり 1 回結ばれる・目×。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_knotted.png`。4 倍に大きくした確認用 `art/incoming/codex/knotted_seq_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.16 結んじゃった：カード（`knotted_card`・1 コマ・126×83）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/knotted_card.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 126x83 pixels in one horizontal row (image 126x83), RGBA. Opaque background: a simple light teal underwater tank scene filling the whole card. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A goldfish whose body is tied in a big clear knot. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_knotted.png`, `kingyo/firmware/art/ref_game/card_knotted.png`. Also write a 4x enlarged preview `art/incoming/codex/knotted_card_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/knotted_card.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 126×83 ドットぴったりを 1 コマ横 1 列（画像は 126×83）、RGBA。背景は不透明：カード全体にうすい青緑のかんたんな水槽の中。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：体が大きくはっきり結び目になった金魚。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_knotted.png`, `kingyo/firmware/art/ref_game/card_knotted.png`。4 倍に大きくした確認用 `art/incoming/codex/knotted_card_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.17 ぺらぺら：変化のコマ（`flat_seq`・6 コマ・56×50）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/flat_seq.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 6 frame(s) of exactly 56x50 pixels in one horizontal row (image 336x50), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Frames: 1 hits the glass after a sneeze, 2 squashed to 75% width, 3 squashed to 55%, 4 squashed to 35%, 5 paper-thin flat goldfish seen from the front, 6 the paper goldfish fluttering at an angle, X eyes. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_flat.png`. Also write a 4x enlarged preview `art/incoming/codex/flat_seq_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/flat_seq.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 56×50 ドットぴったりを 6 コマ横 1 列（画像は 336×50）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：コマ：1 くしゃみの反動でガラスにぶつかる、2 はばが 75% につぶれる、3 55%、4 35%、5 紙のようにうすい正面の金魚、6 ななめにひらひらする紙の金魚・目×。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_flat.png`。4 倍に大きくした確認用 `art/incoming/codex/flat_seq_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.17 ぺらぺら：カード（`flat_card`・1 コマ・126×83）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/flat_card.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 126x83 pixels in one horizontal row (image 126x83), RGBA. Opaque background: a simple light teal underwater tank scene filling the whole card. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A paper-thin flat goldfish fluttering down like a sheet of paper. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_flat.png`, `kingyo/firmware/art/ref_game/card_flat.png`. Also write a 4x enlarged preview `art/incoming/codex/flat_card_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/flat_card.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 126×83 ドットぴったりを 1 コマ横 1 列（画像は 126×83）、RGBA。背景は不透明：カード全体にうすい青緑のかんたんな水槽の中。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：紙のようにぺらぺらになって、ひらひら落ちる金魚。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_flat.png`, `kingyo/firmware/art/ref_game/card_flat.png`。4 倍に大きくした確認用 `art/incoming/codex/flat_card_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.18 起きなかった：変化のコマ（`nowake_seq`・3 コマ・50×60）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/nowake_seq.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 3 frame(s) of exactly 50x60 pixels in one horizontal row (image 150x60), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Frames: 1 sleeping goldfish with closed eyes and a 'z', 2 a small white-and-light-blue ghost goldfish (soul, 16x12) half out of the body, 3 the soul fully out and floating above, the body asleep below. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_nowake.png`. Also write a 4x enlarged preview `art/incoming/codex/nowake_seq_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/nowake_seq.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 50×60 ドットぴったりを 3 コマ横 1 列（画像は 150×60）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：コマ：1 目を閉じて z の寝ている金魚、2 白とうす水色の小さな魂の金魚（16×12）が体から半分出る、3 魂がぬけて上にうかび、体は下で眠ったまま。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_nowake.png`。4 倍に大きくした確認用 `art/incoming/codex/nowake_seq_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.18 起きなかった：カード（`nowake_card`・1 コマ・126×83）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/nowake_card.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 126x83 pixels in one horizontal row (image 126x83), RGBA. Opaque background: a simple light teal underwater tank scene filling the whole card. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A sleeping goldfish with its little ghost soul floating out of it. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_nowake.png`, `kingyo/firmware/art/ref_game/card_nowake.png`. Also write a 4x enlarged preview `art/incoming/codex/nowake_card_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/nowake_card.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 126×83 ドットぴったりを 1 コマ横 1 列（画像は 126×83）、RGBA。背景は不透明：カード全体にうすい青緑のかんたんな水槽の中。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：眠った金魚から、小さな魂がふわっと出ている。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_nowake.png`, `kingyo/firmware/art/ref_game/card_nowake.png`。4 倍に大きくした確認用 `art/incoming/codex/nowake_card_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.19 飛び出した：変化のコマ（`jumpout_seq`・3 コマ・52×52）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/jumpout_seq.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 3 frame(s) of exactly 52x52 pixels in one horizontal row (image 156x52), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Frames: 1 leaping out of the water with the body arched back, 2 curled in mid-air, 3 flying over the tank rim with a slightly worried face. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_jumpout.png`. Also write a 4x enlarged preview `art/incoming/codex/jumpout_seq_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/jumpout_seq.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 52×52 ドットぴったりを 3 コマ横 1 列（画像は 156×52）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：コマ：1 体をそらして水から飛び出す、2 空中で丸まる、3 少しあせった顔で水槽の縁をこえる。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_jumpout.png`。4 倍に大きくした確認用 `art/incoming/codex/jumpout_seq_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.19 飛び出した：カード（`jumpout_card`・1 コマ・126×83）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/jumpout_card.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 126x83 pixels in one horizontal row (image 126x83), RGBA. Opaque background: a simple light teal underwater tank scene filling the whole card. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A goldfish flying over the rim of the tank and out, with a splash below. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_jumpout.png`, `kingyo/firmware/art/ref_game/card_jumpout.png`. Also write a 4x enlarged preview `art/incoming/codex/jumpout_card_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/jumpout_card.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 126×83 ドットぴったりを 1 コマ横 1 列（画像は 126×83）、RGBA。背景は不透明：カード全体にうすい青緑のかんたんな水槽の中。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：水槽の縁をこえて外へ飛んでいく金魚、下に水しぶき。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_jumpout.png`, `kingyo/firmware/art/ref_game/card_jumpout.png`。4 倍に大きくした確認用 `art/incoming/codex/jumpout_card_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.20 宇宙人にさらわれた：変化のコマ（`abducted_seq`・3 コマ・50×50）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/abducted_seq.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 3 frame(s) of exactly 50x50 pixels in one horizontal row (image 150x50), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Frames of the goldfish in a tractor beam: 1 surprised, 2 spinning at an angle, 3 smaller as it is pulled up. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_abducted.png`. Also write a 4x enlarged preview `art/incoming/codex/abducted_seq_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/abducted_seq.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 50×50 ドットぴったりを 3 コマ横 1 列（画像は 150×50）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：光線の中の金魚のコマ：1 びっくり、2 ななめに回る、3 吸い上げられて小さく。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_abducted.png`。4 倍に大きくした確認用 `art/incoming/codex/abducted_seq_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.20 宇宙人にさらわれた：カード（`abducted_card`・1 コマ・126×83）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/abducted_card.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 126x83 pixels in one horizontal row (image 126x83), RGBA. Opaque background: a simple light teal underwater tank scene filling the whole card. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A UFO pulling a goldfish up with a wide green beam of light. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_abducted.png`, `kingyo/firmware/art/ref_game/card_abducted.png`. Also write a 4x enlarged preview `art/incoming/codex/abducted_card_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/abducted_card.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 126×83 ドットぴったりを 1 コマ横 1 列（画像は 126×83）、RGBA。背景は不透明：カード全体にうすい青緑のかんたんな水槽の中。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：UFO の太い緑の光線で吸い上げられる金魚。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_abducted.png`, `kingyo/firmware/art/ref_game/card_abducted.png`。4 倍に大きくした確認用 `art/incoming/codex/abducted_card_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.21 寿司にされた：変化のコマ（`sushi_seq`・7 コマ・58×68・前の絵あり：07）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/sushi_seq.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 7 frame(s) of exactly 58x68 pixels in one horizontal row (image 406x68), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Frames: 1 a chef's arm in a white sleeve holding a knife comes down (hand only, no face), 2 the hand grips the goldfish, 3 the fish is placed on a block of sushi rice, 4 pressed, 5 shaped, 6 almost nigiri, 7 the goldfish as nigiri sushi on rice, X eyes. Goldfish faces left. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/07_sushi.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_sushi.png`. Also write a 4x enlarged preview `art/incoming/codex/sushi_seq_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/sushi_seq.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 58×68 ドットぴったりを 7 コマ横 1 列（画像は 406×68）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：コマ：1 白い袖の板前の腕が包丁を持って下りてくる（手だけ、顔なし）、2 手が金魚をにぎる、3 シャリの上にのせる、4 にぎる、5 形をととのえる、6 ほぼにぎり、7 シャリの上のにぎり寿司になった金魚・目×。金魚は左向き。前に描いた絵：`kingyo/firmware/art/ref_gpt/07_sushi.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_sushi.png`。4 倍に大きくした確認用 `art/incoming/codex/sushi_seq_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.21 寿司にされた：カード（`sushi_card`・1 コマ・126×83・前の絵あり：07）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/sushi_card.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 126x83 pixels in one horizontal row (image 126x83), RGBA. Opaque background: a simple light teal underwater tank scene filling the whole card. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A goldfish turned into nigiri sushi on rice, a chef's hand in a white sleeve beside it. Goldfish faces left. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/07_sushi.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_sushi.png`, `kingyo/firmware/art/ref_game/card_sushi.png`. Also write a 4x enlarged preview `art/incoming/codex/sushi_card_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/sushi_card.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 126×83 ドットぴったりを 1 コマ横 1 列（画像は 126×83）、RGBA。背景は不透明：カード全体にうすい青緑のかんたんな水槽の中。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：シャリにのったにぎり寿司の金魚、そばに白い袖の板前の手。金魚は左向き。前に描いた絵：`kingyo/firmware/art/ref_gpt/07_sushi.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_sushi.png`, `kingyo/firmware/art/ref_game/card_sushi.png`。4 倍に大きくした確認用 `art/incoming/codex/sushi_card_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.22 隕石直撃：変化のコマ（`meteor_seq`・3 コマ・52×52）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/meteor_seq.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 3 frame(s) of exactly 52x52 pixels in one horizontal row (image 156x52), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Frames: 1 the instant a flaming meteor hits the goldfish (fish squashed), 2 scorched with X eyes, 3 the meteor resting on its head. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_meteor.png`. Also write a 4x enlarged preview `art/incoming/codex/meteor_seq_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/meteor_seq.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 52×52 ドットぴったりを 3 コマ横 1 列（画像は 156×52）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：コマ：1 燃える隕石が金魚に当たる瞬間（金魚がつぶれる）、2 こげて目×、3 頭に隕石がのる。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_meteor.png`。4 倍に大きくした確認用 `art/incoming/codex/meteor_seq_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.22 隕石直撃：カード（`meteor_card`・1 コマ・126×83）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/meteor_card.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 126x83 pixels in one horizontal row (image 126x83), RGBA. Opaque background: a simple light teal underwater tank scene filling the whole card. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A burning meteor with a fire trail falling onto a goldfish. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_meteor.png`, `kingyo/firmware/art/ref_game/card_meteor.png`. Also write a 4x enlarged preview `art/incoming/codex/meteor_card_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/meteor_card.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 126×83 ドットぴったりを 1 コマ横 1 列（画像は 126×83）、RGBA。背景は不透明：カード全体にうすい青緑のかんたんな水槽の中。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：火の尾を引く燃える隕石が金魚に落ちてくる。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_meteor.png`, `kingyo/firmware/art/ref_game/card_meteor.png`。4 倍に大きくした確認用 `art/incoming/codex/meteor_card_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.23 おばけになった：変化のコマ（`possessed_seq`・6 コマ・56×52・前の絵あり：17・29）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/possessed_seq.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 6 frame(s) of exactly 56x52 pixels in one horizontal row (image 336x52), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Frames: 1 normal goldfish, 2 starting to turn pale, 3 half white-and-light-blue, 4 ghostly white, 5 the bottom becomes a wavy ghost hem, 6 a white ghost goldfish floating up. Goldfish faces left. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/17_possessed.png`, `kingyo/firmware/art/ref_gpt/29_possessed_end.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_possessed.png`. Also write a 4x enlarged preview `art/incoming/codex/possessed_seq_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/possessed_seq.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 56×52 ドットぴったりを 6 コマ横 1 列（画像は 336×52）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：コマ：1 ふつう、2 白っぽくなりはじめる、3 半分が白とうす水色、4 おばけの白、5 下が波形のおばけのすそになる、6 白いおばけの金魚がふわっとのぼる。金魚は左向き。前に描いた絵：`kingyo/firmware/art/ref_gpt/17_possessed.png`, `kingyo/firmware/art/ref_gpt/29_possessed_end.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_possessed.png`。4 倍に大きくした確認用 `art/incoming/codex/possessed_seq_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.23 おばけになった：カード（`possessed_card`・1 コマ・126×83・前の絵あり：17・29）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/possessed_card.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 126x83 pixels in one horizontal row (image 126x83), RGBA. Opaque background: a simple light teal underwater tank scene filling the whole card. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A ghost goldfish (white with a wavy hem) floating up with a blue will-o'-the-wisp. Goldfish faces left. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/17_possessed.png`, `kingyo/firmware/art/ref_gpt/29_possessed_end.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_possessed.png`, `kingyo/firmware/art/ref_game/card_possessed.png`. Also write a 4x enlarged preview `art/incoming/codex/possessed_card_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/possessed_card.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 126×83 ドットぴったりを 1 コマ横 1 列（画像は 126×83）、RGBA。背景は不透明：カード全体にうすい青緑のかんたんな水槽の中。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：白くてすそが波形のおばけ金魚が、青いひとだまとふわふわのぼる。金魚は左向き。前に描いた絵：`kingyo/firmware/art/ref_gpt/17_possessed.png`, `kingyo/firmware/art/ref_gpt/29_possessed_end.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_possessed.png`, `kingyo/firmware/art/ref_game/card_possessed.png`。4 倍に大きくした確認用 `art/incoming/codex/possessed_card_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.24 釣られた：変化のコマ（`fished_seq`・3 コマ・50×60）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/fished_seq.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 3 frame(s) of exactly 50x60 pixels in one horizontal row (image 150x60), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Frames: 1 the goldfish bites a worm on a fishing hook, 2 its lips are pulled upward by the hook and the body stretches, 3 flapping its tail in panic while pulled up. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_fished.png`. Also write a 4x enlarged preview `art/incoming/codex/fished_seq_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/fished_seq.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 50×60 ドットぴったりを 3 コマ横 1 列（画像は 150×60）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：コマ：1 釣り針のミミズに食いつく、2 くちびるが針で上へ引っぱられ体がのびる、3 引き上げられながら尾をばたばた。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_fished.png`。4 倍に大きくした確認用 `art/incoming/codex/fished_seq_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.24 釣られた：カード（`fished_card`・1 コマ・126×83）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/fished_card.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 126x83 pixels in one horizontal row (image 126x83), RGBA. Opaque background: a simple light teal underwater tank scene filling the whole card. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A goldfish clearly pulled up out of the water by a fishing line hooked in its lips. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_fished.png`, `kingyo/firmware/art/ref_game/card_fished.png`. Also write a 4x enlarged preview `art/incoming/codex/fished_card_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/fished_card.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 126×83 ドットぴったりを 1 コマ横 1 列（画像は 126×83）、RGBA。背景は不透明：カード全体にうすい青緑のかんたんな水槽の中。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：くちびるに針がかかって、釣り糸で水の外へ引き上げられる金魚（分かりやすく）。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_fished.png`, `kingyo/firmware/art/ref_game/card_fished.png`。4 倍に大きくした確認用 `art/incoming/codex/fished_card_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.25 のぼせた：変化のコマ（`boiled_seq`・4 コマ・50×50）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/boiled_seq.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 4 frame(s) of exactly 50x50 pixels in one horizontal row (image 200x50), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Frames: 1 slightly red, 2 red, 3 bright red with steam, 4 wobbling with X eyes, bright red, steam. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_boiled.png`. Also write a 4x enlarged preview `art/incoming/codex/boiled_seq_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/boiled_seq.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 50×50 ドットぴったりを 4 コマ横 1 列（画像は 200×50）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：コマ：1 少し赤い、2 赤い、3 まっ赤で湯気、4 目×でふらふら・まっ赤・湯気。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_boiled.png`。4 倍に大きくした確認用 `art/incoming/codex/boiled_seq_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.25 のぼせた：カード（`boiled_card`・1 コマ・126×83）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/boiled_card.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 126x83 pixels in one horizontal row (image 126x83), RGBA. Opaque background: a simple light teal underwater tank scene filling the whole card. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A bright red overheated goldfish with X eyes and steam. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_boiled.png`, `kingyo/firmware/art/ref_game/card_boiled.png`. Also write a 4x enlarged preview `art/incoming/codex/boiled_card_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/boiled_card.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 126×83 ドットぴったりを 1 コマ横 1 列（画像は 126×83）、RGBA。背景は不透明：カード全体にうすい青緑のかんたんな水槽の中。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：まっ赤にのぼせた金魚、目×、湯気。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_boiled.png`, `kingyo/firmware/art/ref_game/card_boiled.png`。4 倍に大きくした確認用 `art/incoming/codex/boiled_card_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.26 写真になった：変化のコマ（`photo_seq`・3 コマ・50×50）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/photo_seq.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 3 frame(s) of exactly 50x50 pixels in one horizontal row (image 150x50), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Frames: 1 dazzled by a camera flash, squinting, 2 the body flattens, 3 the goldfish inside a framed photo (30x24 frame). Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_photo.png`. Also write a 4x enlarged preview `art/incoming/codex/photo_seq_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/photo_seq.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 50×50 ドットぴったりを 3 コマ横 1 列（画像は 150×50）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：コマ：1 カメラのフラッシュでまぶしそうに目を細める、2 体が平たくなる、3 額縁の写真（30×24）の中の金魚。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_photo.png`。4 倍に大きくした確認用 `art/incoming/codex/photo_seq_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.26 写真になった：カード（`photo_card`・1 コマ・126×83）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/photo_card.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 126x83 pixels in one horizontal row (image 126x83), RGBA. Opaque background: a simple light teal underwater tank scene filling the whole card. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A framed photograph of the goldfish lying on the sand. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_photo.png`, `kingyo/firmware/art/ref_game/card_photo.png`. Also write a 4x enlarged preview `art/incoming/codex/photo_card_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/photo_card.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 126×83 ドットぴったりを 1 コマ横 1 列（画像は 126×83）、RGBA。背景は不透明：カード全体にうすい青緑のかんたんな水槽の中。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：砂の上に落ちた、金魚が写った額縁の写真。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_photo.png`, `kingyo/firmware/art/ref_game/card_photo.png`。4 倍に大きくした確認用 `art/incoming/codex/photo_card_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.27 ハトにされた：変化のコマ（`pigeon_seq`・10 コマ・60×66・前の絵あり：08）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/pigeon_seq.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 10 frame(s) of exactly 60x66 pixels in one horizontal row (image 600x66), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Frames: 1 a black top hat is put on the goldfish, 2 only the tail sticks out under the hat, 3 the hat wobbles, 4 smoke puffs out, 5 white feathers appear in the smoke, 6 half goldfish half white pigeon, 7 a white pigeon head appears, 8 the pigeon stands under the hat, 9 the pigeon spreads its wings, 10 the white pigeon about to fly away. Smooth transformation. Goldfish faces left. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/08_pigeon.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_pigeon.png`. Also write a 4x enlarged preview `art/incoming/codex/pigeon_seq_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/pigeon_seq.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 60×66 ドットぴったりを 10 コマ横 1 列（画像は 600×66）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：コマ：1 金魚に黒いシルクハットをかぶせる、2 帽子の下から尾だけ見える、3 帽子がゆれる、4 けむりがぽわっ、5 けむりの中に白い羽、6 半分金魚・半分白いハト、7 白いハトの頭が出る、8 帽子の下にハトが立つ、9 ハトが羽を広げる、10 白いハトが飛び立つところ。なめらかに変わるように。金魚は左向き。前に描いた絵：`kingyo/firmware/art/ref_gpt/08_pigeon.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_pigeon.png`。4 倍に大きくした確認用 `art/incoming/codex/pigeon_seq_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.27 ハトにされた：カード（`pigeon_card`・1 コマ・126×83・前の絵あり：08）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/pigeon_card.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 126x83 pixels in one horizontal row (image 126x83), RGBA. Opaque background: a simple light teal underwater tank scene filling the whole card. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A white pigeon bursting out of a magician's black top hat. Goldfish faces left. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/08_pigeon.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_pigeon.png`, `kingyo/firmware/art/ref_game/card_pigeon.png`. Also write a 4x enlarged preview `art/incoming/codex/pigeon_card_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/pigeon_card.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 126×83 ドットぴったりを 1 コマ横 1 列（画像は 126×83）、RGBA。背景は不透明：カード全体にうすい青緑のかんたんな水槽の中。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：手品師の黒いシルクハットから白いハトが飛び出す。金魚は左向き。前に描いた絵：`kingyo/firmware/art/ref_gpt/08_pigeon.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_pigeon.png`, `kingyo/firmware/art/ref_game/card_pigeon.png`。4 倍に大きくした確認用 `art/incoming/codex/pigeon_card_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.28 散髪されすぎ：変化のコマ（`haircut_seq`・4 コマ・50×46）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/haircut_seq.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 4 frame(s) of exactly 50x46 pixels in one horizontal row (image 200x46), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Frames: 1 normal goldfish, 2 fins cut short, 3 tail cut short too, 4 no fins and no tail, a smooth round body, X eyes. Same art style as the normal goldfish. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_haircut.png`. Also write a 4x enlarged preview `art/incoming/codex/haircut_seq_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/haircut_seq.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 50×46 ドットぴったりを 4 コマ横 1 列（画像は 200×46）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：コマ：1 ふつう、2 ひれが短く切られる、3 尾も短く、4 ひれも尾もない、つるんとしたまるい体・目×。ふつうの金魚と同じ絵柄で。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_haircut.png`。4 倍に大きくした確認用 `art/incoming/codex/haircut_seq_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.28 散髪されすぎ：カード（`haircut_card`・1 コマ・126×83）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/haircut_card.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 126x83 pixels in one horizontal row (image 126x83), RGBA. Opaque background: a simple light teal underwater tank scene filling the whole card. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A crab's claw next to a perfectly round goldfish with no fins and no tail. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_haircut.png`, `kingyo/firmware/art/ref_game/card_haircut.png`. Also write a 4x enlarged preview `art/incoming/codex/haircut_card_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/haircut_card.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 126×83 ドットぴったりを 1 コマ横 1 列（画像は 126×83）、RGBA。背景は不透明：カード全体にうすい青緑のかんたんな水槽の中。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：カニのはさみと、ひれも尾もないつるつるの金魚（分かりやすく）。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_haircut.png`, `kingyo/firmware/art/ref_game/card_haircut.png`。4 倍に大きくした確認用 `art/incoming/codex/haircut_card_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.29 カメにつぶされた：変化のコマ（`squashed_seq`・3 コマ・56×40）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/squashed_seq.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 3 frame(s) of exactly 56x40 pixels in one horizontal row (image 168x40), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Frames: 1 squashed a little (wider, shorter), 2 squashed more, 3 completely flat (1.4x width, half height) with X eyes, face drawn so it looks natural when peeking out from under a turtle shell. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_squashed.png`. Also write a 4x enlarged preview `art/incoming/codex/squashed_seq_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/squashed_seq.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 56×40 ドットぴったりを 3 コマ横 1 列（画像は 168×40）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：コマ：1 少しつぶれる（はばが広く、高さが低く）、2 もっとつぶれる、3 ぺちゃんこ（はば 1.4 倍・高さ半分）・目×。カメの甲羅の下から顔をのぞかせても自然に見えるように。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_squashed.png`。4 倍に大きくした確認用 `art/incoming/codex/squashed_seq_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.29 カメにつぶされた：カード（`squashed_card`・1 コマ・126×83）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/squashed_card.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 126x83 pixels in one horizontal row (image 126x83), RGBA. Opaque background: a simple light teal underwater tank scene filling the whole card. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A flattened goldfish peeking out from under a turtle's shell. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_squashed.png`, `kingyo/firmware/art/ref_game/card_squashed.png`. Also write a 4x enlarged preview `art/incoming/codex/squashed_card_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/squashed_card.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 126×83 ドットぴったりを 1 コマ横 1 列（画像は 126×83）、RGBA。背景は不透明：カード全体にうすい青緑のかんたんな水槽の中。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：カメの甲羅の下からはみ出した、ぺちゃんこの金魚。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_squashed.png`, `kingyo/firmware/art/ref_game/card_squashed.png`。4 倍に大きくした確認用 `art/incoming/codex/squashed_card_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.30 まねして抜けなくなった：変化のコマ（`loach_seq`・3 コマ・50×50・前の絵あり：23）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/loach_seq.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 3 frame(s) of exactly 50x50 pixels in one horizontal row (image 150x50), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Frames: 1 diving head-first into a clear sand mound, 2 half buried, 3 only the tail sticking out of the sand, flapping. The sand mound (40x14) is grainy with small pebbles and clearly reads as soil. Goldfish faces left. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/23_loach.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_loach.png`. Also write a 4x enlarged preview `art/incoming/codex/loach_seq_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/loach_seq.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 50×50 ドットぴったりを 3 コマ横 1 列（画像は 150×50）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：コマ：1 頭からはっきりした砂の山へもぐる、2 半分うまる、3 しっぽだけ砂から出てぱたぱた。砂の山（40×14）はつぶつぶで小石まじり、ひと目で土と分かるように。金魚は左向き。前に描いた絵：`kingyo/firmware/art/ref_gpt/23_loach.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_loach.png`。4 倍に大きくした確認用 `art/incoming/codex/loach_seq_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.30 まねして抜けなくなった：カード（`loach_card`・1 コマ・126×83・前の絵あり：23）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/loach_card.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 126x83 pixels in one horizontal row (image 126x83), RGBA. Opaque background: a simple light teal underwater tank scene filling the whole card. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): Only a goldfish tail sticking out of a sand mound, with a loach next to it. Goldfish faces left. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/23_loach.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_loach.png`, `kingyo/firmware/art/ref_game/card_loach.png`. Also write a 4x enlarged preview `art/incoming/codex/loach_card_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/loach_card.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 126×83 ドットぴったりを 1 コマ横 1 列（画像は 126×83）、RGBA。背景は不透明：カード全体にうすい青緑のかんたんな水槽の中。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：砂の山からしっぽだけ出た金魚、となりにドジョウ（分かりやすく）。金魚は左向き。前に描いた絵：`kingyo/firmware/art/ref_gpt/23_loach.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_loach.png`, `kingyo/firmware/art/ref_game/card_loach.png`。4 倍に大きくした確認用 `art/incoming/codex/loach_card_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.31 ナマズにのまれた：変化のコマ（`catfish_seq`・3 コマ・50×46・前の絵あり：12・15）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/catfish_seq.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 3 frame(s) of exactly 50x46 pixels in one horizontal row (image 150x46), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Frames of the goldfish being sucked in: 1 curious face with a '?' approaching, 2 surprised, 3 stretched toward a mouth on the left. Goldfish faces left. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/12_catfish_open.png`, `kingyo/firmware/art/ref_gpt/15_catfish.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_catfish.png`. Also write a 4x enlarged preview `art/incoming/codex/catfish_seq_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/catfish_seq.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 50×46 ドットぴったりを 3 コマ横 1 列（画像は 150×46）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：吸いこまれる金魚のコマ：1「?」で興味しんしんに近づく、2 びっくり、3 左の口のほうへのびる。金魚は左向き。前に描いた絵：`kingyo/firmware/art/ref_gpt/12_catfish_open.png`, `kingyo/firmware/art/ref_gpt/15_catfish.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_catfish.png`。4 倍に大きくした確認用 `art/incoming/codex/catfish_seq_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.31 ナマズにのまれた：カード（`catfish_card`・1 コマ・126×83・前の絵あり：12・15）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/catfish_card.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 126x83 pixels in one horizontal row (image 126x83), RGBA. Opaque background: a simple light teal underwater tank scene filling the whole card. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A goldfish being sucked into the wide-open mouth of a big catfish. Goldfish faces left. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/12_catfish_open.png`, `kingyo/firmware/art/ref_gpt/15_catfish.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_catfish.png`, `kingyo/firmware/art/ref_game/card_catfish.png`. Also write a 4x enlarged preview `art/incoming/codex/catfish_card_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/catfish_card.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 126×83 ドットぴったりを 1 コマ横 1 列（画像は 126×83）、RGBA。背景は不透明：カード全体にうすい青緑のかんたんな水槽の中。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：大きく開いたナマズの口に吸いこまれる金魚。金魚は左向き。前に描いた絵：`kingyo/firmware/art/ref_gpt/12_catfish_open.png`, `kingyo/firmware/art/ref_gpt/15_catfish.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_catfish.png`, `kingyo/firmware/art/ref_game/card_catfish.png`。4 倍に大きくした確認用 `art/incoming/codex/catfish_card_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.32 エビにけられた：変化のコマ（`kicked_seq`・3 コマ・60×60）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/kicked_seq.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 3 frame(s) of exactly 60x60 pixels in one horizontal row (image 180x60), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Frames: 1 kicked, flying, 2 spinning toward the viewer, 3 big front view smashed against the screen glass, one side of the face dented, X eyes. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_kicked.png`. Also write a 4x enlarged preview `art/incoming/codex/kicked_seq_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/kicked_seq.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 60×60 ドットぴったりを 3 コマ横 1 列（画像は 180×60）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：コマ：1 けられて飛ぶ、2 こちらへ回りながら飛んでくる、3 画面のガラスにべちゃっとつぶれた大きな正面の顔・片側がへこむ・目×。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_kicked.png`。4 倍に大きくした確認用 `art/incoming/codex/kicked_seq_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.32 エビにけられた：カード（`kicked_card`・1 コマ・126×83）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/kicked_card.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 126x83 pixels in one horizontal row (image 126x83), RGBA. Opaque background: a simple light teal underwater tank scene filling the whole card. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A goldfish's face with one side dented from a shrimp's kick. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_kicked.png`, `kingyo/firmware/art/ref_game/card_kicked.png`. Also write a 4x enlarged preview `art/incoming/codex/kicked_card_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/kicked_card.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 126×83 ドットぴったりを 1 コマ横 1 列（画像は 126×83）、RGBA。背景は不透明：カード全体にうすい青緑のかんたんな水槽の中。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：エビにけられて顔の片側がへこんだ金魚。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_kicked.png`, `kingyo/firmware/art/ref_game/card_kicked.png`。4 倍に大きくした確認用 `art/incoming/codex/kicked_card_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.33 バグった：変化のコマ（`bug_seq`・3 コマ・50×46）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/bug_seq.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 3 frame(s) of exactly 50x46 pixels in one horizontal row (image 150x46), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Glitch frames of the goldfish: 1 horizontal slices shifted sideways, 2 wrong colors in blocks, 3 missing pixels in a checker pattern. Eyes wide open. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_bug.png`. Also write a 4x enlarged preview `art/incoming/codex/bug_seq_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/bug_seq.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 50×46 ドットぴったりを 3 コマ横 1 列（画像は 150×46）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：バグった金魚のコマ：1 横にスライスされてずれる、2 四角いかたまりで色がおかしい、3 市松もようにドットが欠ける。目は大きく見開く。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_bug.png`。4 倍に大きくした確認用 `art/incoming/codex/bug_seq_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.33 バグった：カード（`bug_card`・1 コマ・126×83）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/bug_card.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 126x83 pixels in one horizontal row (image 126x83), RGBA. Opaque background: a simple light teal underwater tank scene filling the whole card. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A glitched goldfish with shifted slices and wrong-colored blocks. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_bug.png`, `kingyo/firmware/art/ref_game/card_bug.png`. Also write a 4x enlarged preview `art/incoming/codex/bug_card_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/bug_card.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 126×83 ドットぴったりを 1 コマ横 1 列（画像は 126×83）、RGBA。背景は不透明：カード全体にうすい青緑のかんたんな水槽の中。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：横にずれて色がまだらになった、バグった金魚。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_bug.png`, `kingyo/firmware/art/ref_game/card_bug.png`。4 倍に大きくした確認用 `art/incoming/codex/bug_card_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.34 アヒルに交代：変化のコマ（`duck_seq`・3 コマ・50×46）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/duck_seq.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 3 frame(s) of exactly 50x46 pixels in one horizontal row (image 150x46), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Frames: 1 surprised goldfish being scrubbed, 2 turning whitish, 3 pure shiny white. Separately draw a lemon-yellow rubber duck toy (16x13) floating, 2 frames bobbing. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_duck.png`. Also write a 4x enlarged preview `art/incoming/codex/duck_seq_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/duck_seq.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 50×46 ドットぴったりを 3 コマ横 1 列（画像は 150×46）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：コマ：1 みがかれてびっくり、2 白っぽく、3 真っ白でぴかぴか。べつに、水に浮かぶレモン寄りの黄色のアヒルのおもちゃ（16×13）、ゆれる 2 コマ。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_duck.png`。4 倍に大きくした確認用 `art/incoming/codex/duck_seq_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.34 アヒルに交代：カード（`duck_card`・1 コマ・126×83）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/duck_card.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 126x83 pixels in one horizontal row (image 126x83), RGBA. Opaque background: a simple light teal underwater tank scene filling the whole card. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A yellow rubber duck floating at the surface while a white goldfish vanishes in a puff of smoke. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_duck.png`, `kingyo/firmware/art/ref_game/card_duck.png`. Also write a 4x enlarged preview `art/incoming/codex/duck_card_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/duck_card.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 126×83 ドットぴったりを 1 コマ横 1 列（画像は 126×83）、RGBA。背景は不透明：カード全体にうすい青緑のかんたんな水槽の中。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：水面にうかぶ黄色いアヒルと、けむりの中で消えかける白い金魚（分かりやすく）。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_duck.png`, `kingyo/firmware/art/ref_game/card_duck.png`。4 倍に大きくした確認用 `art/incoming/codex/duck_card_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.35 コケまみれ：変化のコマ（`moss_seq`・5 コマ・52×52）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/moss_seq.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 5 frame(s) of exactly 52x52 pixels in one horizontal row (image 260x52), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Frames: green fluffy moss grows on the goldfish: 1 10% (a few spots), 2 30%, 3 50%, 4 75%, 5 100% covered in fluffy moss with a red-and-white mushroom and a tiny flower on the head, sleepy eyes. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_moss.png`. Also write a 4x enlarged preview `art/incoming/codex/moss_seq_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/moss_seq.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 52×52 ドットぴったりを 5 コマ横 1 列（画像は 260×52）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：コマ：金魚にもこもこの緑のコケが生える：1 10%（ぽつぽつ）、2 30%、3 50%、4 75%、5 全身もこもこ・頭に赤に白い点のキノコと小さな花・ねむい目。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_moss.png`。4 倍に大きくした確認用 `art/incoming/codex/moss_seq_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.35 コケまみれ：カード（`moss_card`・1 コマ・126×83）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/moss_card.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 126x83 pixels in one horizontal row (image 126x83), RGBA. Opaque background: a simple light teal underwater tank scene filling the whole card. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A goldfish completely covered in fluffy green moss with a mushroom on its head. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_moss.png`. Also write a 4x enlarged preview `art/incoming/codex/moss_card_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/moss_card.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 126×83 ドットぴったりを 1 コマ横 1 列（画像は 126×83）、RGBA。背景は不透明：カード全体にうすい青緑のかんたんな水槽の中。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：もこもこの緑のコケにおおわれた金魚、頭にキノコ。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_moss.png`。4 倍に大きくした確認用 `art/incoming/codex/moss_card_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.36 緊張で石化：変化のコマ（`stone_seq`・6 コマ・54×44・前の絵あり：06）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/stone_seq.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 6 frame(s) of exactly 54x44 pixels in one horizontal row (image 324x44), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Frames: 1 normal goldfish looking tense, 2 the tail turns to grey stone, 3 half stone, 4 mostly stone, 5 all stone (rough grey texture), 6 stone with cracks. Goldfish faces left. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/06_stone.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_stone.png`. Also write a 4x enlarged preview `art/incoming/codex/stone_seq_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/stone_seq.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 54×44 ドットぴったりを 6 コマ横 1 列（画像は 324×44）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：コマ：1 ふつう（緊張した顔）、2 尾が灰色の石に、3 半分石、4 ほとんど石、5 全部石（ごつごつした灰色）、6 石にひび。金魚は左向き。前に描いた絵：`kingyo/firmware/art/ref_gpt/06_stone.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_stone.png`。4 倍に大きくした確認用 `art/incoming/codex/stone_seq_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.36 緊張で石化：カード（`stone_card`・1 コマ・126×83・前の絵あり：06）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/stone_card.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 126x83 pixels in one horizontal row (image 126x83), RGBA. Opaque background: a simple light teal underwater tank scene filling the whole card. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A grey stone goldfish statue with cracks, sitting on the sand. Goldfish faces left. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/06_stone.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_stone.png`. Also write a 4x enlarged preview `art/incoming/codex/stone_card_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/stone_card.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 126×83 ドットぴったりを 1 コマ横 1 列（画像は 126×83）、RGBA。背景は不透明：カード全体にうすい青緑のかんたんな水槽の中。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：砂の上の、ひびが入った灰色の石の金魚。金魚は左向き。前に描いた絵：`kingyo/firmware/art/ref_gpt/06_stone.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_stone.png`。4 倍に大きくした確認用 `art/incoming/codex/stone_card_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.37 分裂失敗：変化のコマ（`split_seq`・6 コマ・60×52・前の絵あり：21・25）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/split_seq.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 6 frame(s) of exactly 60x52 pixels in one horizontal row (image 360x52), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Frames: 1 normal, 2 the head bulges, 3 two heads, 4 two and a half heads, 5 three heads, 6 struggling with three heads. Goldfish faces left. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/21_split.png`, `kingyo/firmware/art/ref_gpt/25_split_end.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_split.png`. Also write a 4x enlarged preview `art/incoming/codex/split_seq_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/split_seq.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 60×52 ドットぴったりを 6 コマ横 1 列（画像は 360×52）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：コマ：1 ふつう、2 頭がふくらむ、3 頭が 2 つ、4 2 つ半、5 3 つ、6 頭 3 つでもがく。金魚は左向き。前に描いた絵：`kingyo/firmware/art/ref_gpt/21_split.png`, `kingyo/firmware/art/ref_gpt/25_split_end.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_split.png`。4 倍に大きくした確認用 `art/incoming/codex/split_seq_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.37 分裂失敗：カード（`split_card`・1 コマ・126×83・前の絵あり：21・25）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/split_card.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 126x83 pixels in one horizontal row (image 126x83), RGBA. Opaque background: a simple light teal underwater tank scene filling the whole card. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A goldfish with three heads looking at each other in confusion. Goldfish faces left. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/21_split.png`, `kingyo/firmware/art/ref_gpt/25_split_end.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_split.png`. Also write a 4x enlarged preview `art/incoming/codex/split_card_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/split_card.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 126×83 ドットぴったりを 1 コマ横 1 列（画像は 126×83）、RGBA。背景は不透明：カード全体にうすい青緑のかんたんな水槽の中。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：頭が 3 つの金魚が、おたがいを見てこまっている。金魚は左向き。前に描いた絵：`kingyo/firmware/art/ref_gpt/21_split.png`, `kingyo/firmware/art/ref_gpt/25_split_end.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_split.png`。4 倍に大きくした確認用 `art/incoming/codex/split_card_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.38 空腹でスケルトン：変化のコマ（`skeleton_seq`・5 コマ・50×46・前の絵あり：28）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/skeleton_seq.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 5 frame(s) of exactly 50x46 pixels in one horizontal row (image 250x46), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Frames: 1 normal, 2 thinner, 3 very thin, 4 bones showing through, 5 only bones (skull, spine, tail bones) swimming. Goldfish faces left. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/28_skeleton.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_skeleton.png`. Also write a 4x enlarged preview `art/incoming/codex/skeleton_seq_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/skeleton_seq.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 50×46 ドットぴったりを 5 コマ横 1 列（画像は 250×46）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：コマ：1 ふつう、2 やせる、3 とてもやせる、4 骨がすける、5 骨だけ（頭の骨・背骨・尾の骨）で泳ぐ。金魚は左向き。前に描いた絵：`kingyo/firmware/art/ref_gpt/28_skeleton.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_skeleton.png`。4 倍に大きくした確認用 `art/incoming/codex/skeleton_seq_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.38 空腹でスケルトン：カード（`skeleton_card`・1 コマ・126×83・前の絵あり：28）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/skeleton_card.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 126x83 pixels in one horizontal row (image 126x83), RGBA. Opaque background: a simple light teal underwater tank scene filling the whole card. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A goldfish skeleton swimming with a hungry growl. Goldfish faces left. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/28_skeleton.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_skeleton.png`. Also write a 4x enlarged preview `art/incoming/codex/skeleton_card_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/skeleton_card.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 126×83 ドットぴったりを 1 コマ横 1 列（画像は 126×83）、RGBA。背景は不透明：カード全体にうすい青緑のかんたんな水槽の中。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：おなかが鳴る、骨だけの金魚。金魚は左向き。前に描いた絵：`kingyo/firmware/art/ref_gpt/28_skeleton.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_skeleton.png`。4 倍に大きくした確認用 `art/incoming/codex/skeleton_card_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.39 食べすぎ：変化のコマ（`overeat_seq`・6 コマ・60×52・前の絵あり：20・16・24）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/overeat_seq.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 6 frame(s) of exactly 60x52 pixels in one horizontal row (image 360x52), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Frames: the goldfish gets rounder in 5 steps, then 6 a perfectly round fat goldfish burping. Goldfish faces left. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/20_overeat.png`, `kingyo/firmware/art/ref_gpt/16_overeat_puff.png`, `kingyo/firmware/art/ref_gpt/24_overeat_end.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_overeat.png`. Also write a 4x enlarged preview `art/incoming/codex/overeat_seq_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/overeat_seq.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 60×52 ドットぴったりを 6 コマ横 1 列（画像は 360×52）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：コマ：5 段でまるくふくらみ、6 まんまるに太った金魚が「げぷっ」。金魚は左向き。前に描いた絵：`kingyo/firmware/art/ref_gpt/20_overeat.png`, `kingyo/firmware/art/ref_gpt/16_overeat_puff.png`, `kingyo/firmware/art/ref_gpt/24_overeat_end.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_overeat.png`。4 倍に大きくした確認用 `art/incoming/codex/overeat_seq_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.39 食べすぎ：カード（`overeat_card`・1 コマ・126×83・前の絵あり：20・16・24）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/overeat_card.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 126x83 pixels in one horizontal row (image 126x83), RGBA. Opaque background: a simple light teal underwater tank scene filling the whole card. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A perfectly round, overstuffed goldfish burping. Goldfish faces left. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/20_overeat.png`, `kingyo/firmware/art/ref_gpt/16_overeat_puff.png`, `kingyo/firmware/art/ref_gpt/24_overeat_end.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_overeat.png`. Also write a 4x enlarged preview `art/incoming/codex/overeat_card_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/overeat_card.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 126×83 ドットぴったりを 1 コマ横 1 列（画像は 126×83）、RGBA。背景は不透明：カード全体にうすい青緑のかんたんな水槽の中。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：まんまるに太って「げぷっ」とする金魚。金魚は左向き。前に描いた絵：`kingyo/firmware/art/ref_gpt/20_overeat.png`, `kingyo/firmware/art/ref_gpt/16_overeat_puff.png`, `kingyo/firmware/art/ref_gpt/24_overeat_end.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_overeat.png`。4 倍に大きくした確認用 `art/incoming/codex/overeat_card_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.40 魚人なのに溺死：変化のコマ（`fishman_seq`・6 コマ・60×82・前の絵あり：18・27）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/fishman_seq.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 6 frame(s) of exactly 60x82 pixels in one horizontal row (image 360x82), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Frames: 1 normal, 2 little legs sprout, 3 legs grow longer, 4 longer, 5 standing on long legs on the sand, 6 arms appear too, a humanlike fish. Goldfish faces left. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/18_fishman.png`, `kingyo/firmware/art/ref_gpt/27_fishman_end.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_fishman.png`. Also write a 4x enlarged preview `art/incoming/codex/fishman_seq_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/fishman_seq.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 60×82 ドットぴったりを 6 コマ横 1 列（画像は 360×82）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：コマ：1 ふつう、2 小さな足が生える、3 足がのびる、4 もっとのびる、5 長い足で砂の上に立つ、6 腕も出て人っぽい魚に。金魚は左向き。前に描いた絵：`kingyo/firmware/art/ref_gpt/18_fishman.png`, `kingyo/firmware/art/ref_gpt/27_fishman_end.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_fishman.png`。4 倍に大きくした確認用 `art/incoming/codex/fishman_seq_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.40 魚人なのに溺死：カード（`fishman_card`・1 コマ・126×83・前の絵あり：18・27）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/fishman_card.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 126x83 pixels in one horizontal row (image 126x83), RGBA. Opaque background: a simple light teal underwater tank scene filling the whole card. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A fish-man with long legs standing on the sand, flailing as if drowning. Goldfish faces left. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/18_fishman.png`, `kingyo/firmware/art/ref_gpt/27_fishman_end.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_fishman.png`. Also write a 4x enlarged preview `art/incoming/codex/fishman_card_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/fishman_card.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 126×83 ドットぴったりを 1 コマ横 1 列（画像は 126×83）、RGBA。背景は不透明：カード全体にうすい青緑のかんたんな水槽の中。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：長い足で砂に立ち、おぼれてじたばたする魚人。金魚は左向き。前に描いた絵：`kingyo/firmware/art/ref_gpt/18_fishman.png`, `kingyo/firmware/art/ref_gpt/27_fishman_end.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_fishman.png`。4 倍に大きくした確認用 `art/incoming/codex/fishman_card_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.41 大往生：変化のコマ（`oldage_seq`・6 コマ・52×52・前の絵あり：09）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/oldage_seq.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 6 frame(s) of exactly 52x52 pixels in one horizontal row (image 312x52), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Frames: 1 normal, 2 wrinkles, 3 white eyebrows, 4 a white beard, 5 bent back, gentle smile, 6 a halo appears above the head. Goldfish faces left. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/09_oldage.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_oldage.png`. Also write a 4x enlarged preview `art/incoming/codex/oldage_seq_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/oldage_seq.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 52×52 ドットぴったりを 6 コマ横 1 列（画像は 312×52）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：コマ：1 ふつう、2 しわ、3 白いまゆ、4 白いひげ、5 腰がまがってやさしく笑う、6 頭の上に天使の輪。金魚は左向き。前に描いた絵：`kingyo/firmware/art/ref_gpt/09_oldage.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_oldage.png`。4 倍に大きくした確認用 `art/incoming/codex/oldage_seq_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.41 大往生：カード（`oldage_card`・1 コマ・126×83・前の絵あり：09）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/oldage_card.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 126x83 pixels in one horizontal row (image 126x83), RGBA. Opaque background: a simple light teal underwater tank scene filling the whole card. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): An old goldfish with a white beard and a halo, smiling peacefully. Goldfish faces left. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/09_oldage.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_oldage.png`. Also write a 4x enlarged preview `art/incoming/codex/oldage_card_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/oldage_card.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 126×83 ドットぴったりを 1 コマ横 1 列（画像は 126×83）、RGBA。背景は不透明：カード全体にうすい青緑のかんたんな水槽の中。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：白いひげと天使の輪の、おだやかに笑うおじいさん金魚。金魚は左向き。前に描いた絵：`kingyo/firmware/art/ref_gpt/09_oldage.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_oldage.png`。4 倍に大きくした確認用 `art/incoming/codex/oldage_card_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.42 竜になった：変化のコマ（`dragon_seq`・6 コマ・80×50・前の絵あり：19・26）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/dragon_seq.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 6 frame(s) of exactly 80x50 pixels in one horizontal row (image 480x50), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Frames: 1 normal, 2 the body stretches long, 3 horns and whiskers grow, 4 scales appear, 5 an Eastern dragon with clear eyes, 6 the dragon rising. Clean pixels, clearly visible eyes. Goldfish faces left. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/19_dragon.png`, `kingyo/firmware/art/ref_gpt/26_dragon_end.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_dragon.png`. Also write a 4x enlarged preview `art/incoming/codex/dragon_seq_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/dragon_seq.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 80×50 ドットぴったりを 6 コマ横 1 列（画像は 480×50）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：コマ：1 ふつう、2 体が長くのびる、3 角とひげが生える、4 うろこが出る、5 目がはっきりした東洋の竜、6 竜がのぼる。ドットはきれいに、目ははっきり。金魚は左向き。前に描いた絵：`kingyo/firmware/art/ref_gpt/19_dragon.png`, `kingyo/firmware/art/ref_gpt/26_dragon_end.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_dragon.png`。4 倍に大きくした確認用 `art/incoming/codex/dragon_seq_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.42 竜になった：カード（`dragon_card`・1 コマ・126×83・前の絵あり：19・26）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/dragon_card.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 126x83 pixels in one horizontal row (image 126x83), RGBA. Opaque background: a simple light teal underwater tank scene filling the whole card. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): An Eastern dragon with clear eyes rising into the clouds. Goldfish faces left. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/19_dragon.png`, `kingyo/firmware/art/ref_gpt/26_dragon_end.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_dragon.png`. Also write a 4x enlarged preview `art/incoming/codex/dragon_card_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/dragon_card.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 126×83 ドットぴったりを 1 コマ横 1 列（画像は 126×83）、RGBA。背景は不透明：カード全体にうすい青緑のかんたんな水槽の中。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：目のはっきりした東洋の竜が雲へのぼる。金魚は左向き。前に描いた絵：`kingyo/firmware/art/ref_gpt/19_dragon.png`, `kingyo/firmware/art/ref_gpt/26_dragon_end.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_dragon.png`。4 倍に大きくした確認用 `art/incoming/codex/dragon_card_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.43 純金になった：変化のコマ（`golden_seq`・5 コマ・50×46）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/golden_seq.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 5 frame(s) of exactly 50x46 pixels in one horizontal row (image 250x46), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Frames: 1 normal, 2 the tail turns gold, 3 half gold, 4 all gold, 5 shining pure gold goldfish with sparkles. Use lemon gold (hue above 50 degrees) and white, not orange. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_golden.png`. Also write a 4x enlarged preview `art/incoming/codex/golden_seq_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/golden_seq.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 50×46 ドットぴったりを 5 コマ横 1 列（画像は 250×46）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：コマ：1 ふつう、2 尾が金に、3 半分金、4 全部金、5 キラキラ光る純金の金魚。金はレモン寄り（色相 50° より上）と白で、オレンジは使わない。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_golden.png`。4 倍に大きくした確認用 `art/incoming/codex/golden_seq_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.43 純金になった：カード（`golden_card`・1 コマ・126×83）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/golden_card.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 126x83 pixels in one horizontal row (image 126x83), RGBA. Opaque background: a simple light teal underwater tank scene filling the whole card. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A solid gold goldfish sparkling on the sand, same style as the normal goldfish. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_golden.png`. Also write a 4x enlarged preview `art/incoming/codex/golden_card_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/golden_card.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 126×83 ドットぴったりを 1 コマ横 1 列（画像は 126×83）、RGBA。背景は不透明：カード全体にうすい青緑のかんたんな水槽の中。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：砂の上でキラキラ光る純金の金魚（ふつうの金魚と同じ絵柄で）。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_golden.png`。4 倍に大きくした確認用 `art/incoming/codex/golden_card_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.44 人間不信：変化のコマ（`hermit_seq`・8 コマ・50×46）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/hermit_seq.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 8 frame(s) of exactly 50x46 pixels in one horizontal row (image 400x46), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Frames: 1 swimming down to the sand, 2 touching the sand, 3 tail buried, 4 a quarter buried, 5 half buried, 6 three quarters, 7 only the head, 8 only the eyes peeking out of a sand mound. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_hermit.png`. Also write a 4x enlarged preview `art/incoming/codex/hermit_seq_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/hermit_seq.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 50×46 ドットぴったりを 8 コマ横 1 列（画像は 400×46）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：コマ：1 砂へ泳ぎ下りる、2 砂にふれる、3 尾がうまる、4 4 分の 1、5 半分、6 4 分の 3、7 頭だけ、8 砂の山から目だけのぞく。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_hermit.png`。4 倍に大きくした確認用 `art/incoming/codex/hermit_seq_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.44 人間不信：カード（`hermit_card`・1 コマ・126×83）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/hermit_card.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 126x83 pixels in one horizontal row (image 126x83), RGBA. Opaque background: a simple light teal underwater tank scene filling the whole card. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): Only a goldfish's eyes peeking out of a sand mound, suspicious. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_hermit.png`. Also write a 4x enlarged preview `art/incoming/codex/hermit_card_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/hermit_card.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 126×83 ドットぴったりを 1 コマ横 1 列（画像は 126×83）、RGBA。背景は不透明：カード全体にうすい青緑のかんたんな水槽の中。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：砂の山から目だけのぞかせて、うたがう金魚。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_hermit.png`。4 倍に大きくした確認用 `art/incoming/codex/hermit_card_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.45 巨大化：変化のコマ（`giant_seq`・6 コマ・120×150）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/giant_seq.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 6 frame(s) of exactly 120x150 pixels in one horizontal row (image 720x150), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Frames: the goldfish grows in 3 big steps until it fills the whole 160x240 screen; the last frame is a huge goldfish pressing against the glass, face fully inside the screen. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_giant.png`. Also write a 4x enlarged preview `art/incoming/codex/giant_seq_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/giant_seq.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 120×150 ドットぴったりを 6 コマ横 1 列（画像は 720×150）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：コマ：3 段で大きくなり、160×240 の画面いっぱいに。最後のコマはガラスを内側から押す巨大な金魚、顔は画面の中に全部入る。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_giant.png`。4 倍に大きくした確認用 `art/incoming/codex/giant_seq_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.45 巨大化：カード（`giant_card`・1 コマ・126×83）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/giant_card.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 126x83 pixels in one horizontal row (image 126x83), RGBA. Opaque background: a simple light teal underwater tank scene filling the whole card. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A giant goldfish too big for its tank, pressing against the glass, cracks appearing. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_giant.png`. Also write a 4x enlarged preview `art/incoming/codex/giant_card_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/giant_card.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 126×83 ドットぴったりを 1 コマ横 1 列（画像は 126×83）、RGBA。背景は不透明：カード全体にうすい青緑のかんたんな水槽の中。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：水槽からはみ出しそうな巨大な金魚、ガラスにひび（分かりやすく）。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_giant.png`。4 倍に大きくした確認用 `art/incoming/codex/giant_card_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.46 子だくさん：変化のコマ（`babies_seq`・5 コマ・56×56）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/babies_seq.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 5 frame(s) of exactly 56x56 pixels in one horizontal row (image 280x56), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Frames: 1 normal, 2 the belly bulges unnaturally, 3 bigger, 4 bigger, 5 the biggest bulge, body stretched tall. Separately draw a baby goldfish (10x8): round body, big eyes, red lips, forked tail, 2 swim frames. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_babies.png`. Also write a 4x enlarged preview `art/incoming/codex/babies_seq_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/babies_seq.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 56×56 ドットぴったりを 5 コマ横 1 列（画像は 280×56）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：コマ：1 ふつう、2 おなかが不自然にぼこっとふくらむ、3 もっと、4 もっと、5 いちばん大きく、体が縦にのびる。べつに、稚魚（10×8）：まるい体・大きな目・赤いくちびる・二股の尾、泳ぎ 2 コマ。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_babies.png`。4 倍に大きくした確認用 `art/incoming/codex/babies_seq_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.46 子だくさん：カード（`babies_card`・1 コマ・126×83）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/babies_card.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 126x83 pixels in one horizontal row (image 126x83), RGBA. Opaque background: a simple light teal underwater tank scene filling the whole card. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A mother goldfish surrounded by many baby goldfish, same style as the normal goldfish. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_babies.png`. Also write a 4x enlarged preview `art/incoming/codex/babies_card_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/babies_card.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 126×83 ドットぴったりを 1 コマ横 1 列（画像は 126×83）、RGBA。背景は不透明：カード全体にうすい青緑のかんたんな水槽の中。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：たくさんの稚魚にかこまれたお母さん金魚（ふつうの金魚と同じ絵柄で）。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_babies.png`。4 倍に大きくした確認用 `art/incoming/codex/babies_card_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.47 カエルにぱくっ：変化のコマ（`frog_seq`・1 コマ・50×46）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/frog_seq.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 50x46 pixels in one horizontal row (image 50x46), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: One frame: a surprised goldfish stuck to the tip of a frog's tongue. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_frog.png`. Also write a 4x enlarged preview `art/incoming/codex/frog_seq_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/frog_seq.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 50×46 ドットぴったりを 1 コマ横 1 列（画像は 50×46）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：1 コマ：カエルの舌の先にくっついたびっくり顔の金魚。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_frog.png`。4 倍に大きくした確認用 `art/incoming/codex/frog_seq_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.47 カエルにぱくっ：カード（`frog_card`・1 コマ・126×83）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/frog_card.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 126x83 pixels in one horizontal row (image 126x83), RGBA. Opaque background: a simple light teal underwater tank scene filling the whole card. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A goldfish stuck to a frog's long tongue, the frog's mouth wide open. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_frog.png`, `kingyo/firmware/art/ref_game/card_frog.png`. Also write a 4x enlarged preview `art/incoming/codex/frog_card_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/frog_card.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 126×83 ドットぴったりを 1 コマ横 1 列（画像は 126×83）、RGBA。背景は不透明：カード全体にうすい青緑のかんたんな水槽の中。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：カエルの長い舌にくっついた金魚と、大きく開いたカエルの口。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_frog.png`, `kingyo/firmware/art/ref_game/card_frog.png`。4 倍に大きくした確認用 `art/incoming/codex/frog_card_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```
