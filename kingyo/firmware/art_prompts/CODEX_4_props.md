# Codex 用のプロンプト：5. イベントの道具

Codex にそのまま渡す（`codex exec` の引数か、TODO_FOR_CODEX.md の [X#] に貼る）。Codex はプログラムで 1 ドットずつ PNG を作る。

見方：項目ごとに「英語のプロンプト」と「日本語訳」がある。**貼るのは英語のほう**（日本語訳は中身の確認用）。どれも省略なしで、そのままコピペできる。

（`python3 tools/make_art_prompts.py` で作る。手で書きかえない）

## 道具：ネコ：奥の飼い猫（`house_cat`・3 コマ・60×50・前の絵あり：13）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/house_cat.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 3 frame(s) of exactly 60x50 pixels in one horizontal row (image 180x50), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A grey tabby house cat seen behind the aquarium glass: 1 sitting, 2 leaning in and staring, 3 angry with ears back. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/13_house_cat.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/event_cat.png`. Also write a 4x enlarged preview `art/incoming/codex/house_cat_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/house_cat.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 60×50 ドットぴったりを 3 コマ横 1 列（画像は 180×50）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：水槽のガラスの向こうの灰色しまの飼い猫：1 座る、2 身を乗り出してのぞきこむ、3 耳をふせておこる。前に描いた絵：`kingyo/firmware/art/ref_gpt/13_house_cat.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/event_cat.png`。4 倍に大きくした確認用 `art/incoming/codex/house_cat_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## 道具：ネコ：大きい手（`cat_paw`・2 コマ・40×50・前の絵あり：22）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/cat_paw.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 2 frame(s) of exactly 40x50 pixels in one horizontal row (image 80x50), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A big furry grey tabby cat paw with pink pads and claws: 1 open, 2 grabbing. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/22_cat_paw.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/event_cat.png`. Also write a 4x enlarged preview `art/incoming/codex/cat_paw_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/cat_paw.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 40×50 ドットぴったりを 2 コマ横 1 列（画像は 80×50）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：ピンクの肉球と爪のある、太くて大きい灰色しまの猫の手：1 開いた形、2 つかんだ形。前に描いた絵：`kingyo/firmware/art/ref_gpt/22_cat_paw.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/event_cat.png`。4 倍に大きくした確認用 `art/incoming/codex/cat_paw_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## 道具：掃除機のノズル（`vacuum`・1 コマ・30×40）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/vacuum.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 30x40 pixels in one horizontal row (image 30x40), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A vacuum cleaner hose and nozzle in grey-blue plastic coming down from above. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_sucked.png`. Also write a 4x enlarged preview `art/incoming/codex/vacuum_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/vacuum.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 30×40 ドットぴったりを 1 コマ横 1 列（画像は 30×40）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：上から下りてくる、灰青のプラスチックの掃除機のホースとノズル。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_sucked.png`。4 倍に大きくした確認用 `art/incoming/codex/vacuum_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## 道具：鳥（`bird`・5 コマ・40×30・前の絵あり：10・14）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/bird.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 5 frame(s) of exactly 40x30 pixels in one horizontal row (image 200x30), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A white-and-grey bird: 3 frames flapping, 1 swooping, 1 carrying something in its beak. Separately one white feather (6x10), 2 frames swaying. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/10_bird.png`, `kingyo/firmware/art/ref_gpt/14_bird_carry.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_bird.png`. Also write a 4x enlarged preview `art/incoming/codex/bird_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/bird.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 40×30 ドットぴったりを 5 コマ横 1 列（画像は 200×30）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：白と灰色の鳥：羽ばたき 3、急降下 1、くちばしで何かをくわえる 1。べつに白い羽 1 枚（6×10）、ゆれる 2 コマ。前に描いた絵：`kingyo/firmware/art/ref_gpt/10_bird.png`, `kingyo/firmware/art/ref_gpt/14_bird_carry.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_bird.png`。4 倍に大きくした確認用 `art/incoming/codex/bird_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## 道具：風船のひも（`balloon_string`・1 コマ・4×24）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/balloon_string.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 4x24 pixels in one horizontal row (image 4x24), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A thin curly balloon string, white. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_floataway.png`. Also write a 4x enlarged preview `art/incoming/codex/balloon_string_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/balloon_string.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 4×24 ドットぴったりを 1 コマ横 1 列（画像は 4×24）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：白くて細い、くるっとした風船のひも。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_floataway.png`。4 倍に大きくした確認用 `art/incoming/codex/balloon_string_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## 道具：停電：電球（`bulb`・2 コマ・10×14）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/bulb.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 2 frame(s) of exactly 10x14 pixels in one horizontal row (image 20x14), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A light bulb: 1 lit (lemon yellow), 2 off (grey). Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/event_blackout.png`. Also write a 4x enlarged preview `art/incoming/codex/bulb_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/bulb.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 10×14 ドットぴったりを 2 コマ横 1 列（画像は 20×14）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：電球：1 点く（レモン色）、2 消える（灰色）。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/event_blackout.png`。4 倍に大きくした確認用 `art/incoming/codex/bulb_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## 道具：なぞの粒（`mystery`・2 コマ・8×8）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/mystery.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 2 frame(s) of exactly 8x8 pixels in one horizontal row (image 16x8), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A mysterious glowing pellet, purple and cyan, 2 frames pulsing. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/event_mystery.png`. Also write a 4x enlarged preview `art/incoming/codex/mystery_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/mystery.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 8×8 ドットぴったりを 2 コマ横 1 列（画像は 16×8）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：なぞの光る粒、紫と水色、ぴかぴか 2 コマ。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/event_mystery.png`。4 倍に大きくした確認用 `art/incoming/codex/mystery_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## 道具：UFO（`ufo`・2 コマ・48×20）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/ufo.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 2 frame(s) of exactly 48x20 pixels in one horizontal row (image 96x20), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A silver flying saucer with a glass dome and a little green alien inside, lights blinking (2 frames). Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/event_ufo.png`. Also write a 4x enlarged preview `art/incoming/codex/ufo_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/ufo.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 48×20 ドットぴったりを 2 コマ横 1 列（画像は 96×20）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：ガラスのドームに小さな緑の宇宙人が乗った銀色の空飛ぶ円盤、ライトが点滅（2 コマ）。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/event_ufo.png`。4 倍に大きくした確認用 `art/incoming/codex/ufo_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## 道具：板前の腕と手（`chef_hand`・2 コマ・30×60・前の絵あり：07）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/chef_hand.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 2 frame(s) of exactly 30x60 pixels in one horizontal row (image 60x60), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A sushi chef's arm in a white sleeve coming down from the top: 1 hand holding a knife, 2 hand gripping. Hand only, no face. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/07_sushi.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/event_sushi.png`. Also write a 4x enlarged preview `art/incoming/codex/chef_hand_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/chef_hand.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 30×60 ドットぴったりを 2 コマ横 1 列（画像は 60×60）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：上から下りてくる白い袖の板前の腕：1 包丁を持つ手、2 にぎる手。手だけで顔はなし。前に描いた絵：`kingyo/firmware/art/ref_gpt/07_sushi.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/event_sushi.png`。4 倍に大きくした確認用 `art/incoming/codex/chef_hand_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## 道具：隕石（`meteor`・4 コマ・20×20）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/meteor.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 4 frame(s) of exactly 20x20 pixels in one horizontal row (image 80x20), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A rocky meteor glowing red-hot, 4 frames rotating, with a separate fire trail (20x30) and a sand crater (30x8). Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/event_meteor.png`. Also write a 4x enlarged preview `art/incoming/codex/meteor_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/meteor.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 20×20 ドットぴったりを 4 コマ横 1 列（画像は 80×20）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：赤く焼けた岩の隕石、回る 4 コマ。べつに火の尾（20×30）と砂のクレーター（30×8）。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/event_meteor.png`。4 倍に大きくした確認用 `art/incoming/codex/meteor_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## 道具：おばけ（`ghost`・3 コマ・30×30）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/ghost.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 3 frame(s) of exactly 30x30 pixels in one horizontal row (image 90x30), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A cute white ghost with a wavy hem: 2 frames swaying, 1 angry. Separately a blue will-o'-the-wisp (6x8), 2 frames. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/event_ghost.png`. Also write a 4x enlarged preview `art/incoming/codex/ghost_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/ghost.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 30×30 ドットぴったりを 3 コマ横 1 列（画像は 90×30）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：すそが波形のかわいい白いおばけ：ゆれる 2、おこる 1。べつに青いひとだま（6×8）、2 コマ。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/event_ghost.png`。4 倍に大きくした確認用 `art/incoming/codex/ghost_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## 道具：釣り針とミミズ（`hook`・2 コマ・10×16）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/hook.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 2 frame(s) of exactly 10x16 pixels in one horizontal row (image 20x16), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A fishing line, a silver hook and a pink worm on it, 2 frames wiggling. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/event_hook.png`. Also write a 4x enlarged preview `art/incoming/codex/hook_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/hook.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 10×16 ドットぴったりを 2 コマ横 1 列（画像は 20×16）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：釣り糸、銀の針、ピンクのミミズ。くねる 2 コマ。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/event_hook.png`。4 倍に大きくした確認用 `art/incoming/codex/hook_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## 道具：猛暑：太陽・温度計・氷（`heat`・4 コマ・30×30）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/heat.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 4 frame(s) of exactly 30x30 pixels in one horizontal row (image 120x30), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A smiling hot sun (2 frames, rays rotating), a red thermometer (8x30), and an ice cube (12x12). Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/event_heat.png`. Also write a 4x enlarged preview `art/incoming/codex/heat_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/heat.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 30×30 ドットぴったりを 4 コマ横 1 列（画像は 120×30）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：にっこり笑う暑い太陽（光が回る 2 コマ）、赤い温度計（8×30）、氷（12×12）。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/event_heat.png`。4 倍に大きくした確認用 `art/incoming/codex/heat_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## 道具：カメラと写真（`camera`・3 コマ・30×24）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/camera.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 3 frame(s) of exactly 30x24 pixels in one horizontal row (image 90x24), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A small camera (2 frames: idle, flash) and a photo frame (30x24) with a goldfish picture. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/event_photo.png`. Also write a 4x enlarged preview `art/incoming/codex/camera_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/camera.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 30×24 ドットぴったりを 3 コマ横 1 列（画像は 90×24）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：小さなカメラ（ふつう・フラッシュの 2 コマ）と、金魚の写真が入った額（30×24）。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/event_photo.png`。4 倍に大きくした確認用 `art/incoming/codex/camera_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## 道具：手品師の道具（`magic`・5 コマ・30×30・前の絵あり：08）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/magic.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 5 frame(s) of exactly 30x30 pixels in one horizontal row (image 150x30), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Magician props: a black top hat, a white glove (2 frames: grab, point), a magic wand (2 frames: plain, sparkling tip). My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/08_pigeon.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/event_magic.png`. Also write a 4x enlarged preview `art/incoming/codex/magic_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/magic.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 30×30 ドットぴったりを 5 コマ横 1 列（画像は 150×30）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：手品師の道具：黒いシルクハット、白い手袋（つかむ・指さすの 2 コマ）、魔法の杖（ふつう・先が光るの 2 コマ）。前に描いた絵：`kingyo/firmware/art/ref_gpt/08_pigeon.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/event_magic.png`。4 倍に大きくした確認用 `art/incoming/codex/magic_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## 道具：ハト（飛ぶ）（`pigeon_fly`・4 コマ・30×26・前の絵あり：08）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/pigeon_fly.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 4 frame(s) of exactly 30x26 pixels in one horizontal row (image 120x26), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A white pigeon flying, 4 frames of flapping. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/08_pigeon.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/event_magic.png`. Also write a 4x enlarged preview `art/incoming/codex/pigeon_fly_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/pigeon_fly.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 30×26 ドットぴったりを 4 コマ横 1 列（画像は 120×26）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：飛ぶ白いハト、羽ばたき 4 コマ。前に描いた絵：`kingyo/firmware/art/ref_gpt/08_pigeon.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/event_magic.png`。4 倍に大きくした確認用 `art/incoming/codex/pigeon_fly_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## 道具：アヒルのおもちゃ（`duck_toy`・2 コマ・16×13）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/duck_toy.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 2 frame(s) of exactly 16x13 pixels in one horizontal row (image 32x13), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A lemon-yellow rubber duck toy floating, 2 frames bobbing. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_duck.png`. Also write a 4x enlarged preview `art/incoming/codex/duck_toy_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/duck_toy.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 16×13 ドットぴったりを 2 コマ横 1 列（画像は 32×13）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：水に浮かぶレモン色のアヒルのおもちゃ、ゆれる 2 コマ。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_duck.png`。4 倍に大きくした確認用 `art/incoming/codex/duck_toy_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## 道具：指（はじく）（`finger`・2 コマ・14×20）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/finger.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 2 frame(s) of exactly 14x20 pixels in one horizontal row (image 28x20), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A human finger flicking: 1 ready, 2 flicked. Also write a 4x enlarged preview `art/incoming/codex/finger_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/finger.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 14×20 ドットぴったりを 2 コマ横 1 列（画像は 28×20）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：はじく指：1 かまえ、2 はじいた形。4 倍に大きくした確認用 `art/incoming/codex/finger_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## 道具：網（`net`・3 コマ・30×40）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/net.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 3 frame(s) of exactly 30x40 pixels in one horizontal row (image 90x40), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A fishing net with a dark wooden handle: 1 dry, 2 wet, 3 sagging with weight. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_netted.png`. Also write a 4x enlarged preview `art/incoming/codex/net_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/net.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 30×40 ドットぴったりを 3 コマ横 1 列（画像は 90×40）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：暗い木の柄の網：1 かわいた網、2 ぬれた網、3 重みでたるんだ網。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_netted.png`。4 倍に大きくした確認用 `art/incoming/codex/net_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## 道具：そうじのブラシ（`brush`・2 コマ・20×10）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/brush.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 2 frame(s) of exactly 20x10 pixels in one horizontal row (image 40x10), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A cleaning brush with a dark brown handle and white bristles, 2 frames scrubbing. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_overpolished.png`. Also write a 4x enlarged preview `art/incoming/codex/brush_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/brush.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 20×10 ドットぴったりを 2 コマ横 1 列（画像は 40×10）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：こげ茶の柄と白い毛のそうじブラシ、こする 2 コマ。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_overpolished.png`。4 倍に大きくした確認用 `art/incoming/codex/brush_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```
