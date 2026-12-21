# Codex 用のプロンプト：2. 金魚の基本

Codex にそのまま渡す（`codex exec` の引数か、TODO_FOR_CODEX.md の [X#] に貼る）。Codex はプログラムで 1 ドットずつ PNG を作る。

見方：項目ごとに「英語のプロンプト」と「日本語訳」がある。**貼るのは英語のほう**（日本語訳は中身の確認用）。どれも省略なしで、そのままコピペできる。

（`python3 tools/make_art_prompts.py` で作る。手で書きかえない）

## 泳ぐ（大人）（`adult44_swim`・4 コマ・44×40・前の絵あり：31）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/adult44_swim.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 4 frame(s) of exactly 44x40 pixels in one horizontal row (image 176x40), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: The goldfish swimming: frames 1-4 swing the tail left, center, right, center; fins move slightly; eyes open, calm smile. Goldfish faces left. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/31_basic_moves.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/fish_adult44_swim.png`, `kingyo/firmware/art/ref_game/fish_adult44_turn.png`, `kingyo/firmware/art/ref_game/fish_adult44_eat.png`. Also write a 4x enlarged preview `art/incoming/codex/adult44_swim_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/adult44_swim.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 44×40 ドットぴったりを 4 コマ横 1 列（画像は 176×40）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：金魚が泳ぐ：1〜4 コマで尾を 左・まん中・右・まん中 とふる。ひれも少し動く。目は開いて、おだやかな笑顔。金魚は左向き。前に描いた絵：`kingyo/firmware/art/ref_gpt/31_basic_moves.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/fish_adult44_swim.png`, `kingyo/firmware/art/ref_game/fish_adult44_turn.png`, `kingyo/firmware/art/ref_game/fish_adult44_eat.png`。4 倍に大きくした確認用 `art/incoming/codex/adult44_swim_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## 向きかえ（大人）（`adult44_turn`・5 コマ・44×40・前の絵あり：31）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/adult44_turn.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 5 frame(s) of exactly 44x40 pixels in one horizontal row (image 220x40), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: The goldfish turning around: 1 side view facing left, 2 three-quarter view, 3 front view facing the viewer, 4 three-quarter view the other way, 5 side view facing right. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/31_basic_moves.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/fish_adult44_swim.png`, `kingyo/firmware/art/ref_game/fish_adult44_turn.png`, `kingyo/firmware/art/ref_game/fish_adult44_eat.png`. Also write a 4x enlarged preview `art/incoming/codex/adult44_turn_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/adult44_turn.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 44×40 ドットぴったりを 5 コマ横 1 列（画像は 220×40）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：金魚が向きをかえる：1 左向きの横、2 ななめ、3 こちらを向いた正面、4 反対のななめ、5 右向きの横。前に描いた絵：`kingyo/firmware/art/ref_gpt/31_basic_moves.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/fish_adult44_swim.png`, `kingyo/firmware/art/ref_game/fish_adult44_turn.png`, `kingyo/firmware/art/ref_game/fish_adult44_eat.png`。4 倍に大きくした確認用 `art/incoming/codex/adult44_turn_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## 食べる（大人）（`adult44_eat`・5 コマ・44×40・前の絵あり：30）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/adult44_eat.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 5 frame(s) of exactly 44x40 pixels in one horizontal row (image 220x40), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: The goldfish eating: 1 mouth wide open, 2 mouth closing on food, 3 chewing with puffed cheeks, 4 chewing again, 5 gulp with a happy face. Goldfish faces left. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/30_eat.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/fish_adult44_swim.png`, `kingyo/firmware/art/ref_game/fish_adult44_turn.png`, `kingyo/firmware/art/ref_game/fish_adult44_eat.png`. Also write a 4x enlarged preview `art/incoming/codex/adult44_eat_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/adult44_eat.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 44×40 ドットぴったりを 5 コマ横 1 列（画像は 220×40）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：金魚が食べる：1 口を大きく開ける、2 えさをくわえて閉じる、3 ほっぺをふくらませてもぐもぐ、4 もう一度もぐもぐ、5 ごっくんしてうれしい顔。金魚は左向き。前に描いた絵：`kingyo/firmware/art/ref_gpt/30_eat.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/fish_adult44_swim.png`, `kingyo/firmware/art/ref_game/fish_adult44_turn.png`, `kingyo/firmware/art/ref_game/fish_adult44_eat.png`。4 倍に大きくした確認用 `art/incoming/codex/adult44_eat_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## 泳ぐ（若魚）（`young38_swim`・4 コマ・38×35・前の絵あり：31）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/young38_swim.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 4 frame(s) of exactly 38x35 pixels in one horizontal row (image 152x35), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: The goldfish swimming: frames 1-4 swing the tail left, center, right, center; fins move slightly; eyes open, calm smile. Goldfish faces left. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/31_basic_moves.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/fish_young38_swim.png`, `kingyo/firmware/art/ref_game/fish_young38_turn.png`. Also write a 4x enlarged preview `art/incoming/codex/young38_swim_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/young38_swim.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 38×35 ドットぴったりを 4 コマ横 1 列（画像は 152×35）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：金魚が泳ぐ：1〜4 コマで尾を 左・まん中・右・まん中 とふる。ひれも少し動く。目は開いて、おだやかな笑顔。金魚は左向き。前に描いた絵：`kingyo/firmware/art/ref_gpt/31_basic_moves.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/fish_young38_swim.png`, `kingyo/firmware/art/ref_game/fish_young38_turn.png`。4 倍に大きくした確認用 `art/incoming/codex/young38_swim_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## 向きかえ（若魚）（`young38_turn`・5 コマ・38×35・前の絵あり：31）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/young38_turn.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 5 frame(s) of exactly 38x35 pixels in one horizontal row (image 190x35), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: The goldfish turning around: 1 side view facing left, 2 three-quarter view, 3 front view facing the viewer, 4 three-quarter view the other way, 5 side view facing right. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/31_basic_moves.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/fish_young38_swim.png`, `kingyo/firmware/art/ref_game/fish_young38_turn.png`. Also write a 4x enlarged preview `art/incoming/codex/young38_turn_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/young38_turn.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 38×35 ドットぴったりを 5 コマ横 1 列（画像は 190×35）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：金魚が向きをかえる：1 左向きの横、2 ななめ、3 こちらを向いた正面、4 反対のななめ、5 右向きの横。前に描いた絵：`kingyo/firmware/art/ref_gpt/31_basic_moves.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/fish_young38_swim.png`, `kingyo/firmware/art/ref_game/fish_young38_turn.png`。4 倍に大きくした確認用 `art/incoming/codex/young38_turn_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## 食べる（若魚）（`young38_eat`・5 コマ・38×35・前の絵あり：30）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/young38_eat.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 5 frame(s) of exactly 38x35 pixels in one horizontal row (image 190x35), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: The goldfish eating: 1 mouth wide open, 2 mouth closing on food, 3 chewing with puffed cheeks, 4 chewing again, 5 gulp with a happy face. Goldfish faces left. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/30_eat.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/fish_young38_swim.png`, `kingyo/firmware/art/ref_game/fish_young38_turn.png`. Also write a 4x enlarged preview `art/incoming/codex/young38_eat_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/young38_eat.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 38×35 ドットぴったりを 5 コマ横 1 列（画像は 190×35）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：金魚が食べる：1 口を大きく開ける、2 えさをくわえて閉じる、3 ほっぺをふくらませてもぐもぐ、4 もう一度もぐもぐ、5 ごっくんしてうれしい顔。金魚は左向き。前に描いた絵：`kingyo/firmware/art/ref_gpt/30_eat.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/fish_young38_swim.png`, `kingyo/firmware/art/ref_game/fish_young38_turn.png`。4 倍に大きくした確認用 `art/incoming/codex/young38_eat_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## 泳ぐ（子ども）（`child32_swim`・4 コマ・32×29・前の絵あり：31）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/child32_swim.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 4 frame(s) of exactly 32x29 pixels in one horizontal row (image 128x29), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: The goldfish swimming: frames 1-4 swing the tail left, center, right, center; fins move slightly; eyes open, calm smile. Goldfish faces left. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/31_basic_moves.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/fish_child32_swim.png`, `kingyo/firmware/art/ref_game/fish_child32_turn.png`. Also write a 4x enlarged preview `art/incoming/codex/child32_swim_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/child32_swim.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 32×29 ドットぴったりを 4 コマ横 1 列（画像は 128×29）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：金魚が泳ぐ：1〜4 コマで尾を 左・まん中・右・まん中 とふる。ひれも少し動く。目は開いて、おだやかな笑顔。金魚は左向き。前に描いた絵：`kingyo/firmware/art/ref_gpt/31_basic_moves.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/fish_child32_swim.png`, `kingyo/firmware/art/ref_game/fish_child32_turn.png`。4 倍に大きくした確認用 `art/incoming/codex/child32_swim_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## 向きかえ（子ども）（`child32_turn`・5 コマ・32×29・前の絵あり：31）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/child32_turn.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 5 frame(s) of exactly 32x29 pixels in one horizontal row (image 160x29), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: The goldfish turning around: 1 side view facing left, 2 three-quarter view, 3 front view facing the viewer, 4 three-quarter view the other way, 5 side view facing right. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/31_basic_moves.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/fish_child32_swim.png`, `kingyo/firmware/art/ref_game/fish_child32_turn.png`. Also write a 4x enlarged preview `art/incoming/codex/child32_turn_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/child32_turn.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 32×29 ドットぴったりを 5 コマ横 1 列（画像は 160×29）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：金魚が向きをかえる：1 左向きの横、2 ななめ、3 こちらを向いた正面、4 反対のななめ、5 右向きの横。前に描いた絵：`kingyo/firmware/art/ref_gpt/31_basic_moves.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/fish_child32_swim.png`, `kingyo/firmware/art/ref_game/fish_child32_turn.png`。4 倍に大きくした確認用 `art/incoming/codex/child32_turn_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## 食べる（子ども）（`child32_eat`・5 コマ・32×29・前の絵あり：30）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/child32_eat.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 5 frame(s) of exactly 32x29 pixels in one horizontal row (image 160x29), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: The goldfish eating: 1 mouth wide open, 2 mouth closing on food, 3 chewing with puffed cheeks, 4 chewing again, 5 gulp with a happy face. Goldfish faces left. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/30_eat.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/fish_child32_swim.png`, `kingyo/firmware/art/ref_game/fish_child32_turn.png`. Also write a 4x enlarged preview `art/incoming/codex/child32_eat_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/child32_eat.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 32×29 ドットぴったりを 5 コマ横 1 列（画像は 160×29）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：金魚が食べる：1 口を大きく開ける、2 えさをくわえて閉じる、3 ほっぺをふくらませてもぐもぐ、4 もう一度もぐもぐ、5 ごっくんしてうれしい顔。金魚は左向き。前に描いた絵：`kingyo/firmware/art/ref_gpt/30_eat.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/fish_child32_swim.png`, `kingyo/firmware/art/ref_game/fish_child32_turn.png`。4 倍に大きくした確認用 `art/incoming/codex/child32_eat_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## 表情の部品（大人）（`adult44_faces`・11 コマ・44×40・前の絵あり：31）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/adult44_faces.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 11 frame(s) of exactly 44x40 pixels in one horizontal row (image 484x40), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Eleven heads of the same goldfish with different eyes: normal, sparkling, surprised (wide), sleepy (half-closed), happy closed (arcs), squeezed shut, side glance, looking up, teary, spiral (dizzy), X eyes (dead). Goldfish faces left. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/31_basic_moves.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/fish_adult44_swim.png`, `kingyo/firmware/art/ref_game/fish_adult44_turn.png`, `kingyo/firmware/art/ref_game/fish_adult44_eat.png`. Also write a 4x enlarged preview `art/incoming/codex/adult44_faces_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/adult44_faces.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 44×40 ドットぴったりを 11 コマ横 1 列（画像は 484×40）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：同じ金魚の顔で目だけちがう 11 コマ：ふつう、きらきら、びっくり（大きく）、ねむい（半目）、にっこり閉じ（弧）、ぎゅっとつぶる、横目、上を見る、涙目、うず巻き（目が回る）、×（死んだ）。金魚は左向き。前に描いた絵：`kingyo/firmware/art/ref_gpt/31_basic_moves.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/fish_adult44_swim.png`, `kingyo/firmware/art/ref_game/fish_adult44_turn.png`, `kingyo/firmware/art/ref_game/fish_adult44_eat.png`。4 倍に大きくした確認用 `art/incoming/codex/adult44_faces_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## 口の部品（大人）（`adult44_mouths`・6 コマ・44×40・前の絵あり：30）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/adult44_mouths.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 6 frame(s) of exactly 44x40 pixels in one horizontal row (image 264x40), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Six heads of the same goldfish with different mouths: normal lips, smile, big open mouth, small round 'o', wavy worried mouth, tongue out. Goldfish faces left. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/30_eat.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/fish_adult44_swim.png`, `kingyo/firmware/art/ref_game/fish_adult44_turn.png`, `kingyo/firmware/art/ref_game/fish_adult44_eat.png`. Also write a 4x enlarged preview `art/incoming/codex/adult44_mouths_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/adult44_mouths.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 44×40 ドットぴったりを 6 コマ横 1 列（画像は 264×40）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：同じ金魚で口だけちがう 6 コマ：ふつうのくちびる、にっこり、大口、小さなまるい「o」、波線のこまった口、舌をべーっ。金魚は左向き。前に描いた絵：`kingyo/firmware/art/ref_gpt/30_eat.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/fish_adult44_swim.png`, `kingyo/firmware/art/ref_game/fish_adult44_turn.png`, `kingyo/firmware/art/ref_game/fish_adult44_eat.png`。4 倍に大きくした確認用 `art/incoming/codex/adult44_mouths_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## しぐさ：あくび（`g_yawn`・4 コマ・44×44・前の絵あり：31）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/g_yawn.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 4 frame(s) of exactly 44x44 pixels in one horizontal row (image 176x44), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Yawning: 1 mouth starts to open with eyes closing, 2 mouth half open, 3 mouth fully and widely open with eyes squeezed shut and a tear, 4 mouth closing, sleepy eyes. Goldfish faces left. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/31_basic_moves.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/fish_adult44_swim.png`. Also write a 4x enlarged preview `art/incoming/codex/g_yawn_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/g_yawn.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 44×44 ドットぴったりを 4 コマ横 1 列（画像は 176×44）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：あくび：1 目を閉じながら口が開きはじめる、2 口が半分、3 口を大きく全開・目はぎゅっ・涙が 1 つぶ、4 口を閉じる・ねむい目。金魚は左向き。前に描いた絵：`kingyo/firmware/art/ref_gpt/31_basic_moves.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/fish_adult44_swim.png`。4 倍に大きくした確認用 `art/incoming/codex/g_yawn_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## しぐさ：見せびらかし（`g_show`・2 コマ・44×44・前の絵あり：32）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/g_show.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 2 frame(s) of exactly 44x44 pixels in one horizontal row (image 88x44), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Showing off: chest puffed out, fins spread wide, proud closed-eye smile; 2 frames of fins fluttering. The eyes must stay clean and symmetric. Goldfish faces left. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/32_gestures.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/fish_adult44_swim.png`. Also write a 4x enlarged preview `art/incoming/codex/g_show_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/g_show.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 44×44 ドットぴったりを 2 コマ横 1 列（画像は 88×44）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：見せびらかし：胸をはって、ひれを大きく広げ、目を閉じて得意げに笑う。ひれがはためく 2 コマ。目はくずさず左右そろえる。金魚は左向き。前に描いた絵：`kingyo/firmware/art/ref_gpt/32_gestures.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/fish_adult44_swim.png`。4 倍に大きくした確認用 `art/incoming/codex/g_show_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## しぐさ：ごつん（`g_bonk`・3 コマ・44×44）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/g_bonk.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 3 frame(s) of exactly 44x44 pixels in one horizontal row (image 132x44), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Bonk: 1 swimming fast, 2 head squashed against glass (flat front), 3 dazed with a bump on the head and small stars. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/fish_adult44_swim.png`. Also write a 4x enlarged preview `art/incoming/codex/g_bonk_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/g_bonk.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 44×44 ドットぴったりを 3 コマ横 1 列（画像は 132×44）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：ごつん：1 いきおいよく泳ぐ、2 ガラスに頭がぶつかってつぶれる、3 頭にたんこぶ・小さな星でくらくら。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/fish_adult44_swim.png`。4 倍に大きくした確認用 `art/incoming/codex/g_bonk_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## しぐさ：しゃっくり（`g_hiccup`・2 コマ・44×44）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/g_hiccup.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 2 frame(s) of exactly 44x44 pixels in one horizontal row (image 88x44), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Hiccup: 1 normal with closed mouth, 2 body jolts up a little, eyes wide, cheeks puffed. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/fish_adult44_swim.png`. Also write a 4x enlarged preview `art/incoming/codex/g_hiccup_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/g_hiccup.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 44×44 ドットぴったりを 2 コマ横 1 列（画像は 88×44）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：しゃっくり：1 口を閉じてふつう、2 体がぴくっと上がる・目を見開く・ほっぺがぷく。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/fish_adult44_swim.png`。4 倍に大きくした確認用 `art/incoming/codex/g_hiccup_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## しぐさ：しっぽ追い（`g_tail`・4 コマ・44×44・前の絵あり：31）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/g_tail.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 4 frame(s) of exactly 44x44 pixels in one horizontal row (image 176x44), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Chasing its own tail: the body curls into a C shape and spins; 4 frames rotating a quarter turn each. Goldfish faces left. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/31_basic_moves.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/fish_adult44_swim.png`. Also write a 4x enlarged preview `art/incoming/codex/g_tail_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/g_tail.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 44×44 ドットぴったりを 4 コマ横 1 列（画像は 176×44）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：しっぽ追い：体を C の字に丸めてくるくる。4 コマで 4 分の 1 回転ずつ。金魚は左向き。前に描いた絵：`kingyo/firmware/art/ref_gpt/31_basic_moves.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/fish_adult44_swim.png`。4 倍に大きくした確認用 `art/incoming/codex/g_tail_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## しぐさ：くしゃみ（`g_sneeze`・3 コマ・44×44・前の絵あり：31）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/g_sneeze.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 3 frame(s) of exactly 44x44 pixels in one horizontal row (image 132x44), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Sneeze: 1 'ha...' face scrunching, nose up, 2 'ha...' more scrunched, 3 'achoo' with the body thrown backward and a splash of bubbles from the mouth. Goldfish faces left. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/31_basic_moves.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/fish_adult44_swim.png`. Also write a 4x enlarged preview `art/incoming/codex/g_sneeze_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/g_sneeze.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 44×44 ドットぴったりを 3 コマ横 1 列（画像は 132×44）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：くしゃみ：1「は…」顔をくしゃっ・上を向く、2「は…」もっとくしゃっ、3「くしゅん」で体が後ろへ・口から泡がぱっ。金魚は左向き。前に描いた絵：`kingyo/firmware/art/ref_gpt/31_basic_moves.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/fish_adult44_swim.png`。4 倍に大きくした確認用 `art/incoming/codex/g_sneeze_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## しぐさ：うたた寝（`g_nap`・2 コマ・44×44・前の絵あり：31）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/g_nap.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 2 frame(s) of exactly 44x44 pixels in one horizontal row (image 88x44), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Dozing: eyes closed, body tilted slightly down, small 'z' bubbles; 2 frames of slow breathing. Goldfish faces left. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/31_basic_moves.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/fish_adult44_swim.png`. Also write a 4x enlarged preview `art/incoming/codex/g_nap_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/g_nap.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 44×44 ドットぴったりを 2 コマ横 1 列（画像は 88×44）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：うたた寝：目を閉じて少し前に傾く、小さな z の泡。ゆっくり息をする 2 コマ。金魚は左向き。前に描いた絵：`kingyo/firmware/art/ref_gpt/31_basic_moves.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/fish_adult44_swim.png`。4 倍に大きくした確認用 `art/incoming/codex/g_nap_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## 芸：撫でる（`t_pet`・2 コマ・44×44・前の絵あり：32）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/t_pet.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 2 frame(s) of exactly 44x44 pixels in one horizontal row (image 88x44), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Being petted: eyes closed happily, blushing cheeks, little hearts; 2 frames swaying. Goldfish faces left. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/32_gestures.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/fish_adult44_swim.png`. Also write a 4x enlarged preview `art/incoming/codex/t_pet_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/t_pet.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 44×44 ドットぴったりを 2 コマ横 1 列（画像は 88×44）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：撫でられる：うれしそうに目を閉じる、ほっぺ赤、小さなハート。ゆれる 2 コマ。金魚は左向き。前に描いた絵：`kingyo/firmware/art/ref_gpt/32_gestures.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/fish_adult44_swim.png`。4 倍に大きくした確認用 `art/incoming/codex/t_pet_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## 芸：ジャンプ（`t_jump`・2 コマ・44×44・前の絵あり：31）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/t_jump.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 2 frame(s) of exactly 44x44 pixels in one horizontal row (image 88x44), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Jump: 1 leaping out of the water with the body arched back, 2 curled in the air at the top of the jump. Goldfish faces left. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/31_basic_moves.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/fish_adult44_swim.png`. Also write a 4x enlarged preview `art/incoming/codex/t_jump_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/t_jump.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 44×44 ドットぴったりを 2 コマ横 1 列（画像は 88×44）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：ジャンプ：1 体をそらして水から飛び出す、2 てっぺんで空中に丸まる。金魚は左向き。前に描いた絵：`kingyo/firmware/art/ref_gpt/31_basic_moves.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/fish_adult44_swim.png`。4 倍に大きくした確認用 `art/incoming/codex/t_jump_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## 芸：回転（`t_spin`・4 コマ・44×44・前の絵あり：31）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/t_spin.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 4 frame(s) of exactly 44x44 pixels in one horizontal row (image 176x44), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Spin: the goldfish seen from the side rotating; 4 frames with the body pointing left, up, right, down. Goldfish faces left. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/31_basic_moves.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/fish_adult44_swim.png`. Also write a 4x enlarged preview `art/incoming/codex/t_spin_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/t_spin.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 44×44 ドットぴったりを 4 コマ横 1 列（画像は 176×44）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：回転：横から見た金魚が回る。体が 左・上・右・下 を向いた 4 コマ。金魚は左向き。前に描いた絵：`kingyo/firmware/art/ref_gpt/31_basic_moves.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/fish_adult44_swim.png`。4 倍に大きくした確認用 `art/incoming/codex/t_spin_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## 芸：泡（`t_bubble`・3 コマ・44×44）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/t_bubble.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 3 frame(s) of exactly 44x44 pixels in one horizontal row (image 132x44), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Blowing a bubble: 1 cheeks puffed, 2 lips push out a growing bubble, 3 a big round bubble floats away. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/fish_adult44_swim.png`. Also write a 4x enlarged preview `art/incoming/codex/t_bubble_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/t_bubble.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 44×44 ドットぴったりを 3 コマ横 1 列（画像は 132×44）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：泡：1 ほっぺをふくらませる、2 くちびるから泡がふくらむ、3 大きなまるい泡がはなれていく。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/fish_adult44_swim.png`。4 倍に大きくした確認用 `art/incoming/codex/t_bubble_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## 芸：ふくらむ（`t_puff`・3 コマ・44×44）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/t_puff.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 3 frame(s) of exactly 44x44 pixels in one horizontal row (image 132x44), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Puffing up: the body inflates in 3 steps (110%, 125%, 140% round), fins stick out, eyes proud. Goldfish faces left. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/fish_adult44_swim.png`. Also write a 4x enlarged preview `art/incoming/codex/t_puff_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/t_puff.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 44×44 ドットぴったりを 3 コマ横 1 列（画像は 132×44）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：ふくらむ：体が 3 段でふくらむ（110%・125%・140% のまんまる）、ひれがぴんと出る、得意げな目。金魚は左向き。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/fish_adult44_swim.png`。4 倍に大きくした確認用 `art/incoming/codex/t_puff_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## 芸：ロケット（`t_rocket`・2 コマ・44×44・前の絵あり：31）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/t_rocket.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 2 frame(s) of exactly 44x44 pixels in one horizontal row (image 88x44), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: Rocket: body stretched straight pointing up, fins tucked, a trail of bubbles under the tail; 2 frames of the trail flickering. Goldfish faces left. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/31_basic_moves.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/fish_adult44_swim.png`. Also write a 4x enlarged preview `art/incoming/codex/t_rocket_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/t_rocket.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 44×44 ドットぴったりを 2 コマ横 1 列（画像は 88×44）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：ロケット：体をまっすぐにして上を向く、ひれをたたむ、尾の下に泡のすじ。すじがちらちらする 2 コマ。金魚は左向き。前に描いた絵：`kingyo/firmware/art/ref_gpt/31_basic_moves.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/fish_adult44_swim.png`。4 倍に大きくした確認用 `art/incoming/codex/t_rocket_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```
