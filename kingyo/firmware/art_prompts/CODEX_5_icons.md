# Codex 用のプロンプト：6. アイコン・図鑑・タイトル

Codex にそのまま渡す（`codex exec` の引数か、TODO_FOR_CODEX.md の [X#] に貼る）。Codex はプログラムで 1 ドットずつ PNG を作る。

見方：項目ごとに「英語のプロンプト」と「日本語訳」がある。**貼るのは英語のほう**（日本語訳は中身の確認用）。どれも省略なしで、そのままコピペできる。

（`python3 tools/make_art_prompts.py` で作る。手で書きかえない）

## アイコン：腹ぺこ（`icon_hungry`・1 コマ・12×12）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/icon_hungry.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 12x12 pixels in one horizontal row (image 12x12), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A tiny 12x12 pixel icon of an empty bowl. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/icon_hungry.png`. Also write a 4x enlarged preview `art/incoming/codex/icon_hungry_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/icon_hungry.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 12×12 ドットぴったりを 1 コマ横 1 列（画像は 12×12）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：12×12 の小さなアイコン：腹ぺこ。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/icon_hungry.png`。4 倍に大きくした確認用 `art/incoming/codex/icon_hungry_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## アイコン：満腹（`icon_full`・1 コマ・12×12）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/icon_full.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 12x12 pixels in one horizontal row (image 12x12), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A tiny 12x12 pixel icon of a full round belly. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/icon_full.png`. Also write a 4x enlarged preview `art/incoming/codex/icon_full_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/icon_full.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 12×12 ドットぴったりを 1 コマ横 1 列（画像は 12×12）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：12×12 の小さなアイコン：満腹。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/icon_full.png`。4 倍に大きくした確認用 `art/incoming/codex/icon_full_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## アイコン：したいこと（`icon_want`・1 コマ・12×12）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/icon_want.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 12x12 pixels in one horizontal row (image 12x12), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A tiny 12x12 pixel icon of a speech bubble with a heart. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/icon_want.png`. Also write a 4x enlarged preview `art/incoming/codex/icon_want_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/icon_want.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 12×12 ドットぴったりを 1 コマ横 1 列（画像は 12×12）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：12×12 の小さなアイコン：したいこと。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/icon_want.png`。4 倍に大きくした確認用 `art/incoming/codex/icon_want_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## アイコン：赤ちゃん（`icon_baby`・1 コマ・12×12）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/icon_baby.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 12x12 pixels in one horizontal row (image 12x12), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A tiny 12x12 pixel icon of a tiny baby goldfish. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/icon_baby.png`. Also write a 4x enlarged preview `art/incoming/codex/icon_baby_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/icon_baby.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 12×12 ドットぴったりを 1 コマ横 1 列（画像は 12×12）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：12×12 の小さなアイコン：赤ちゃん。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/icon_baby.png`。4 倍に大きくした確認用 `art/incoming/codex/icon_baby_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## アイコン：時計（`icon_clock`・1 コマ・12×12）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/icon_clock.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 12x12 pixels in one horizontal row (image 12x12), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A tiny 12x12 pixel icon of a round clock. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/icon_clock.png`. Also write a 4x enlarged preview `art/incoming/codex/icon_clock_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/icon_clock.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 12×12 ドットぴったりを 1 コマ横 1 列（画像は 12×12）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：12×12 の小さなアイコン：時計。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/icon_clock.png`。4 倍に大きくした確認用 `art/incoming/codex/icon_clock_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## アイコン：光（`icon_shine`・1 コマ・12×12）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/icon_shine.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 12x12 pixels in one horizontal row (image 12x12), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A tiny 12x12 pixel icon of a sparkle. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/icon_shine.png`. Also write a 4x enlarged preview `art/incoming/codex/icon_shine_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/icon_shine.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 12×12 ドットぴったりを 1 コマ横 1 列（画像は 12×12）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：12×12 の小さなアイコン：光。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/icon_shine.png`。4 倍に大きくした確認用 `art/incoming/codex/icon_shine_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## アイコン：ボタン（`icon_btn`・1 コマ・12×12）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/icon_btn.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 12x12 pixels in one horizontal row (image 12x12), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A tiny 12x12 pixel icon of a round push button. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/icon_btn.png`. Also write a 4x enlarged preview `art/incoming/codex/icon_btn_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/icon_btn.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 12×12 ドットぴったりを 1 コマ横 1 列（画像は 12×12）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：12×12 の小さなアイコン：ボタン。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/icon_btn.png`。4 倍に大きくした確認用 `art/incoming/codex/icon_btn_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## アイコン：イベント：カメラ（`icon_ev_camera`・1 コマ・12×12）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/icon_ev_camera.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 12x12 pixels in one horizontal row (image 12x12), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A tiny 12x12 pixel icon of a camera. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/icon_ev_camera.png`. Also write a 4x enlarged preview `art/incoming/codex/icon_ev_camera_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/icon_ev_camera.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 12×12 ドットぴったりを 1 コマ横 1 列（画像は 12×12）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：12×12 の小さなアイコン：イベント：カメラ。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/icon_ev_camera.png`。4 倍に大きくした確認用 `art/incoming/codex/icon_ev_camera_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## アイコン：イベント：板前（`icon_ev_chef`・1 コマ・12×12）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/icon_ev_chef.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 12x12 pixels in one horizontal row (image 12x12), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A tiny 12x12 pixel icon of a sushi chef's hand with a knife. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/icon_ev_chef.png`. Also write a 4x enlarged preview `art/incoming/codex/icon_ev_chef_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/icon_ev_chef.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 12×12 ドットぴったりを 1 コマ横 1 列（画像は 12×12）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：12×12 の小さなアイコン：イベント：板前。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/icon_ev_chef.png`。4 倍に大きくした確認用 `art/incoming/codex/icon_ev_chef_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## アイコン：イベント：おばけ（`icon_ev_ghost`・1 コマ・12×12）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/icon_ev_ghost.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 12x12 pixels in one horizontal row (image 12x12), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A tiny 12x12 pixel icon of a ghost. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/icon_ev_ghost.png`. Also write a 4x enlarged preview `art/incoming/codex/icon_ev_ghost_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/icon_ev_ghost.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 12×12 ドットぴったりを 1 コマ横 1 列（画像は 12×12）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：12×12 の小さなアイコン：イベント：おばけ。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/icon_ev_ghost.png`。4 倍に大きくした確認用 `art/incoming/codex/icon_ev_ghost_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## アイコン：イベント：猛暑（`icon_ev_heat`・1 コマ・12×12）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/icon_ev_heat.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 12x12 pixels in one horizontal row (image 12x12), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A tiny 12x12 pixel icon of a hot sun. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/icon_ev_heat.png`. Also write a 4x enlarged preview `art/incoming/codex/icon_ev_heat_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/icon_ev_heat.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 12×12 ドットぴったりを 1 コマ横 1 列（画像は 12×12）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：12×12 の小さなアイコン：イベント：猛暑。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/icon_ev_heat.png`。4 倍に大きくした確認用 `art/incoming/codex/icon_ev_heat_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## アイコン：イベント：釣り針（`icon_ev_hook`・1 コマ・12×12）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/icon_ev_hook.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 12x12 pixels in one horizontal row (image 12x12), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A tiny 12x12 pixel icon of a fishing hook with a worm. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/icon_ev_hook.png`. Also write a 4x enlarged preview `art/incoming/codex/icon_ev_hook_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/icon_ev_hook.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 12×12 ドットぴったりを 1 コマ横 1 列（画像は 12×12）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：12×12 の小さなアイコン：イベント：釣り針。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/icon_ev_hook.png`。4 倍に大きくした確認用 `art/incoming/codex/icon_ev_hook_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## アイコン：イベント：手品師（`icon_ev_magic`・1 コマ・12×12）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/icon_ev_magic.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 12x12 pixels in one horizontal row (image 12x12), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A tiny 12x12 pixel icon of a top hat. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/icon_ev_magic.png`. Also write a 4x enlarged preview `art/incoming/codex/icon_ev_magic_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/icon_ev_magic.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 12×12 ドットぴったりを 1 コマ横 1 列（画像は 12×12）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：12×12 の小さなアイコン：イベント：手品師。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/icon_ev_magic.png`。4 倍に大きくした確認用 `art/incoming/codex/icon_ev_magic_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## アイコン：イベント：隕石（`icon_ev_meteor`・1 コマ・12×12）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/icon_ev_meteor.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 12x12 pixels in one horizontal row (image 12x12), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A tiny 12x12 pixel icon of a flaming meteor. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/icon_ev_meteor.png`. Also write a 4x enlarged preview `art/incoming/codex/icon_ev_meteor_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/icon_ev_meteor.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 12×12 ドットぴったりを 1 コマ横 1 列（画像は 12×12）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：12×12 の小さなアイコン：イベント：隕石。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/icon_ev_meteor.png`。4 倍に大きくした確認用 `art/incoming/codex/icon_ev_meteor_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## アイコン：イベント：UFO（`icon_ev_ufo`・1 コマ・12×12）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/icon_ev_ufo.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 12x12 pixels in one horizontal row (image 12x12), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A tiny 12x12 pixel icon of a UFO. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/icon_ev_ufo.png`. Also write a 4x enlarged preview `art/incoming/codex/icon_ev_ufo_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/icon_ev_ufo.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 12×12 ドットぴったりを 1 コマ横 1 列（画像は 12×12）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：12×12 の小さなアイコン：イベント：UFO。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/icon_ev_ufo.png`。4 倍に大きくした確認用 `art/incoming/codex/icon_ev_ufo_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## アイコン：イベント：ネコ（`icon_ev_cat`・1 コマ・12×12）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/icon_ev_cat.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 12x12 pixels in one horizontal row (image 12x12), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A tiny 12x12 pixel icon of a cat face. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors. Also write a 4x enlarged preview `art/incoming/codex/icon_ev_cat_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/icon_ev_cat.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 12×12 ドットぴったりを 1 コマ横 1 列（画像は 12×12）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：12×12 の小さなアイコン：イベント：ネコ。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。4 倍に大きくした確認用 `art/incoming/codex/icon_ev_cat_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## アイコン：イベント：停電（`icon_ev_blackout`・1 コマ・12×12）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/icon_ev_blackout.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 12x12 pixels in one horizontal row (image 12x12), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A tiny 12x12 pixel icon of a light bulb turned off. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors. Also write a 4x enlarged preview `art/incoming/codex/icon_ev_blackout_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/icon_ev_blackout.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 12×12 ドットぴったりを 1 コマ横 1 列（画像は 12×12）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：12×12 の小さなアイコン：イベント：停電。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。4 倍に大きくした確認用 `art/incoming/codex/icon_ev_blackout_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## アイコン：イベント：なぞの粒（`icon_ev_mystery`・1 コマ・12×12）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/icon_ev_mystery.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 12x12 pixels in one horizontal row (image 12x12), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A tiny 12x12 pixel icon of a glowing mystery pellet. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors. Also write a 4x enlarged preview `art/incoming/codex/icon_ev_mystery_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/icon_ev_mystery.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 12×12 ドットぴったりを 1 コマ横 1 列（画像は 12×12）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：12×12 の小さなアイコン：イベント：なぞの粒。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。4 倍に大きくした確認用 `art/incoming/codex/icon_ev_mystery_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## アイコン：しぐさ：ごつん（`icon_g_bonk`・1 コマ・12×12）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/icon_g_bonk.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 12x12 pixels in one horizontal row (image 12x12), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A tiny 12x12 pixel icon of a bump with stars. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/icon_g_bonk.png`. Also write a 4x enlarged preview `art/incoming/codex/icon_g_bonk_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/icon_g_bonk.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 12×12 ドットぴったりを 1 コマ横 1 列（画像は 12×12）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：12×12 の小さなアイコン：しぐさ：ごつん。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/icon_g_bonk.png`。4 倍に大きくした確認用 `art/incoming/codex/icon_g_bonk_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## アイコン：しぐさ：しゃっくり（`icon_g_hiccup`・1 コマ・12×12）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/icon_g_hiccup.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 12x12 pixels in one horizontal row (image 12x12), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A tiny 12x12 pixel icon of a small 'hic' bubble. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/icon_g_hiccup.png`. Also write a 4x enlarged preview `art/incoming/codex/icon_g_hiccup_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/icon_g_hiccup.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 12×12 ドットぴったりを 1 コマ横 1 列（画像は 12×12）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：12×12 の小さなアイコン：しぐさ：しゃっくり。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/icon_g_hiccup.png`。4 倍に大きくした確認用 `art/incoming/codex/icon_g_hiccup_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## アイコン：しぐさ：うたた寝（`icon_g_nap`・1 コマ・12×12）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/icon_g_nap.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 12x12 pixels in one horizontal row (image 12x12), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A tiny 12x12 pixel icon of Zzz. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/icon_g_nap.png`. Also write a 4x enlarged preview `art/incoming/codex/icon_g_nap_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/icon_g_nap.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 12×12 ドットぴったりを 1 コマ横 1 列（画像は 12×12）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：12×12 の小さなアイコン：しぐさ：うたた寝。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/icon_g_nap.png`。4 倍に大きくした確認用 `art/incoming/codex/icon_g_nap_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## アイコン：しぐさ：くしゃみ（`icon_g_sneeze`・1 コマ・12×12）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/icon_g_sneeze.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 12x12 pixels in one horizontal row (image 12x12), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A tiny 12x12 pixel icon of a sneeze burst. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/icon_g_sneeze.png`. Also write a 4x enlarged preview `art/incoming/codex/icon_g_sneeze_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/icon_g_sneeze.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 12×12 ドットぴったりを 1 コマ横 1 列（画像は 12×12）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：12×12 の小さなアイコン：しぐさ：くしゃみ。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/icon_g_sneeze.png`。4 倍に大きくした確認用 `art/incoming/codex/icon_g_sneeze_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## アイコン：しぐさ：しっぽ追い（`icon_g_tail`・1 コマ・12×12）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/icon_g_tail.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 12x12 pixels in one horizontal row (image 12x12), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A tiny 12x12 pixel icon of a curled fish tail with a circular arrow. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/icon_g_tail.png`. Also write a 4x enlarged preview `art/incoming/codex/icon_g_tail_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/icon_g_tail.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 12×12 ドットぴったりを 1 コマ横 1 列（画像は 12×12）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：12×12 の小さなアイコン：しぐさ：しっぽ追い。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/icon_g_tail.png`。4 倍に大きくした確認用 `art/incoming/codex/icon_g_tail_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## アイコン：粒：金（`icon_p_gold`・1 コマ・12×12）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/icon_p_gold.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 12x12 pixels in one horizontal row (image 12x12), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A tiny 12x12 pixel icon of a gold pellet. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/icon_p_gold.png`. Also write a 4x enlarged preview `art/incoming/codex/icon_p_gold_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/icon_p_gold.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 12×12 ドットぴったりを 1 コマ横 1 列（画像は 12×12）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：12×12 の小さなアイコン：粒：金。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/icon_p_gold.png`。4 倍に大きくした確認用 `art/incoming/codex/icon_p_gold_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## アイコン：粒：熱い（`icon_p_hot`・1 コマ・12×12）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/icon_p_hot.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 12x12 pixels in one horizontal row (image 12x12), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A tiny 12x12 pixel icon of a red pellet with a flame. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/icon_p_hot.png`. Also write a 4x enlarged preview `art/incoming/codex/icon_p_hot_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/icon_p_hot.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 12×12 ドットぴったりを 1 コマ横 1 列（画像は 12×12）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：12×12 の小さなアイコン：粒：熱い。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/icon_p_hot.png`。4 倍に大きくした確認用 `art/incoming/codex/icon_p_hot_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## アイコン：粒：冷たい（`icon_p_ice`・1 コマ・12×12）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/icon_p_ice.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 12x12 pixels in one horizontal row (image 12x12), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A tiny 12x12 pixel icon of a snowflake pellet. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/icon_p_ice.png`. Also write a 4x enlarged preview `art/incoming/codex/icon_p_ice_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/icon_p_ice.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 12×12 ドットぴったりを 1 コマ横 1 列（画像は 12×12）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：12×12 の小さなアイコン：粒：冷たい。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/icon_p_ice.png`。4 倍に大きくした確認用 `art/incoming/codex/icon_p_ice_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## アイコン：粒：毒（`icon_p_poison`・1 コマ・12×12）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/icon_p_poison.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 12x12 pixels in one horizontal row (image 12x12), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A tiny 12x12 pixel icon of a purple pellet with green dots. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/icon_p_poison.png`. Also write a 4x enlarged preview `art/incoming/codex/icon_p_poison_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/icon_p_poison.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 12×12 ドットぴったりを 1 コマ横 1 列（画像は 12×12）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：12×12 の小さなアイコン：粒：毒。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/icon_p_poison.png`。4 倍に大きくした確認用 `art/incoming/codex/icon_p_poison_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## アイコン：粒：種（`icon_p_seed`・1 コマ・12×12）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/icon_p_seed.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 12x12 pixels in one horizontal row (image 12x12), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A tiny 12x12 pixel icon of a seed. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/icon_p_seed.png`. Also write a 4x enlarged preview `art/incoming/codex/icon_p_seed_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/icon_p_seed.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 12×12 ドットぴったりを 1 コマ横 1 列（画像は 12×12）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：12×12 の小さなアイコン：粒：種。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/icon_p_seed.png`。4 倍に大きくした確認用 `art/incoming/codex/icon_p_seed_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## アイコン：粒：ビリビリ（`icon_p_spark`・1 コマ・12×12）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/icon_p_spark.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 12x12 pixels in one horizontal row (image 12x12), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A tiny 12x12 pixel icon of a pellet with a lightning bolt. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/icon_p_spark.png`. Also write a 4x enlarged preview `art/incoming/codex/icon_p_spark_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/icon_p_spark.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 12×12 ドットぴったりを 1 コマ横 1 列（画像は 12×12）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：12×12 の小さなアイコン：粒：ビリビリ。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/icon_p_spark.png`。4 倍に大きくした確認用 `art/incoming/codex/icon_p_spark_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## アイコン：芸：泡（`icon_t_bubble`・1 コマ・12×12）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/icon_t_bubble.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 12x12 pixels in one horizontal row (image 12x12), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A tiny 12x12 pixel icon of a big bubble. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/icon_t_bubble.png`. Also write a 4x enlarged preview `art/incoming/codex/icon_t_bubble_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/icon_t_bubble.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 12×12 ドットぴったりを 1 コマ横 1 列（画像は 12×12）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：12×12 の小さなアイコン：芸：泡。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/icon_t_bubble.png`。4 倍に大きくした確認用 `art/incoming/codex/icon_t_bubble_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## アイコン：芸：ジャンプ（`icon_t_jump`・1 コマ・12×12）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/icon_t_jump.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 12x12 pixels in one horizontal row (image 12x12), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A tiny 12x12 pixel icon of a fish jumping arc. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/icon_t_jump.png`. Also write a 4x enlarged preview `art/incoming/codex/icon_t_jump_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/icon_t_jump.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 12×12 ドットぴったりを 1 コマ横 1 列（画像は 12×12）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：12×12 の小さなアイコン：芸：ジャンプ。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/icon_t_jump.png`。4 倍に大きくした確認用 `art/incoming/codex/icon_t_jump_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## アイコン：芸：撫でる（`icon_t_pet`・1 コマ・12×12）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/icon_t_pet.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 12x12 pixels in one horizontal row (image 12x12), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A tiny 12x12 pixel icon of a petting hand. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/icon_t_pet.png`. Also write a 4x enlarged preview `art/incoming/codex/icon_t_pet_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/icon_t_pet.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 12×12 ドットぴったりを 1 コマ横 1 列（画像は 12×12）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：12×12 の小さなアイコン：芸：撫でる。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/icon_t_pet.png`。4 倍に大きくした確認用 `art/incoming/codex/icon_t_pet_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## アイコン：芸：ふくらむ（`icon_t_puff`・1 コマ・12×12）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/icon_t_puff.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 12x12 pixels in one horizontal row (image 12x12), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A tiny 12x12 pixel icon of a puffed round fish. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/icon_t_puff.png`. Also write a 4x enlarged preview `art/incoming/codex/icon_t_puff_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/icon_t_puff.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 12×12 ドットぴったりを 1 コマ横 1 列（画像は 12×12）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：12×12 の小さなアイコン：芸：ふくらむ。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/icon_t_puff.png`。4 倍に大きくした確認用 `art/incoming/codex/icon_t_puff_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## アイコン：芸：ロケット（`icon_t_rocket`・1 コマ・12×12）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/icon_t_rocket.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 12x12 pixels in one horizontal row (image 12x12), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A tiny 12x12 pixel icon of a fish pointing up with a trail. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/icon_t_rocket.png`. Also write a 4x enlarged preview `art/incoming/codex/icon_t_rocket_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/icon_t_rocket.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 12×12 ドットぴったりを 1 コマ横 1 列（画像は 12×12）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：12×12 の小さなアイコン：芸：ロケット。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/icon_t_rocket.png`。4 倍に大きくした確認用 `art/incoming/codex/icon_t_rocket_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## アイコン：芸：回転（`icon_t_spin`・1 コマ・12×12）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/icon_t_spin.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 12x12 pixels in one horizontal row (image 12x12), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A tiny 12x12 pixel icon of a circular arrow. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/icon_t_spin.png`. Also write a 4x enlarged preview `art/incoming/codex/icon_t_spin_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/icon_t_spin.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 12×12 ドットぴったりを 1 コマ横 1 列（画像は 12×12）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：12×12 の小さなアイコン：芸：回転。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/icon_t_spin.png`。4 倍に大きくした確認用 `art/incoming/codex/icon_t_spin_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## アイコン：お客さん：タニシ（`icon_v_snail`・1 コマ・12×12）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/icon_v_snail.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 12x12 pixels in one horizontal row (image 12x12), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A tiny 12x12 pixel icon of a pond snail. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors. Also write a 4x enlarged preview `art/incoming/codex/icon_v_snail_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/icon_v_snail.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 12×12 ドットぴったりを 1 コマ横 1 列（画像は 12×12）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：12×12 の小さなアイコン：お客さん：タニシ。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。4 倍に大きくした確認用 `art/incoming/codex/icon_v_snail_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## アイコン：お客さん：カニ（`icon_v_crab`・1 コマ・12×12）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/icon_v_crab.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 12x12 pixels in one horizontal row (image 12x12), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A tiny 12x12 pixel icon of a crab. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/icon_v_crab.png`. Also write a 4x enlarged preview `art/incoming/codex/icon_v_crab_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/icon_v_crab.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 12×12 ドットぴったりを 1 コマ横 1 列（画像は 12×12）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：12×12 の小さなアイコン：お客さん：カニ。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/icon_v_crab.png`。4 倍に大きくした確認用 `art/incoming/codex/icon_v_crab_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## アイコン：お客さん：エビ（`icon_v_shrimp`・1 コマ・12×12）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/icon_v_shrimp.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 12x12 pixels in one horizontal row (image 12x12), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A tiny 12x12 pixel icon of a shrimp. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/icon_v_shrimp.png`. Also write a 4x enlarged preview `art/incoming/codex/icon_v_shrimp_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/icon_v_shrimp.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 12×12 ドットぴったりを 1 コマ横 1 列（画像は 12×12）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：12×12 の小さなアイコン：お客さん：エビ。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/icon_v_shrimp.png`。4 倍に大きくした確認用 `art/incoming/codex/icon_v_shrimp_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## アイコン：お客さん：カメ（`icon_v_turtle`・1 コマ・12×12）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/icon_v_turtle.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 12x12 pixels in one horizontal row (image 12x12), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A tiny 12x12 pixel icon of a turtle. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/icon_v_turtle.png`. Also write a 4x enlarged preview `art/incoming/codex/icon_v_turtle_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/icon_v_turtle.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 12×12 ドットぴったりを 1 コマ横 1 列（画像は 12×12）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：12×12 の小さなアイコン：お客さん：カメ。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/icon_v_turtle.png`。4 倍に大きくした確認用 `art/incoming/codex/icon_v_turtle_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## アイコン：お客さん：ドジョウ（`icon_v_loach`・1 コマ・12×12）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/icon_v_loach.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 12x12 pixels in one horizontal row (image 12x12), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A tiny 12x12 pixel icon of a loach. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/icon_v_loach.png`. Also write a 4x enlarged preview `art/incoming/codex/icon_v_loach_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/icon_v_loach.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 12×12 ドットぴったりを 1 コマ横 1 列（画像は 12×12）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：12×12 の小さなアイコン：お客さん：ドジョウ。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/icon_v_loach.png`。4 倍に大きくした確認用 `art/incoming/codex/icon_v_loach_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## アイコン：お客さん：ナマズ（`icon_v_catfish`・1 コマ・12×12）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/icon_v_catfish.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 12x12 pixels in one horizontal row (image 12x12), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A tiny 12x12 pixel icon of a catfish. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/icon_v_catfish.png`. Also write a 4x enlarged preview `art/incoming/codex/icon_v_catfish_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/icon_v_catfish.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 12×12 ドットぴったりを 1 コマ横 1 列（画像は 12×12）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：12×12 の小さなアイコン：お客さん：ナマズ。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/icon_v_catfish.png`。4 倍に大きくした確認用 `art/incoming/codex/icon_v_catfish_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## アイコン：お客さん：カエル（`icon_v_frog`・1 コマ・12×12）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/icon_v_frog.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 12x12 pixels in one horizontal row (image 12x12), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A tiny 12x12 pixel icon of a frog. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/icon_v_frog.png`. Also write a 4x enlarged preview `art/incoming/codex/icon_v_frog_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/icon_v_frog.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 12×12 ドットぴったりを 1 コマ横 1 列（画像は 12×12）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：12×12 の小さなアイコン：お客さん：カエル。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/icon_v_frog.png`。4 倍に大きくした確認用 `art/incoming/codex/icon_v_frog_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.1 即死：図鑑の小さいカード（`instant_small`・1 コマ・34×28）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/instant_small.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 34x28 pixels in one horizontal row (image 34x28), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.1': the final look of the goldfish only, centered, readable at small size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/small_instant.png`, `kingyo/firmware/art/ref_game/card_instant.png`, `kingyo/firmware/art/ref_game/death_instant.png`. Also write a 4x enlarged preview `art/incoming/codex/instant_small_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/instant_small.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 34×28 ドットぴったりを 1 コマ横 1 列（画像は 34×28）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：34×28 の図鑑の小さいカード（No.1）：金魚の最後の姿だけを中央に、小さくても分かるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/small_instant.png`, `kingyo/firmware/art/ref_game/card_instant.png`, `kingyo/firmware/art/ref_game/death_instant.png`。4 倍に大きくした確認用 `art/incoming/codex/instant_small_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.1 即死：図鑑のマス（`instant_cell`・1 コマ・18×10）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/instant_cell.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 18x10 pixels in one horizontal row (image 18x10), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: An 18x10 tiny zukan cell icon for 'No.1': the silhouette of the goldfish's final look, recognizable at 18x10. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/cell_instant.png`, `kingyo/firmware/art/ref_game/card_instant.png`, `kingyo/firmware/art/ref_game/death_instant.png`. Also write a 4x enlarged preview `art/incoming/codex/instant_cell_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/instant_cell.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 18×10 ドットぴったりを 1 コマ横 1 列（画像は 18×10）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：18×10 の図鑑のマス（No.1）：金魚の最後の姿の形。18×10 で見分けられるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/cell_instant.png`, `kingyo/firmware/art/ref_game/card_instant.png`, `kingyo/firmware/art/ref_game/death_instant.png`。4 倍に大きくした確認用 `art/incoming/codex/instant_cell_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.2 毒入り：図鑑の小さいカード（`poison_small`・1 コマ・34×28）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/poison_small.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 34x28 pixels in one horizontal row (image 34x28), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.2': the final look of the goldfish only, centered, readable at small size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/small_poison.png`, `kingyo/firmware/art/ref_game/card_poison.png`, `kingyo/firmware/art/ref_game/death_poison.png`. Also write a 4x enlarged preview `art/incoming/codex/poison_small_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/poison_small.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 34×28 ドットぴったりを 1 コマ横 1 列（画像は 34×28）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：34×28 の図鑑の小さいカード（No.2）：金魚の最後の姿だけを中央に、小さくても分かるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/small_poison.png`, `kingyo/firmware/art/ref_game/card_poison.png`, `kingyo/firmware/art/ref_game/death_poison.png`。4 倍に大きくした確認用 `art/incoming/codex/poison_small_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.2 毒入り：図鑑のマス（`poison_cell`・1 コマ・18×10）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/poison_cell.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 18x10 pixels in one horizontal row (image 18x10), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: An 18x10 tiny zukan cell icon for 'No.2': the silhouette of the goldfish's final look, recognizable at 18x10. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/cell_poison.png`, `kingyo/firmware/art/ref_game/card_poison.png`, `kingyo/firmware/art/ref_game/death_poison.png`. Also write a 4x enlarged preview `art/incoming/codex/poison_cell_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/poison_cell.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 18×10 ドットぴったりを 1 コマ横 1 列（画像は 18×10）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：18×10 の図鑑のマス（No.2）：金魚の最後の姿の形。18×10 で見分けられるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/cell_poison.png`, `kingyo/firmware/art/ref_game/card_poison.png`, `kingyo/firmware/art/ref_game/death_poison.png`。4 倍に大きくした確認用 `art/incoming/codex/poison_cell_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.3 冷凍魚：図鑑の小さいカード（`frozen_small`・1 コマ・34×28）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/frozen_small.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 34x28 pixels in one horizontal row (image 34x28), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.3': the final look of the goldfish only, centered, readable at small size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/small_frozen.png`, `kingyo/firmware/art/ref_game/card_frozen.png`, `kingyo/firmware/art/ref_game/death_frozen.png`. Also write a 4x enlarged preview `art/incoming/codex/frozen_small_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/frozen_small.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 34×28 ドットぴったりを 1 コマ横 1 列（画像は 34×28）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：34×28 の図鑑の小さいカード（No.3）：金魚の最後の姿だけを中央に、小さくても分かるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/small_frozen.png`, `kingyo/firmware/art/ref_game/card_frozen.png`, `kingyo/firmware/art/ref_game/death_frozen.png`。4 倍に大きくした確認用 `art/incoming/codex/frozen_small_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.3 冷凍魚：図鑑のマス（`frozen_cell`・1 コマ・18×10）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/frozen_cell.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 18x10 pixels in one horizontal row (image 18x10), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: An 18x10 tiny zukan cell icon for 'No.3': the silhouette of the goldfish's final look, recognizable at 18x10. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/cell_frozen.png`, `kingyo/firmware/art/ref_game/card_frozen.png`, `kingyo/firmware/art/ref_game/death_frozen.png`. Also write a 4x enlarged preview `art/incoming/codex/frozen_cell_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/frozen_cell.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 18×10 ドットぴったりを 1 コマ横 1 列（画像は 18×10）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：18×10 の図鑑のマス（No.3）：金魚の最後の姿の形。18×10 で見分けられるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/cell_frozen.png`, `kingyo/firmware/art/ref_game/card_frozen.png`, `kingyo/firmware/art/ref_game/death_frozen.png`。4 倍に大きくした確認用 `art/incoming/codex/frozen_cell_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.4 頭に開花：図鑑の小さいカード（`flower_small`・1 コマ・34×28）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/flower_small.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 34x28 pixels in one horizontal row (image 34x28), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.4': the final look of the goldfish only, centered, readable at small size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/small_flower.png`, `kingyo/firmware/art/ref_game/card_flower.png`, `kingyo/firmware/art/ref_game/death_flower.png`. Also write a 4x enlarged preview `art/incoming/codex/flower_small_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/flower_small.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 34×28 ドットぴったりを 1 コマ横 1 列（画像は 34×28）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：34×28 の図鑑の小さいカード（No.4）：金魚の最後の姿だけを中央に、小さくても分かるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/small_flower.png`, `kingyo/firmware/art/ref_game/card_flower.png`, `kingyo/firmware/art/ref_game/death_flower.png`。4 倍に大きくした確認用 `art/incoming/codex/flower_small_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.4 頭に開花：図鑑のマス（`flower_cell`・1 コマ・18×10）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/flower_cell.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 18x10 pixels in one horizontal row (image 18x10), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: An 18x10 tiny zukan cell icon for 'No.4': the silhouette of the goldfish's final look, recognizable at 18x10. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/cell_flower.png`, `kingyo/firmware/art/ref_game/card_flower.png`, `kingyo/firmware/art/ref_game/death_flower.png`. Also write a 4x enlarged preview `art/incoming/codex/flower_cell_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/flower_cell.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 18×10 ドットぴったりを 1 コマ横 1 列（画像は 18×10）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：18×10 の図鑑のマス（No.4）：金魚の最後の姿の形。18×10 で見分けられるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/cell_flower.png`, `kingyo/firmware/art/ref_game/card_flower.png`, `kingyo/firmware/art/ref_game/death_flower.png`。4 倍に大きくした確認用 `art/incoming/codex/flower_cell_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.5 自分もこんがり：図鑑の小さいカード（`burnt_small`・1 コマ・34×28）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/burnt_small.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 34x28 pixels in one horizontal row (image 34x28), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.5': the final look of the goldfish only, centered, readable at small size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/small_burnt.png`, `kingyo/firmware/art/ref_game/card_burnt.png`, `kingyo/firmware/art/ref_game/death_burnt.png`. Also write a 4x enlarged preview `art/incoming/codex/burnt_small_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/burnt_small.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 34×28 ドットぴったりを 1 コマ横 1 列（画像は 34×28）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：34×28 の図鑑の小さいカード（No.5）：金魚の最後の姿だけを中央に、小さくても分かるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/small_burnt.png`, `kingyo/firmware/art/ref_game/card_burnt.png`, `kingyo/firmware/art/ref_game/death_burnt.png`。4 倍に大きくした確認用 `art/incoming/codex/burnt_small_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.5 自分もこんがり：図鑑のマス（`burnt_cell`・1 コマ・18×10）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/burnt_cell.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 18x10 pixels in one horizontal row (image 18x10), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: An 18x10 tiny zukan cell icon for 'No.5': the silhouette of the goldfish's final look, recognizable at 18x10. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/cell_burnt.png`, `kingyo/firmware/art/ref_game/card_burnt.png`, `kingyo/firmware/art/ref_game/death_burnt.png`. Also write a 4x enlarged preview `art/incoming/codex/burnt_cell_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/burnt_cell.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 18×10 ドットぴったりを 1 コマ横 1 列（画像は 18×10）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：18×10 の図鑑のマス（No.5）：金魚の最後の姿の形。18×10 で見分けられるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/cell_burnt.png`, `kingyo/firmware/art/ref_game/card_burnt.png`, `kingyo/firmware/art/ref_game/death_burnt.png`。4 倍に大きくした確認用 `art/incoming/codex/burnt_cell_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.6 感電：図鑑の小さいカード（`shock_small`・1 コマ・34×28）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/shock_small.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 34x28 pixels in one horizontal row (image 34x28), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.6': the final look of the goldfish only, centered, readable at small size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/small_shock.png`, `kingyo/firmware/art/ref_game/card_shock.png`, `kingyo/firmware/art/ref_game/death_shock.png`. Also write a 4x enlarged preview `art/incoming/codex/shock_small_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/shock_small.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 34×28 ドットぴったりを 1 コマ横 1 列（画像は 34×28）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：34×28 の図鑑の小さいカード（No.6）：金魚の最後の姿だけを中央に、小さくても分かるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/small_shock.png`, `kingyo/firmware/art/ref_game/card_shock.png`, `kingyo/firmware/art/ref_game/death_shock.png`。4 倍に大きくした確認用 `art/incoming/codex/shock_small_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.6 感電：図鑑のマス（`shock_cell`・1 コマ・18×10）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/shock_cell.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 18x10 pixels in one horizontal row (image 18x10), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: An 18x10 tiny zukan cell icon for 'No.6': the silhouette of the goldfish's final look, recognizable at 18x10. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/cell_shock.png`, `kingyo/firmware/art/ref_game/card_shock.png`, `kingyo/firmware/art/ref_game/death_shock.png`. Also write a 4x enlarged preview `art/incoming/codex/shock_cell_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/shock_cell.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 18×10 ドットぴったりを 1 コマ横 1 列（画像は 18×10）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：18×10 の図鑑のマス（No.6）：金魚の最後の姿の形。18×10 で見分けられるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/cell_shock.png`, `kingyo/firmware/art/ref_game/card_shock.png`, `kingyo/firmware/art/ref_game/death_shock.png`。4 倍に大きくした確認用 `art/incoming/codex/shock_cell_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.7 吸い込まれた：図鑑の小さいカード（`sucked_small`・1 コマ・34×28）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/sucked_small.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 34x28 pixels in one horizontal row (image 34x28), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.7': the final look of the goldfish only, centered, readable at small size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/small_sucked.png`, `kingyo/firmware/art/ref_game/card_sucked.png`, `kingyo/firmware/art/ref_game/death_sucked.png`. Also write a 4x enlarged preview `art/incoming/codex/sucked_small_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/sucked_small.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 34×28 ドットぴったりを 1 コマ横 1 列（画像は 34×28）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：34×28 の図鑑の小さいカード（No.7）：金魚の最後の姿だけを中央に、小さくても分かるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/small_sucked.png`, `kingyo/firmware/art/ref_game/card_sucked.png`, `kingyo/firmware/art/ref_game/death_sucked.png`。4 倍に大きくした確認用 `art/incoming/codex/sucked_small_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.7 吸い込まれた：図鑑のマス（`sucked_cell`・1 コマ・18×10）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/sucked_cell.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 18x10 pixels in one horizontal row (image 18x10), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: An 18x10 tiny zukan cell icon for 'No.7': the silhouette of the goldfish's final look, recognizable at 18x10. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/cell_sucked.png`, `kingyo/firmware/art/ref_game/card_sucked.png`, `kingyo/firmware/art/ref_game/death_sucked.png`. Also write a 4x enlarged preview `art/incoming/codex/sucked_cell_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/sucked_cell.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 18×10 ドットぴったりを 1 コマ横 1 列（画像は 18×10）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：18×10 の図鑑のマス（No.7）：金魚の最後の姿の形。18×10 で見分けられるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/cell_sucked.png`, `kingyo/firmware/art/ref_game/card_sucked.png`, `kingyo/firmware/art/ref_game/death_sucked.png`。4 倍に大きくした確認用 `art/incoming/codex/sucked_cell_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.8 磨きすぎ：図鑑の小さいカード（`overpolished_small`・1 コマ・34×28・前の絵あり：05）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/overpolished_small.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 34x28 pixels in one horizontal row (image 34x28), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.8': the final look of the goldfish only, centered, readable at small size. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/05_overpolished.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/small_overpolished.png`, `kingyo/firmware/art/ref_game/card_overpolished.png`, `kingyo/firmware/art/ref_game/death_overpolished.png`. Also write a 4x enlarged preview `art/incoming/codex/overpolished_small_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/overpolished_small.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 34×28 ドットぴったりを 1 コマ横 1 列（画像は 34×28）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：34×28 の図鑑の小さいカード（No.8）：金魚の最後の姿だけを中央に、小さくても分かるように。前に描いた絵：`kingyo/firmware/art/ref_gpt/05_overpolished.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/small_overpolished.png`, `kingyo/firmware/art/ref_game/card_overpolished.png`, `kingyo/firmware/art/ref_game/death_overpolished.png`。4 倍に大きくした確認用 `art/incoming/codex/overpolished_small_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.8 磨きすぎ：図鑑のマス（`overpolished_cell`・1 コマ・18×10・前の絵あり：05）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/overpolished_cell.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 18x10 pixels in one horizontal row (image 18x10), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: An 18x10 tiny zukan cell icon for 'No.8': the silhouette of the goldfish's final look, recognizable at 18x10. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/05_overpolished.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/cell_overpolished.png`, `kingyo/firmware/art/ref_game/card_overpolished.png`, `kingyo/firmware/art/ref_game/death_overpolished.png`. Also write a 4x enlarged preview `art/incoming/codex/overpolished_cell_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/overpolished_cell.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 18×10 ドットぴったりを 1 コマ横 1 列（画像は 18×10）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：18×10 の図鑑のマス（No.8）：金魚の最後の姿の形。18×10 で見分けられるように。前に描いた絵：`kingyo/firmware/art/ref_gpt/05_overpolished.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/cell_overpolished.png`, `kingyo/firmware/art/ref_game/card_overpolished.png`, `kingyo/firmware/art/ref_game/death_overpolished.png`。4 倍に大きくした確認用 `art/incoming/codex/overpolished_cell_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.9 猫の手だった：図鑑の小さいカード（`cat_small`・1 コマ・34×28・前の絵あり：22）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/cat_small.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 34x28 pixels in one horizontal row (image 34x28), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.9': the final look of the goldfish only, centered, readable at small size. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/22_cat_paw.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/small_cat.png`, `kingyo/firmware/art/ref_game/card_cat.png`, `kingyo/firmware/art/ref_game/death_cat.png`. Also write a 4x enlarged preview `art/incoming/codex/cat_small_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/cat_small.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 34×28 ドットぴったりを 1 コマ横 1 列（画像は 34×28）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：34×28 の図鑑の小さいカード（No.9）：金魚の最後の姿だけを中央に、小さくても分かるように。前に描いた絵：`kingyo/firmware/art/ref_gpt/22_cat_paw.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/small_cat.png`, `kingyo/firmware/art/ref_game/card_cat.png`, `kingyo/firmware/art/ref_game/death_cat.png`。4 倍に大きくした確認用 `art/incoming/codex/cat_small_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.9 猫の手だった：図鑑のマス（`cat_cell`・1 コマ・18×10・前の絵あり：22）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/cat_cell.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 18x10 pixels in one horizontal row (image 18x10), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: An 18x10 tiny zukan cell icon for 'No.9': the silhouette of the goldfish's final look, recognizable at 18x10. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/22_cat_paw.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/cell_cat.png`, `kingyo/firmware/art/ref_game/card_cat.png`, `kingyo/firmware/art/ref_game/death_cat.png`. Also write a 4x enlarged preview `art/incoming/codex/cat_cell_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/cat_cell.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 18×10 ドットぴったりを 1 コマ横 1 列（画像は 18×10）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：18×10 の図鑑のマス（No.9）：金魚の最後の姿の形。18×10 で見分けられるように。前に描いた絵：`kingyo/firmware/art/ref_gpt/22_cat_paw.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/cell_cat.png`, `kingyo/firmware/art/ref_game/card_cat.png`, `kingyo/firmware/art/ref_game/death_cat.png`。4 倍に大きくした確認用 `art/incoming/codex/cat_cell_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.10 鳥のおやつ：図鑑の小さいカード（`bird_small`・1 コマ・34×28・前の絵あり：10・14）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/bird_small.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 34x28 pixels in one horizontal row (image 34x28), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.10': the final look of the goldfish only, centered, readable at small size. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/10_bird.png`, `kingyo/firmware/art/ref_gpt/14_bird_carry.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/small_bird.png`, `kingyo/firmware/art/ref_game/card_bird.png`, `kingyo/firmware/art/ref_game/death_bird.png`. Also write a 4x enlarged preview `art/incoming/codex/bird_small_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/bird_small.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 34×28 ドットぴったりを 1 コマ横 1 列（画像は 34×28）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：34×28 の図鑑の小さいカード（No.10）：金魚の最後の姿だけを中央に、小さくても分かるように。前に描いた絵：`kingyo/firmware/art/ref_gpt/10_bird.png`, `kingyo/firmware/art/ref_gpt/14_bird_carry.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/small_bird.png`, `kingyo/firmware/art/ref_game/card_bird.png`, `kingyo/firmware/art/ref_game/death_bird.png`。4 倍に大きくした確認用 `art/incoming/codex/bird_small_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.10 鳥のおやつ：図鑑のマス（`bird_cell`・1 コマ・18×10・前の絵あり：10・14）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/bird_cell.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 18x10 pixels in one horizontal row (image 18x10), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: An 18x10 tiny zukan cell icon for 'No.10': the silhouette of the goldfish's final look, recognizable at 18x10. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/10_bird.png`, `kingyo/firmware/art/ref_gpt/14_bird_carry.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/cell_bird.png`, `kingyo/firmware/art/ref_game/card_bird.png`, `kingyo/firmware/art/ref_game/death_bird.png`. Also write a 4x enlarged preview `art/incoming/codex/bird_cell_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/bird_cell.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 18×10 ドットぴったりを 1 コマ横 1 列（画像は 18×10）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：18×10 の図鑑のマス（No.10）：金魚の最後の姿の形。18×10 で見分けられるように。前に描いた絵：`kingyo/firmware/art/ref_gpt/10_bird.png`, `kingyo/firmware/art/ref_gpt/14_bird_carry.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/cell_bird.png`, `kingyo/firmware/art/ref_game/card_bird.png`, `kingyo/firmware/art/ref_game/death_bird.png`。4 倍に大きくした確認用 `art/incoming/codex/bird_cell_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.11 回りすぎ：図鑑の小さいカード（`dizzy_small`・1 コマ・34×28）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/dizzy_small.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 34x28 pixels in one horizontal row (image 34x28), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.11': the final look of the goldfish only, centered, readable at small size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/small_dizzy.png`, `kingyo/firmware/art/ref_game/card_dizzy.png`, `kingyo/firmware/art/ref_game/death_dizzy.png`. Also write a 4x enlarged preview `art/incoming/codex/dizzy_small_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/dizzy_small.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 34×28 ドットぴったりを 1 コマ横 1 列（画像は 34×28）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：34×28 の図鑑の小さいカード（No.11）：金魚の最後の姿だけを中央に、小さくても分かるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/small_dizzy.png`, `kingyo/firmware/art/ref_game/card_dizzy.png`, `kingyo/firmware/art/ref_game/death_dizzy.png`。4 倍に大きくした確認用 `art/incoming/codex/dizzy_small_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.11 回りすぎ：図鑑のマス（`dizzy_cell`・1 コマ・18×10）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/dizzy_cell.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 18x10 pixels in one horizontal row (image 18x10), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: An 18x10 tiny zukan cell icon for 'No.11': the silhouette of the goldfish's final look, recognizable at 18x10. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/cell_dizzy.png`, `kingyo/firmware/art/ref_game/card_dizzy.png`, `kingyo/firmware/art/ref_game/death_dizzy.png`. Also write a 4x enlarged preview `art/incoming/codex/dizzy_cell_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/dizzy_cell.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 18×10 ドットぴったりを 1 コマ横 1 列（画像は 18×10）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：18×10 の図鑑のマス（No.11）：金魚の最後の姿の形。18×10 で見分けられるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/cell_dizzy.png`, `kingyo/firmware/art/ref_game/card_dizzy.png`, `kingyo/firmware/art/ref_game/death_dizzy.png`。4 倍に大きくした確認用 `art/incoming/codex/dizzy_cell_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.12 泡と消えた：図鑑の小さいカード（`bubblegone_small`・1 コマ・34×28）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/bubblegone_small.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 34x28 pixels in one horizontal row (image 34x28), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.12': the final look of the goldfish only, centered, readable at small size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/small_bubblegone.png`, `kingyo/firmware/art/ref_game/card_bubblegone.png`, `kingyo/firmware/art/ref_game/death_bubblegone.png`. Also write a 4x enlarged preview `art/incoming/codex/bubblegone_small_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/bubblegone_small.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 34×28 ドットぴったりを 1 コマ横 1 列（画像は 34×28）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：34×28 の図鑑の小さいカード（No.12）：金魚の最後の姿だけを中央に、小さくても分かるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/small_bubblegone.png`, `kingyo/firmware/art/ref_game/card_bubblegone.png`, `kingyo/firmware/art/ref_game/death_bubblegone.png`。4 倍に大きくした確認用 `art/incoming/codex/bubblegone_small_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.12 泡と消えた：図鑑のマス（`bubblegone_cell`・1 コマ・18×10）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/bubblegone_cell.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 18x10 pixels in one horizontal row (image 18x10), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: An 18x10 tiny zukan cell icon for 'No.12': the silhouette of the goldfish's final look, recognizable at 18x10. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/cell_bubblegone.png`, `kingyo/firmware/art/ref_game/card_bubblegone.png`, `kingyo/firmware/art/ref_game/death_bubblegone.png`. Also write a 4x enlarged preview `art/incoming/codex/bubblegone_cell_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/bubblegone_cell.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 18×10 ドットぴったりを 1 コマ横 1 列（画像は 18×10）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：18×10 の図鑑のマス（No.12）：金魚の最後の姿の形。18×10 で見分けられるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/cell_bubblegone.png`, `kingyo/firmware/art/ref_game/card_bubblegone.png`, `kingyo/firmware/art/ref_game/death_bubblegone.png`。4 倍に大きくした確認用 `art/incoming/codex/bubblegone_cell_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.13 浮いたまま：図鑑の小さいカード（`floataway_small`・1 コマ・34×28）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/floataway_small.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 34x28 pixels in one horizontal row (image 34x28), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.13': the final look of the goldfish only, centered, readable at small size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/small_floataway.png`, `kingyo/firmware/art/ref_game/card_floataway.png`, `kingyo/firmware/art/ref_game/death_floataway.png`. Also write a 4x enlarged preview `art/incoming/codex/floataway_small_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/floataway_small.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 34×28 ドットぴったりを 1 コマ横 1 列（画像は 34×28）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：34×28 の図鑑の小さいカード（No.13）：金魚の最後の姿だけを中央に、小さくても分かるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/small_floataway.png`, `kingyo/firmware/art/ref_game/card_floataway.png`, `kingyo/firmware/art/ref_game/death_floataway.png`。4 倍に大きくした確認用 `art/incoming/codex/floataway_small_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.13 浮いたまま：図鑑のマス（`floataway_cell`・1 コマ・18×10）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/floataway_cell.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 18x10 pixels in one horizontal row (image 18x10), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: An 18x10 tiny zukan cell icon for 'No.13': the silhouette of the goldfish's final look, recognizable at 18x10. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/cell_floataway.png`, `kingyo/firmware/art/ref_game/card_floataway.png`, `kingyo/firmware/art/ref_game/death_floataway.png`. Also write a 4x enlarged preview `art/incoming/codex/floataway_cell_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/floataway_cell.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 18×10 ドットぴったりを 1 コマ横 1 列（画像は 18×10）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：18×10 の図鑑のマス（No.13）：金魚の最後の姿の形。18×10 で見分けられるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/cell_floataway.png`, `kingyo/firmware/art/ref_game/card_floataway.png`, `kingyo/firmware/art/ref_game/death_floataway.png`。4 倍に大きくした確認用 `art/incoming/codex/floataway_cell_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.14 すくえちゃった：図鑑の小さいカード（`netted_small`・1 コマ・34×28）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/netted_small.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 34x28 pixels in one horizontal row (image 34x28), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.14': the final look of the goldfish only, centered, readable at small size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/small_netted.png`, `kingyo/firmware/art/ref_game/card_netted.png`, `kingyo/firmware/art/ref_game/death_netted.png`. Also write a 4x enlarged preview `art/incoming/codex/netted_small_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/netted_small.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 34×28 ドットぴったりを 1 コマ横 1 列（画像は 34×28）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：34×28 の図鑑の小さいカード（No.14）：金魚の最後の姿だけを中央に、小さくても分かるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/small_netted.png`, `kingyo/firmware/art/ref_game/card_netted.png`, `kingyo/firmware/art/ref_game/death_netted.png`。4 倍に大きくした確認用 `art/incoming/codex/netted_small_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.14 すくえちゃった：図鑑のマス（`netted_cell`・1 コマ・18×10）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/netted_cell.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 18x10 pixels in one horizontal row (image 18x10), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: An 18x10 tiny zukan cell icon for 'No.14': the silhouette of the goldfish's final look, recognizable at 18x10. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/cell_netted.png`, `kingyo/firmware/art/ref_game/card_netted.png`, `kingyo/firmware/art/ref_game/death_netted.png`. Also write a 4x enlarged preview `art/incoming/codex/netted_cell_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/netted_cell.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 18×10 ドットぴったりを 1 コマ横 1 列（画像は 18×10）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：18×10 の図鑑のマス（No.14）：金魚の最後の姿の形。18×10 で見分けられるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/cell_netted.png`, `kingyo/firmware/art/ref_game/card_netted.png`, `kingyo/firmware/art/ref_game/death_netted.png`。4 倍に大きくした確認用 `art/incoming/codex/netted_cell_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.15 ガラスに刺さった：図鑑の小さいカード（`stuck_small`・1 コマ・34×28）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/stuck_small.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 34x28 pixels in one horizontal row (image 34x28), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.15': the final look of the goldfish only, centered, readable at small size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/small_stuck.png`, `kingyo/firmware/art/ref_game/card_stuck.png`, `kingyo/firmware/art/ref_game/death_stuck.png`. Also write a 4x enlarged preview `art/incoming/codex/stuck_small_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/stuck_small.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 34×28 ドットぴったりを 1 コマ横 1 列（画像は 34×28）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：34×28 の図鑑の小さいカード（No.15）：金魚の最後の姿だけを中央に、小さくても分かるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/small_stuck.png`, `kingyo/firmware/art/ref_game/card_stuck.png`, `kingyo/firmware/art/ref_game/death_stuck.png`。4 倍に大きくした確認用 `art/incoming/codex/stuck_small_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.15 ガラスに刺さった：図鑑のマス（`stuck_cell`・1 コマ・18×10）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/stuck_cell.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 18x10 pixels in one horizontal row (image 18x10), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: An 18x10 tiny zukan cell icon for 'No.15': the silhouette of the goldfish's final look, recognizable at 18x10. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/cell_stuck.png`, `kingyo/firmware/art/ref_game/card_stuck.png`, `kingyo/firmware/art/ref_game/death_stuck.png`. Also write a 4x enlarged preview `art/incoming/codex/stuck_cell_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/stuck_cell.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 18×10 ドットぴったりを 1 コマ横 1 列（画像は 18×10）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：18×10 の図鑑のマス（No.15）：金魚の最後の姿の形。18×10 で見分けられるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/cell_stuck.png`, `kingyo/firmware/art/ref_game/card_stuck.png`, `kingyo/firmware/art/ref_game/death_stuck.png`。4 倍に大きくした確認用 `art/incoming/codex/stuck_cell_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.16 結んじゃった：図鑑の小さいカード（`knotted_small`・1 コマ・34×28）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/knotted_small.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 34x28 pixels in one horizontal row (image 34x28), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.16': the final look of the goldfish only, centered, readable at small size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/small_knotted.png`, `kingyo/firmware/art/ref_game/card_knotted.png`, `kingyo/firmware/art/ref_game/death_knotted.png`. Also write a 4x enlarged preview `art/incoming/codex/knotted_small_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/knotted_small.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 34×28 ドットぴったりを 1 コマ横 1 列（画像は 34×28）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：34×28 の図鑑の小さいカード（No.16）：金魚の最後の姿だけを中央に、小さくても分かるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/small_knotted.png`, `kingyo/firmware/art/ref_game/card_knotted.png`, `kingyo/firmware/art/ref_game/death_knotted.png`。4 倍に大きくした確認用 `art/incoming/codex/knotted_small_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.16 結んじゃった：図鑑のマス（`knotted_cell`・1 コマ・18×10）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/knotted_cell.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 18x10 pixels in one horizontal row (image 18x10), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: An 18x10 tiny zukan cell icon for 'No.16': the silhouette of the goldfish's final look, recognizable at 18x10. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/cell_knotted.png`, `kingyo/firmware/art/ref_game/card_knotted.png`, `kingyo/firmware/art/ref_game/death_knotted.png`. Also write a 4x enlarged preview `art/incoming/codex/knotted_cell_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/knotted_cell.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 18×10 ドットぴったりを 1 コマ横 1 列（画像は 18×10）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：18×10 の図鑑のマス（No.16）：金魚の最後の姿の形。18×10 で見分けられるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/cell_knotted.png`, `kingyo/firmware/art/ref_game/card_knotted.png`, `kingyo/firmware/art/ref_game/death_knotted.png`。4 倍に大きくした確認用 `art/incoming/codex/knotted_cell_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.17 ぺらぺら：図鑑の小さいカード（`flat_small`・1 コマ・34×28）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/flat_small.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 34x28 pixels in one horizontal row (image 34x28), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.17': the final look of the goldfish only, centered, readable at small size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/small_flat.png`, `kingyo/firmware/art/ref_game/card_flat.png`, `kingyo/firmware/art/ref_game/death_flat.png`. Also write a 4x enlarged preview `art/incoming/codex/flat_small_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/flat_small.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 34×28 ドットぴったりを 1 コマ横 1 列（画像は 34×28）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：34×28 の図鑑の小さいカード（No.17）：金魚の最後の姿だけを中央に、小さくても分かるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/small_flat.png`, `kingyo/firmware/art/ref_game/card_flat.png`, `kingyo/firmware/art/ref_game/death_flat.png`。4 倍に大きくした確認用 `art/incoming/codex/flat_small_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.17 ぺらぺら：図鑑のマス（`flat_cell`・1 コマ・18×10）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/flat_cell.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 18x10 pixels in one horizontal row (image 18x10), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: An 18x10 tiny zukan cell icon for 'No.17': the silhouette of the goldfish's final look, recognizable at 18x10. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/cell_flat.png`, `kingyo/firmware/art/ref_game/card_flat.png`, `kingyo/firmware/art/ref_game/death_flat.png`. Also write a 4x enlarged preview `art/incoming/codex/flat_cell_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/flat_cell.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 18×10 ドットぴったりを 1 コマ横 1 列（画像は 18×10）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：18×10 の図鑑のマス（No.17）：金魚の最後の姿の形。18×10 で見分けられるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/cell_flat.png`, `kingyo/firmware/art/ref_game/card_flat.png`, `kingyo/firmware/art/ref_game/death_flat.png`。4 倍に大きくした確認用 `art/incoming/codex/flat_cell_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.18 起きなかった：図鑑の小さいカード（`nowake_small`・1 コマ・34×28）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/nowake_small.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 34x28 pixels in one horizontal row (image 34x28), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.18': the final look of the goldfish only, centered, readable at small size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/small_nowake.png`, `kingyo/firmware/art/ref_game/card_nowake.png`, `kingyo/firmware/art/ref_game/death_nowake.png`. Also write a 4x enlarged preview `art/incoming/codex/nowake_small_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/nowake_small.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 34×28 ドットぴったりを 1 コマ横 1 列（画像は 34×28）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：34×28 の図鑑の小さいカード（No.18）：金魚の最後の姿だけを中央に、小さくても分かるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/small_nowake.png`, `kingyo/firmware/art/ref_game/card_nowake.png`, `kingyo/firmware/art/ref_game/death_nowake.png`。4 倍に大きくした確認用 `art/incoming/codex/nowake_small_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.18 起きなかった：図鑑のマス（`nowake_cell`・1 コマ・18×10）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/nowake_cell.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 18x10 pixels in one horizontal row (image 18x10), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: An 18x10 tiny zukan cell icon for 'No.18': the silhouette of the goldfish's final look, recognizable at 18x10. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/cell_nowake.png`, `kingyo/firmware/art/ref_game/card_nowake.png`, `kingyo/firmware/art/ref_game/death_nowake.png`. Also write a 4x enlarged preview `art/incoming/codex/nowake_cell_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/nowake_cell.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 18×10 ドットぴったりを 1 コマ横 1 列（画像は 18×10）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：18×10 の図鑑のマス（No.18）：金魚の最後の姿の形。18×10 で見分けられるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/cell_nowake.png`, `kingyo/firmware/art/ref_game/card_nowake.png`, `kingyo/firmware/art/ref_game/death_nowake.png`。4 倍に大きくした確認用 `art/incoming/codex/nowake_cell_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.19 飛び出した：図鑑の小さいカード（`jumpout_small`・1 コマ・34×28）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/jumpout_small.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 34x28 pixels in one horizontal row (image 34x28), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.19': the final look of the goldfish only, centered, readable at small size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/small_jumpout.png`, `kingyo/firmware/art/ref_game/card_jumpout.png`, `kingyo/firmware/art/ref_game/death_jumpout.png`. Also write a 4x enlarged preview `art/incoming/codex/jumpout_small_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/jumpout_small.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 34×28 ドットぴったりを 1 コマ横 1 列（画像は 34×28）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：34×28 の図鑑の小さいカード（No.19）：金魚の最後の姿だけを中央に、小さくても分かるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/small_jumpout.png`, `kingyo/firmware/art/ref_game/card_jumpout.png`, `kingyo/firmware/art/ref_game/death_jumpout.png`。4 倍に大きくした確認用 `art/incoming/codex/jumpout_small_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.19 飛び出した：図鑑のマス（`jumpout_cell`・1 コマ・18×10）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/jumpout_cell.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 18x10 pixels in one horizontal row (image 18x10), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: An 18x10 tiny zukan cell icon for 'No.19': the silhouette of the goldfish's final look, recognizable at 18x10. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/cell_jumpout.png`, `kingyo/firmware/art/ref_game/card_jumpout.png`, `kingyo/firmware/art/ref_game/death_jumpout.png`. Also write a 4x enlarged preview `art/incoming/codex/jumpout_cell_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/jumpout_cell.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 18×10 ドットぴったりを 1 コマ横 1 列（画像は 18×10）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：18×10 の図鑑のマス（No.19）：金魚の最後の姿の形。18×10 で見分けられるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/cell_jumpout.png`, `kingyo/firmware/art/ref_game/card_jumpout.png`, `kingyo/firmware/art/ref_game/death_jumpout.png`。4 倍に大きくした確認用 `art/incoming/codex/jumpout_cell_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.20 宇宙人にさらわれた：図鑑の小さいカード（`abducted_small`・1 コマ・34×28）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/abducted_small.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 34x28 pixels in one horizontal row (image 34x28), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.20': the final look of the goldfish only, centered, readable at small size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/small_abducted.png`, `kingyo/firmware/art/ref_game/card_abducted.png`, `kingyo/firmware/art/ref_game/death_abducted.png`. Also write a 4x enlarged preview `art/incoming/codex/abducted_small_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/abducted_small.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 34×28 ドットぴったりを 1 コマ横 1 列（画像は 34×28）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：34×28 の図鑑の小さいカード（No.20）：金魚の最後の姿だけを中央に、小さくても分かるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/small_abducted.png`, `kingyo/firmware/art/ref_game/card_abducted.png`, `kingyo/firmware/art/ref_game/death_abducted.png`。4 倍に大きくした確認用 `art/incoming/codex/abducted_small_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.20 宇宙人にさらわれた：図鑑のマス（`abducted_cell`・1 コマ・18×10）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/abducted_cell.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 18x10 pixels in one horizontal row (image 18x10), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: An 18x10 tiny zukan cell icon for 'No.20': the silhouette of the goldfish's final look, recognizable at 18x10. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/cell_abducted.png`, `kingyo/firmware/art/ref_game/card_abducted.png`, `kingyo/firmware/art/ref_game/death_abducted.png`. Also write a 4x enlarged preview `art/incoming/codex/abducted_cell_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/abducted_cell.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 18×10 ドットぴったりを 1 コマ横 1 列（画像は 18×10）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：18×10 の図鑑のマス（No.20）：金魚の最後の姿の形。18×10 で見分けられるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/cell_abducted.png`, `kingyo/firmware/art/ref_game/card_abducted.png`, `kingyo/firmware/art/ref_game/death_abducted.png`。4 倍に大きくした確認用 `art/incoming/codex/abducted_cell_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.21 寿司にされた：図鑑の小さいカード（`sushi_small`・1 コマ・34×28・前の絵あり：07）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/sushi_small.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 34x28 pixels in one horizontal row (image 34x28), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.21': the final look of the goldfish only, centered, readable at small size. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/07_sushi.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/small_sushi.png`, `kingyo/firmware/art/ref_game/card_sushi.png`, `kingyo/firmware/art/ref_game/death_sushi.png`. Also write a 4x enlarged preview `art/incoming/codex/sushi_small_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/sushi_small.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 34×28 ドットぴったりを 1 コマ横 1 列（画像は 34×28）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：34×28 の図鑑の小さいカード（No.21）：金魚の最後の姿だけを中央に、小さくても分かるように。前に描いた絵：`kingyo/firmware/art/ref_gpt/07_sushi.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/small_sushi.png`, `kingyo/firmware/art/ref_game/card_sushi.png`, `kingyo/firmware/art/ref_game/death_sushi.png`。4 倍に大きくした確認用 `art/incoming/codex/sushi_small_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.21 寿司にされた：図鑑のマス（`sushi_cell`・1 コマ・18×10・前の絵あり：07）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/sushi_cell.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 18x10 pixels in one horizontal row (image 18x10), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: An 18x10 tiny zukan cell icon for 'No.21': the silhouette of the goldfish's final look, recognizable at 18x10. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/07_sushi.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/cell_sushi.png`, `kingyo/firmware/art/ref_game/card_sushi.png`, `kingyo/firmware/art/ref_game/death_sushi.png`. Also write a 4x enlarged preview `art/incoming/codex/sushi_cell_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/sushi_cell.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 18×10 ドットぴったりを 1 コマ横 1 列（画像は 18×10）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：18×10 の図鑑のマス（No.21）：金魚の最後の姿の形。18×10 で見分けられるように。前に描いた絵：`kingyo/firmware/art/ref_gpt/07_sushi.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/cell_sushi.png`, `kingyo/firmware/art/ref_game/card_sushi.png`, `kingyo/firmware/art/ref_game/death_sushi.png`。4 倍に大きくした確認用 `art/incoming/codex/sushi_cell_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.22 隕石直撃：図鑑の小さいカード（`meteor_small`・1 コマ・34×28）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/meteor_small.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 34x28 pixels in one horizontal row (image 34x28), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.22': the final look of the goldfish only, centered, readable at small size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/small_meteor.png`, `kingyo/firmware/art/ref_game/card_meteor.png`, `kingyo/firmware/art/ref_game/death_meteor.png`. Also write a 4x enlarged preview `art/incoming/codex/meteor_small_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/meteor_small.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 34×28 ドットぴったりを 1 コマ横 1 列（画像は 34×28）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：34×28 の図鑑の小さいカード（No.22）：金魚の最後の姿だけを中央に、小さくても分かるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/small_meteor.png`, `kingyo/firmware/art/ref_game/card_meteor.png`, `kingyo/firmware/art/ref_game/death_meteor.png`。4 倍に大きくした確認用 `art/incoming/codex/meteor_small_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.22 隕石直撃：図鑑のマス（`meteor_cell`・1 コマ・18×10）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/meteor_cell.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 18x10 pixels in one horizontal row (image 18x10), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: An 18x10 tiny zukan cell icon for 'No.22': the silhouette of the goldfish's final look, recognizable at 18x10. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/cell_meteor.png`, `kingyo/firmware/art/ref_game/card_meteor.png`, `kingyo/firmware/art/ref_game/death_meteor.png`. Also write a 4x enlarged preview `art/incoming/codex/meteor_cell_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/meteor_cell.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 18×10 ドットぴったりを 1 コマ横 1 列（画像は 18×10）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：18×10 の図鑑のマス（No.22）：金魚の最後の姿の形。18×10 で見分けられるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/cell_meteor.png`, `kingyo/firmware/art/ref_game/card_meteor.png`, `kingyo/firmware/art/ref_game/death_meteor.png`。4 倍に大きくした確認用 `art/incoming/codex/meteor_cell_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.23 おばけになった：図鑑の小さいカード（`possessed_small`・1 コマ・34×28・前の絵あり：17・29）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/possessed_small.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 34x28 pixels in one horizontal row (image 34x28), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.23': the final look of the goldfish only, centered, readable at small size. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/17_possessed.png`, `kingyo/firmware/art/ref_gpt/29_possessed_end.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/small_possessed.png`, `kingyo/firmware/art/ref_game/card_possessed.png`, `kingyo/firmware/art/ref_game/death_possessed.png`. Also write a 4x enlarged preview `art/incoming/codex/possessed_small_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/possessed_small.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 34×28 ドットぴったりを 1 コマ横 1 列（画像は 34×28）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：34×28 の図鑑の小さいカード（No.23）：金魚の最後の姿だけを中央に、小さくても分かるように。前に描いた絵：`kingyo/firmware/art/ref_gpt/17_possessed.png`, `kingyo/firmware/art/ref_gpt/29_possessed_end.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/small_possessed.png`, `kingyo/firmware/art/ref_game/card_possessed.png`, `kingyo/firmware/art/ref_game/death_possessed.png`。4 倍に大きくした確認用 `art/incoming/codex/possessed_small_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.23 おばけになった：図鑑のマス（`possessed_cell`・1 コマ・18×10・前の絵あり：17・29）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/possessed_cell.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 18x10 pixels in one horizontal row (image 18x10), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: An 18x10 tiny zukan cell icon for 'No.23': the silhouette of the goldfish's final look, recognizable at 18x10. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/17_possessed.png`, `kingyo/firmware/art/ref_gpt/29_possessed_end.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/cell_possessed.png`, `kingyo/firmware/art/ref_game/card_possessed.png`, `kingyo/firmware/art/ref_game/death_possessed.png`. Also write a 4x enlarged preview `art/incoming/codex/possessed_cell_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/possessed_cell.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 18×10 ドットぴったりを 1 コマ横 1 列（画像は 18×10）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：18×10 の図鑑のマス（No.23）：金魚の最後の姿の形。18×10 で見分けられるように。前に描いた絵：`kingyo/firmware/art/ref_gpt/17_possessed.png`, `kingyo/firmware/art/ref_gpt/29_possessed_end.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/cell_possessed.png`, `kingyo/firmware/art/ref_game/card_possessed.png`, `kingyo/firmware/art/ref_game/death_possessed.png`。4 倍に大きくした確認用 `art/incoming/codex/possessed_cell_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.24 釣られた：図鑑の小さいカード（`fished_small`・1 コマ・34×28）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/fished_small.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 34x28 pixels in one horizontal row (image 34x28), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.24': the final look of the goldfish only, centered, readable at small size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/small_fished.png`, `kingyo/firmware/art/ref_game/card_fished.png`, `kingyo/firmware/art/ref_game/death_fished.png`. Also write a 4x enlarged preview `art/incoming/codex/fished_small_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/fished_small.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 34×28 ドットぴったりを 1 コマ横 1 列（画像は 34×28）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：34×28 の図鑑の小さいカード（No.24）：金魚の最後の姿だけを中央に、小さくても分かるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/small_fished.png`, `kingyo/firmware/art/ref_game/card_fished.png`, `kingyo/firmware/art/ref_game/death_fished.png`。4 倍に大きくした確認用 `art/incoming/codex/fished_small_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.24 釣られた：図鑑のマス（`fished_cell`・1 コマ・18×10）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/fished_cell.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 18x10 pixels in one horizontal row (image 18x10), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: An 18x10 tiny zukan cell icon for 'No.24': the silhouette of the goldfish's final look, recognizable at 18x10. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/cell_fished.png`, `kingyo/firmware/art/ref_game/card_fished.png`, `kingyo/firmware/art/ref_game/death_fished.png`. Also write a 4x enlarged preview `art/incoming/codex/fished_cell_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/fished_cell.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 18×10 ドットぴったりを 1 コマ横 1 列（画像は 18×10）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：18×10 の図鑑のマス（No.24）：金魚の最後の姿の形。18×10 で見分けられるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/cell_fished.png`, `kingyo/firmware/art/ref_game/card_fished.png`, `kingyo/firmware/art/ref_game/death_fished.png`。4 倍に大きくした確認用 `art/incoming/codex/fished_cell_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.25 のぼせた：図鑑の小さいカード（`boiled_small`・1 コマ・34×28）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/boiled_small.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 34x28 pixels in one horizontal row (image 34x28), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.25': the final look of the goldfish only, centered, readable at small size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/small_boiled.png`, `kingyo/firmware/art/ref_game/card_boiled.png`, `kingyo/firmware/art/ref_game/death_boiled.png`. Also write a 4x enlarged preview `art/incoming/codex/boiled_small_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/boiled_small.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 34×28 ドットぴったりを 1 コマ横 1 列（画像は 34×28）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：34×28 の図鑑の小さいカード（No.25）：金魚の最後の姿だけを中央に、小さくても分かるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/small_boiled.png`, `kingyo/firmware/art/ref_game/card_boiled.png`, `kingyo/firmware/art/ref_game/death_boiled.png`。4 倍に大きくした確認用 `art/incoming/codex/boiled_small_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.25 のぼせた：図鑑のマス（`boiled_cell`・1 コマ・18×10）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/boiled_cell.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 18x10 pixels in one horizontal row (image 18x10), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: An 18x10 tiny zukan cell icon for 'No.25': the silhouette of the goldfish's final look, recognizable at 18x10. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/cell_boiled.png`, `kingyo/firmware/art/ref_game/card_boiled.png`, `kingyo/firmware/art/ref_game/death_boiled.png`. Also write a 4x enlarged preview `art/incoming/codex/boiled_cell_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/boiled_cell.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 18×10 ドットぴったりを 1 コマ横 1 列（画像は 18×10）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：18×10 の図鑑のマス（No.25）：金魚の最後の姿の形。18×10 で見分けられるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/cell_boiled.png`, `kingyo/firmware/art/ref_game/card_boiled.png`, `kingyo/firmware/art/ref_game/death_boiled.png`。4 倍に大きくした確認用 `art/incoming/codex/boiled_cell_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.26 写真になった：図鑑の小さいカード（`photo_small`・1 コマ・34×28）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/photo_small.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 34x28 pixels in one horizontal row (image 34x28), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.26': the final look of the goldfish only, centered, readable at small size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/small_photo.png`, `kingyo/firmware/art/ref_game/card_photo.png`, `kingyo/firmware/art/ref_game/death_photo.png`. Also write a 4x enlarged preview `art/incoming/codex/photo_small_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/photo_small.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 34×28 ドットぴったりを 1 コマ横 1 列（画像は 34×28）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：34×28 の図鑑の小さいカード（No.26）：金魚の最後の姿だけを中央に、小さくても分かるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/small_photo.png`, `kingyo/firmware/art/ref_game/card_photo.png`, `kingyo/firmware/art/ref_game/death_photo.png`。4 倍に大きくした確認用 `art/incoming/codex/photo_small_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.26 写真になった：図鑑のマス（`photo_cell`・1 コマ・18×10）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/photo_cell.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 18x10 pixels in one horizontal row (image 18x10), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: An 18x10 tiny zukan cell icon for 'No.26': the silhouette of the goldfish's final look, recognizable at 18x10. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/cell_photo.png`, `kingyo/firmware/art/ref_game/card_photo.png`, `kingyo/firmware/art/ref_game/death_photo.png`. Also write a 4x enlarged preview `art/incoming/codex/photo_cell_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/photo_cell.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 18×10 ドットぴったりを 1 コマ横 1 列（画像は 18×10）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：18×10 の図鑑のマス（No.26）：金魚の最後の姿の形。18×10 で見分けられるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/cell_photo.png`, `kingyo/firmware/art/ref_game/card_photo.png`, `kingyo/firmware/art/ref_game/death_photo.png`。4 倍に大きくした確認用 `art/incoming/codex/photo_cell_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.27 ハトにされた：図鑑の小さいカード（`pigeon_small`・1 コマ・34×28・前の絵あり：08）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/pigeon_small.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 34x28 pixels in one horizontal row (image 34x28), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.27': the final look of the goldfish only, centered, readable at small size. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/08_pigeon.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/small_pigeon.png`, `kingyo/firmware/art/ref_game/card_pigeon.png`, `kingyo/firmware/art/ref_game/death_pigeon.png`. Also write a 4x enlarged preview `art/incoming/codex/pigeon_small_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/pigeon_small.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 34×28 ドットぴったりを 1 コマ横 1 列（画像は 34×28）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：34×28 の図鑑の小さいカード（No.27）：金魚の最後の姿だけを中央に、小さくても分かるように。前に描いた絵：`kingyo/firmware/art/ref_gpt/08_pigeon.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/small_pigeon.png`, `kingyo/firmware/art/ref_game/card_pigeon.png`, `kingyo/firmware/art/ref_game/death_pigeon.png`。4 倍に大きくした確認用 `art/incoming/codex/pigeon_small_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.27 ハトにされた：図鑑のマス（`pigeon_cell`・1 コマ・18×10・前の絵あり：08）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/pigeon_cell.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 18x10 pixels in one horizontal row (image 18x10), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: An 18x10 tiny zukan cell icon for 'No.27': the silhouette of the goldfish's final look, recognizable at 18x10. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/08_pigeon.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/cell_pigeon.png`, `kingyo/firmware/art/ref_game/card_pigeon.png`, `kingyo/firmware/art/ref_game/death_pigeon.png`. Also write a 4x enlarged preview `art/incoming/codex/pigeon_cell_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/pigeon_cell.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 18×10 ドットぴったりを 1 コマ横 1 列（画像は 18×10）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：18×10 の図鑑のマス（No.27）：金魚の最後の姿の形。18×10 で見分けられるように。前に描いた絵：`kingyo/firmware/art/ref_gpt/08_pigeon.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/cell_pigeon.png`, `kingyo/firmware/art/ref_game/card_pigeon.png`, `kingyo/firmware/art/ref_game/death_pigeon.png`。4 倍に大きくした確認用 `art/incoming/codex/pigeon_cell_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.28 散髪されすぎ：図鑑の小さいカード（`haircut_small`・1 コマ・34×28）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/haircut_small.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 34x28 pixels in one horizontal row (image 34x28), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.28': the final look of the goldfish only, centered, readable at small size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/small_haircut.png`, `kingyo/firmware/art/ref_game/card_haircut.png`, `kingyo/firmware/art/ref_game/death_haircut.png`. Also write a 4x enlarged preview `art/incoming/codex/haircut_small_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/haircut_small.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 34×28 ドットぴったりを 1 コマ横 1 列（画像は 34×28）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：34×28 の図鑑の小さいカード（No.28）：金魚の最後の姿だけを中央に、小さくても分かるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/small_haircut.png`, `kingyo/firmware/art/ref_game/card_haircut.png`, `kingyo/firmware/art/ref_game/death_haircut.png`。4 倍に大きくした確認用 `art/incoming/codex/haircut_small_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.28 散髪されすぎ：図鑑のマス（`haircut_cell`・1 コマ・18×10）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/haircut_cell.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 18x10 pixels in one horizontal row (image 18x10), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: An 18x10 tiny zukan cell icon for 'No.28': the silhouette of the goldfish's final look, recognizable at 18x10. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/cell_haircut.png`, `kingyo/firmware/art/ref_game/card_haircut.png`, `kingyo/firmware/art/ref_game/death_haircut.png`. Also write a 4x enlarged preview `art/incoming/codex/haircut_cell_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/haircut_cell.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 18×10 ドットぴったりを 1 コマ横 1 列（画像は 18×10）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：18×10 の図鑑のマス（No.28）：金魚の最後の姿の形。18×10 で見分けられるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/cell_haircut.png`, `kingyo/firmware/art/ref_game/card_haircut.png`, `kingyo/firmware/art/ref_game/death_haircut.png`。4 倍に大きくした確認用 `art/incoming/codex/haircut_cell_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.29 カメにつぶされた：図鑑の小さいカード（`squashed_small`・1 コマ・34×28）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/squashed_small.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 34x28 pixels in one horizontal row (image 34x28), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.29': the final look of the goldfish only, centered, readable at small size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/small_squashed.png`, `kingyo/firmware/art/ref_game/card_squashed.png`, `kingyo/firmware/art/ref_game/death_squashed.png`. Also write a 4x enlarged preview `art/incoming/codex/squashed_small_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/squashed_small.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 34×28 ドットぴったりを 1 コマ横 1 列（画像は 34×28）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：34×28 の図鑑の小さいカード（No.29）：金魚の最後の姿だけを中央に、小さくても分かるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/small_squashed.png`, `kingyo/firmware/art/ref_game/card_squashed.png`, `kingyo/firmware/art/ref_game/death_squashed.png`。4 倍に大きくした確認用 `art/incoming/codex/squashed_small_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.29 カメにつぶされた：図鑑のマス（`squashed_cell`・1 コマ・18×10）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/squashed_cell.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 18x10 pixels in one horizontal row (image 18x10), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: An 18x10 tiny zukan cell icon for 'No.29': the silhouette of the goldfish's final look, recognizable at 18x10. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/cell_squashed.png`, `kingyo/firmware/art/ref_game/card_squashed.png`, `kingyo/firmware/art/ref_game/death_squashed.png`. Also write a 4x enlarged preview `art/incoming/codex/squashed_cell_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/squashed_cell.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 18×10 ドットぴったりを 1 コマ横 1 列（画像は 18×10）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：18×10 の図鑑のマス（No.29）：金魚の最後の姿の形。18×10 で見分けられるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/cell_squashed.png`, `kingyo/firmware/art/ref_game/card_squashed.png`, `kingyo/firmware/art/ref_game/death_squashed.png`。4 倍に大きくした確認用 `art/incoming/codex/squashed_cell_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.30 まねして抜けなくなった：図鑑の小さいカード（`loach_small`・1 コマ・34×28・前の絵あり：23）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/loach_small.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 34x28 pixels in one horizontal row (image 34x28), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.30': the final look of the goldfish only, centered, readable at small size. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/23_loach.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/small_loach.png`, `kingyo/firmware/art/ref_game/card_loach.png`, `kingyo/firmware/art/ref_game/death_loach.png`. Also write a 4x enlarged preview `art/incoming/codex/loach_small_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/loach_small.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 34×28 ドットぴったりを 1 コマ横 1 列（画像は 34×28）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：34×28 の図鑑の小さいカード（No.30）：金魚の最後の姿だけを中央に、小さくても分かるように。前に描いた絵：`kingyo/firmware/art/ref_gpt/23_loach.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/small_loach.png`, `kingyo/firmware/art/ref_game/card_loach.png`, `kingyo/firmware/art/ref_game/death_loach.png`。4 倍に大きくした確認用 `art/incoming/codex/loach_small_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.30 まねして抜けなくなった：図鑑のマス（`loach_cell`・1 コマ・18×10・前の絵あり：23）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/loach_cell.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 18x10 pixels in one horizontal row (image 18x10), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: An 18x10 tiny zukan cell icon for 'No.30': the silhouette of the goldfish's final look, recognizable at 18x10. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/23_loach.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/cell_loach.png`, `kingyo/firmware/art/ref_game/card_loach.png`, `kingyo/firmware/art/ref_game/death_loach.png`. Also write a 4x enlarged preview `art/incoming/codex/loach_cell_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/loach_cell.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 18×10 ドットぴったりを 1 コマ横 1 列（画像は 18×10）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：18×10 の図鑑のマス（No.30）：金魚の最後の姿の形。18×10 で見分けられるように。前に描いた絵：`kingyo/firmware/art/ref_gpt/23_loach.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/cell_loach.png`, `kingyo/firmware/art/ref_game/card_loach.png`, `kingyo/firmware/art/ref_game/death_loach.png`。4 倍に大きくした確認用 `art/incoming/codex/loach_cell_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.31 ナマズにのまれた：図鑑の小さいカード（`catfish_small`・1 コマ・34×28・前の絵あり：12・15）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/catfish_small.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 34x28 pixels in one horizontal row (image 34x28), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.31': the final look of the goldfish only, centered, readable at small size. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/12_catfish_open.png`, `kingyo/firmware/art/ref_gpt/15_catfish.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/small_catfish.png`, `kingyo/firmware/art/ref_game/card_catfish.png`, `kingyo/firmware/art/ref_game/death_catfish.png`. Also write a 4x enlarged preview `art/incoming/codex/catfish_small_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/catfish_small.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 34×28 ドットぴったりを 1 コマ横 1 列（画像は 34×28）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：34×28 の図鑑の小さいカード（No.31）：金魚の最後の姿だけを中央に、小さくても分かるように。前に描いた絵：`kingyo/firmware/art/ref_gpt/12_catfish_open.png`, `kingyo/firmware/art/ref_gpt/15_catfish.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/small_catfish.png`, `kingyo/firmware/art/ref_game/card_catfish.png`, `kingyo/firmware/art/ref_game/death_catfish.png`。4 倍に大きくした確認用 `art/incoming/codex/catfish_small_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.31 ナマズにのまれた：図鑑のマス（`catfish_cell`・1 コマ・18×10・前の絵あり：12・15）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/catfish_cell.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 18x10 pixels in one horizontal row (image 18x10), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: An 18x10 tiny zukan cell icon for 'No.31': the silhouette of the goldfish's final look, recognizable at 18x10. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/12_catfish_open.png`, `kingyo/firmware/art/ref_gpt/15_catfish.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/cell_catfish.png`, `kingyo/firmware/art/ref_game/card_catfish.png`, `kingyo/firmware/art/ref_game/death_catfish.png`. Also write a 4x enlarged preview `art/incoming/codex/catfish_cell_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/catfish_cell.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 18×10 ドットぴったりを 1 コマ横 1 列（画像は 18×10）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：18×10 の図鑑のマス（No.31）：金魚の最後の姿の形。18×10 で見分けられるように。前に描いた絵：`kingyo/firmware/art/ref_gpt/12_catfish_open.png`, `kingyo/firmware/art/ref_gpt/15_catfish.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/cell_catfish.png`, `kingyo/firmware/art/ref_game/card_catfish.png`, `kingyo/firmware/art/ref_game/death_catfish.png`。4 倍に大きくした確認用 `art/incoming/codex/catfish_cell_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.32 エビにけられた：図鑑の小さいカード（`kicked_small`・1 コマ・34×28）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/kicked_small.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 34x28 pixels in one horizontal row (image 34x28), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.32': the final look of the goldfish only, centered, readable at small size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/small_kicked.png`, `kingyo/firmware/art/ref_game/card_kicked.png`, `kingyo/firmware/art/ref_game/death_kicked.png`. Also write a 4x enlarged preview `art/incoming/codex/kicked_small_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/kicked_small.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 34×28 ドットぴったりを 1 コマ横 1 列（画像は 34×28）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：34×28 の図鑑の小さいカード（No.32）：金魚の最後の姿だけを中央に、小さくても分かるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/small_kicked.png`, `kingyo/firmware/art/ref_game/card_kicked.png`, `kingyo/firmware/art/ref_game/death_kicked.png`。4 倍に大きくした確認用 `art/incoming/codex/kicked_small_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.32 エビにけられた：図鑑のマス（`kicked_cell`・1 コマ・18×10）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/kicked_cell.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 18x10 pixels in one horizontal row (image 18x10), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: An 18x10 tiny zukan cell icon for 'No.32': the silhouette of the goldfish's final look, recognizable at 18x10. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/cell_kicked.png`, `kingyo/firmware/art/ref_game/card_kicked.png`, `kingyo/firmware/art/ref_game/death_kicked.png`. Also write a 4x enlarged preview `art/incoming/codex/kicked_cell_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/kicked_cell.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 18×10 ドットぴったりを 1 コマ横 1 列（画像は 18×10）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：18×10 の図鑑のマス（No.32）：金魚の最後の姿の形。18×10 で見分けられるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/cell_kicked.png`, `kingyo/firmware/art/ref_game/card_kicked.png`, `kingyo/firmware/art/ref_game/death_kicked.png`。4 倍に大きくした確認用 `art/incoming/codex/kicked_cell_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.33 バグった：図鑑の小さいカード（`bug_small`・1 コマ・34×28）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/bug_small.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 34x28 pixels in one horizontal row (image 34x28), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.33': the final look of the goldfish only, centered, readable at small size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/small_bug.png`, `kingyo/firmware/art/ref_game/card_bug.png`, `kingyo/firmware/art/ref_game/death_bug.png`. Also write a 4x enlarged preview `art/incoming/codex/bug_small_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/bug_small.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 34×28 ドットぴったりを 1 コマ横 1 列（画像は 34×28）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：34×28 の図鑑の小さいカード（No.33）：金魚の最後の姿だけを中央に、小さくても分かるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/small_bug.png`, `kingyo/firmware/art/ref_game/card_bug.png`, `kingyo/firmware/art/ref_game/death_bug.png`。4 倍に大きくした確認用 `art/incoming/codex/bug_small_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.33 バグった：図鑑のマス（`bug_cell`・1 コマ・18×10）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/bug_cell.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 18x10 pixels in one horizontal row (image 18x10), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: An 18x10 tiny zukan cell icon for 'No.33': the silhouette of the goldfish's final look, recognizable at 18x10. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/cell_bug.png`, `kingyo/firmware/art/ref_game/card_bug.png`, `kingyo/firmware/art/ref_game/death_bug.png`. Also write a 4x enlarged preview `art/incoming/codex/bug_cell_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/bug_cell.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 18×10 ドットぴったりを 1 コマ横 1 列（画像は 18×10）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：18×10 の図鑑のマス（No.33）：金魚の最後の姿の形。18×10 で見分けられるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/cell_bug.png`, `kingyo/firmware/art/ref_game/card_bug.png`, `kingyo/firmware/art/ref_game/death_bug.png`。4 倍に大きくした確認用 `art/incoming/codex/bug_cell_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.34 アヒルに交代：図鑑の小さいカード（`duck_small`・1 コマ・34×28）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/duck_small.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 34x28 pixels in one horizontal row (image 34x28), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.34': the final look of the goldfish only, centered, readable at small size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/small_duck.png`, `kingyo/firmware/art/ref_game/card_duck.png`, `kingyo/firmware/art/ref_game/death_duck.png`. Also write a 4x enlarged preview `art/incoming/codex/duck_small_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/duck_small.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 34×28 ドットぴったりを 1 コマ横 1 列（画像は 34×28）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：34×28 の図鑑の小さいカード（No.34）：金魚の最後の姿だけを中央に、小さくても分かるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/small_duck.png`, `kingyo/firmware/art/ref_game/card_duck.png`, `kingyo/firmware/art/ref_game/death_duck.png`。4 倍に大きくした確認用 `art/incoming/codex/duck_small_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.34 アヒルに交代：図鑑のマス（`duck_cell`・1 コマ・18×10）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/duck_cell.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 18x10 pixels in one horizontal row (image 18x10), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: An 18x10 tiny zukan cell icon for 'No.34': the silhouette of the goldfish's final look, recognizable at 18x10. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/cell_duck.png`, `kingyo/firmware/art/ref_game/card_duck.png`, `kingyo/firmware/art/ref_game/death_duck.png`. Also write a 4x enlarged preview `art/incoming/codex/duck_cell_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/duck_cell.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 18×10 ドットぴったりを 1 コマ横 1 列（画像は 18×10）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：18×10 の図鑑のマス（No.34）：金魚の最後の姿の形。18×10 で見分けられるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/cell_duck.png`, `kingyo/firmware/art/ref_game/card_duck.png`, `kingyo/firmware/art/ref_game/death_duck.png`。4 倍に大きくした確認用 `art/incoming/codex/duck_cell_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.35 コケまみれ：図鑑の小さいカード（`moss_small`・1 コマ・34×28）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/moss_small.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 34x28 pixels in one horizontal row (image 34x28), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.35': the final look of the goldfish only, centered, readable at small size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_moss.png`. Also write a 4x enlarged preview `art/incoming/codex/moss_small_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/moss_small.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 34×28 ドットぴったりを 1 コマ横 1 列（画像は 34×28）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：34×28 の図鑑の小さいカード（No.35）：金魚の最後の姿だけを中央に、小さくても分かるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_moss.png`。4 倍に大きくした確認用 `art/incoming/codex/moss_small_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.35 コケまみれ：図鑑のマス（`moss_cell`・1 コマ・18×10）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/moss_cell.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 18x10 pixels in one horizontal row (image 18x10), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: An 18x10 tiny zukan cell icon for 'No.35': the silhouette of the goldfish's final look, recognizable at 18x10. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_moss.png`. Also write a 4x enlarged preview `art/incoming/codex/moss_cell_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/moss_cell.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 18×10 ドットぴったりを 1 コマ横 1 列（画像は 18×10）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：18×10 の図鑑のマス（No.35）：金魚の最後の姿の形。18×10 で見分けられるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_moss.png`。4 倍に大きくした確認用 `art/incoming/codex/moss_cell_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.36 緊張で石化：図鑑の小さいカード（`stone_small`・1 コマ・34×28・前の絵あり：06）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/stone_small.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 34x28 pixels in one horizontal row (image 34x28), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.36': the final look of the goldfish only, centered, readable at small size. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/06_stone.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_stone.png`. Also write a 4x enlarged preview `art/incoming/codex/stone_small_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/stone_small.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 34×28 ドットぴったりを 1 コマ横 1 列（画像は 34×28）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：34×28 の図鑑の小さいカード（No.36）：金魚の最後の姿だけを中央に、小さくても分かるように。前に描いた絵：`kingyo/firmware/art/ref_gpt/06_stone.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_stone.png`。4 倍に大きくした確認用 `art/incoming/codex/stone_small_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.36 緊張で石化：図鑑のマス（`stone_cell`・1 コマ・18×10・前の絵あり：06）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/stone_cell.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 18x10 pixels in one horizontal row (image 18x10), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: An 18x10 tiny zukan cell icon for 'No.36': the silhouette of the goldfish's final look, recognizable at 18x10. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/06_stone.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_stone.png`. Also write a 4x enlarged preview `art/incoming/codex/stone_cell_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/stone_cell.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 18×10 ドットぴったりを 1 コマ横 1 列（画像は 18×10）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：18×10 の図鑑のマス（No.36）：金魚の最後の姿の形。18×10 で見分けられるように。前に描いた絵：`kingyo/firmware/art/ref_gpt/06_stone.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_stone.png`。4 倍に大きくした確認用 `art/incoming/codex/stone_cell_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.37 分裂失敗：図鑑の小さいカード（`split_small`・1 コマ・34×28・前の絵あり：21・25）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/split_small.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 34x28 pixels in one horizontal row (image 34x28), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.37': the final look of the goldfish only, centered, readable at small size. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/21_split.png`, `kingyo/firmware/art/ref_gpt/25_split_end.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_split.png`. Also write a 4x enlarged preview `art/incoming/codex/split_small_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/split_small.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 34×28 ドットぴったりを 1 コマ横 1 列（画像は 34×28）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：34×28 の図鑑の小さいカード（No.37）：金魚の最後の姿だけを中央に、小さくても分かるように。前に描いた絵：`kingyo/firmware/art/ref_gpt/21_split.png`, `kingyo/firmware/art/ref_gpt/25_split_end.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_split.png`。4 倍に大きくした確認用 `art/incoming/codex/split_small_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.37 分裂失敗：図鑑のマス（`split_cell`・1 コマ・18×10・前の絵あり：21・25）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/split_cell.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 18x10 pixels in one horizontal row (image 18x10), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: An 18x10 tiny zukan cell icon for 'No.37': the silhouette of the goldfish's final look, recognizable at 18x10. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/21_split.png`, `kingyo/firmware/art/ref_gpt/25_split_end.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_split.png`. Also write a 4x enlarged preview `art/incoming/codex/split_cell_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/split_cell.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 18×10 ドットぴったりを 1 コマ横 1 列（画像は 18×10）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：18×10 の図鑑のマス（No.37）：金魚の最後の姿の形。18×10 で見分けられるように。前に描いた絵：`kingyo/firmware/art/ref_gpt/21_split.png`, `kingyo/firmware/art/ref_gpt/25_split_end.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_split.png`。4 倍に大きくした確認用 `art/incoming/codex/split_cell_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.38 空腹でスケルトン：図鑑の小さいカード（`skeleton_small`・1 コマ・34×28・前の絵あり：28）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/skeleton_small.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 34x28 pixels in one horizontal row (image 34x28), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.38': the final look of the goldfish only, centered, readable at small size. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/28_skeleton.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_skeleton.png`. Also write a 4x enlarged preview `art/incoming/codex/skeleton_small_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/skeleton_small.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 34×28 ドットぴったりを 1 コマ横 1 列（画像は 34×28）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：34×28 の図鑑の小さいカード（No.38）：金魚の最後の姿だけを中央に、小さくても分かるように。前に描いた絵：`kingyo/firmware/art/ref_gpt/28_skeleton.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_skeleton.png`。4 倍に大きくした確認用 `art/incoming/codex/skeleton_small_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.38 空腹でスケルトン：図鑑のマス（`skeleton_cell`・1 コマ・18×10・前の絵あり：28）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/skeleton_cell.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 18x10 pixels in one horizontal row (image 18x10), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: An 18x10 tiny zukan cell icon for 'No.38': the silhouette of the goldfish's final look, recognizable at 18x10. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/28_skeleton.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_skeleton.png`. Also write a 4x enlarged preview `art/incoming/codex/skeleton_cell_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/skeleton_cell.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 18×10 ドットぴったりを 1 コマ横 1 列（画像は 18×10）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：18×10 の図鑑のマス（No.38）：金魚の最後の姿の形。18×10 で見分けられるように。前に描いた絵：`kingyo/firmware/art/ref_gpt/28_skeleton.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_skeleton.png`。4 倍に大きくした確認用 `art/incoming/codex/skeleton_cell_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.39 食べすぎ：図鑑の小さいカード（`overeat_small`・1 コマ・34×28・前の絵あり：20・16・24）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/overeat_small.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 34x28 pixels in one horizontal row (image 34x28), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.39': the final look of the goldfish only, centered, readable at small size. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/20_overeat.png`, `kingyo/firmware/art/ref_gpt/16_overeat_puff.png`, `kingyo/firmware/art/ref_gpt/24_overeat_end.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_overeat.png`. Also write a 4x enlarged preview `art/incoming/codex/overeat_small_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/overeat_small.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 34×28 ドットぴったりを 1 コマ横 1 列（画像は 34×28）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：34×28 の図鑑の小さいカード（No.39）：金魚の最後の姿だけを中央に、小さくても分かるように。前に描いた絵：`kingyo/firmware/art/ref_gpt/20_overeat.png`, `kingyo/firmware/art/ref_gpt/16_overeat_puff.png`, `kingyo/firmware/art/ref_gpt/24_overeat_end.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_overeat.png`。4 倍に大きくした確認用 `art/incoming/codex/overeat_small_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.39 食べすぎ：図鑑のマス（`overeat_cell`・1 コマ・18×10・前の絵あり：20・16・24）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/overeat_cell.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 18x10 pixels in one horizontal row (image 18x10), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: An 18x10 tiny zukan cell icon for 'No.39': the silhouette of the goldfish's final look, recognizable at 18x10. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/20_overeat.png`, `kingyo/firmware/art/ref_gpt/16_overeat_puff.png`, `kingyo/firmware/art/ref_gpt/24_overeat_end.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_overeat.png`. Also write a 4x enlarged preview `art/incoming/codex/overeat_cell_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/overeat_cell.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 18×10 ドットぴったりを 1 コマ横 1 列（画像は 18×10）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：18×10 の図鑑のマス（No.39）：金魚の最後の姿の形。18×10 で見分けられるように。前に描いた絵：`kingyo/firmware/art/ref_gpt/20_overeat.png`, `kingyo/firmware/art/ref_gpt/16_overeat_puff.png`, `kingyo/firmware/art/ref_gpt/24_overeat_end.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_overeat.png`。4 倍に大きくした確認用 `art/incoming/codex/overeat_cell_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.40 魚人なのに溺死：図鑑の小さいカード（`fishman_small`・1 コマ・34×28・前の絵あり：18・27）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/fishman_small.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 34x28 pixels in one horizontal row (image 34x28), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.40': the final look of the goldfish only, centered, readable at small size. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/18_fishman.png`, `kingyo/firmware/art/ref_gpt/27_fishman_end.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_fishman.png`. Also write a 4x enlarged preview `art/incoming/codex/fishman_small_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/fishman_small.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 34×28 ドットぴったりを 1 コマ横 1 列（画像は 34×28）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：34×28 の図鑑の小さいカード（No.40）：金魚の最後の姿だけを中央に、小さくても分かるように。前に描いた絵：`kingyo/firmware/art/ref_gpt/18_fishman.png`, `kingyo/firmware/art/ref_gpt/27_fishman_end.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_fishman.png`。4 倍に大きくした確認用 `art/incoming/codex/fishman_small_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.40 魚人なのに溺死：図鑑のマス（`fishman_cell`・1 コマ・18×10・前の絵あり：18・27）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/fishman_cell.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 18x10 pixels in one horizontal row (image 18x10), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: An 18x10 tiny zukan cell icon for 'No.40': the silhouette of the goldfish's final look, recognizable at 18x10. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/18_fishman.png`, `kingyo/firmware/art/ref_gpt/27_fishman_end.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_fishman.png`. Also write a 4x enlarged preview `art/incoming/codex/fishman_cell_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/fishman_cell.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 18×10 ドットぴったりを 1 コマ横 1 列（画像は 18×10）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：18×10 の図鑑のマス（No.40）：金魚の最後の姿の形。18×10 で見分けられるように。前に描いた絵：`kingyo/firmware/art/ref_gpt/18_fishman.png`, `kingyo/firmware/art/ref_gpt/27_fishman_end.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_fishman.png`。4 倍に大きくした確認用 `art/incoming/codex/fishman_cell_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.41 大往生：図鑑の小さいカード（`oldage_small`・1 コマ・34×28・前の絵あり：09）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/oldage_small.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 34x28 pixels in one horizontal row (image 34x28), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.41': the final look of the goldfish only, centered, readable at small size. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/09_oldage.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_oldage.png`. Also write a 4x enlarged preview `art/incoming/codex/oldage_small_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/oldage_small.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 34×28 ドットぴったりを 1 コマ横 1 列（画像は 34×28）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：34×28 の図鑑の小さいカード（No.41）：金魚の最後の姿だけを中央に、小さくても分かるように。前に描いた絵：`kingyo/firmware/art/ref_gpt/09_oldage.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_oldage.png`。4 倍に大きくした確認用 `art/incoming/codex/oldage_small_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.41 大往生：図鑑のマス（`oldage_cell`・1 コマ・18×10・前の絵あり：09）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/oldage_cell.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 18x10 pixels in one horizontal row (image 18x10), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: An 18x10 tiny zukan cell icon for 'No.41': the silhouette of the goldfish's final look, recognizable at 18x10. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/09_oldage.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_oldage.png`. Also write a 4x enlarged preview `art/incoming/codex/oldage_cell_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/oldage_cell.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 18×10 ドットぴったりを 1 コマ横 1 列（画像は 18×10）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：18×10 の図鑑のマス（No.41）：金魚の最後の姿の形。18×10 で見分けられるように。前に描いた絵：`kingyo/firmware/art/ref_gpt/09_oldage.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_oldage.png`。4 倍に大きくした確認用 `art/incoming/codex/oldage_cell_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.42 竜になった：図鑑の小さいカード（`dragon_small`・1 コマ・34×28・前の絵あり：19・26）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/dragon_small.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 34x28 pixels in one horizontal row (image 34x28), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.42': the final look of the goldfish only, centered, readable at small size. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/19_dragon.png`, `kingyo/firmware/art/ref_gpt/26_dragon_end.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_dragon.png`. Also write a 4x enlarged preview `art/incoming/codex/dragon_small_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/dragon_small.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 34×28 ドットぴったりを 1 コマ横 1 列（画像は 34×28）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：34×28 の図鑑の小さいカード（No.42）：金魚の最後の姿だけを中央に、小さくても分かるように。前に描いた絵：`kingyo/firmware/art/ref_gpt/19_dragon.png`, `kingyo/firmware/art/ref_gpt/26_dragon_end.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_dragon.png`。4 倍に大きくした確認用 `art/incoming/codex/dragon_small_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.42 竜になった：図鑑のマス（`dragon_cell`・1 コマ・18×10・前の絵あり：19・26）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/dragon_cell.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 18x10 pixels in one horizontal row (image 18x10), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: An 18x10 tiny zukan cell icon for 'No.42': the silhouette of the goldfish's final look, recognizable at 18x10. My earlier drawing(s) of this subject: `kingyo/firmware/art/ref_gpt/19_dragon.png`, `kingyo/firmware/art/ref_gpt/26_dragon_end.png`. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_dragon.png`. Also write a 4x enlarged preview `art/incoming/codex/dragon_cell_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/dragon_cell.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 18×10 ドットぴったりを 1 コマ横 1 列（画像は 18×10）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：18×10 の図鑑のマス（No.42）：金魚の最後の姿の形。18×10 で見分けられるように。前に描いた絵：`kingyo/firmware/art/ref_gpt/19_dragon.png`, `kingyo/firmware/art/ref_gpt/26_dragon_end.png`。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_dragon.png`。4 倍に大きくした確認用 `art/incoming/codex/dragon_cell_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.43 純金になった：図鑑の小さいカード（`golden_small`・1 コマ・34×28）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/golden_small.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 34x28 pixels in one horizontal row (image 34x28), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.43': the final look of the goldfish only, centered, readable at small size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_golden.png`. Also write a 4x enlarged preview `art/incoming/codex/golden_small_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/golden_small.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 34×28 ドットぴったりを 1 コマ横 1 列（画像は 34×28）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：34×28 の図鑑の小さいカード（No.43）：金魚の最後の姿だけを中央に、小さくても分かるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_golden.png`。4 倍に大きくした確認用 `art/incoming/codex/golden_small_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.43 純金になった：図鑑のマス（`golden_cell`・1 コマ・18×10）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/golden_cell.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 18x10 pixels in one horizontal row (image 18x10), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: An 18x10 tiny zukan cell icon for 'No.43': the silhouette of the goldfish's final look, recognizable at 18x10. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_golden.png`. Also write a 4x enlarged preview `art/incoming/codex/golden_cell_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/golden_cell.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 18×10 ドットぴったりを 1 コマ横 1 列（画像は 18×10）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：18×10 の図鑑のマス（No.43）：金魚の最後の姿の形。18×10 で見分けられるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_golden.png`。4 倍に大きくした確認用 `art/incoming/codex/golden_cell_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.44 人間不信：図鑑の小さいカード（`hermit_small`・1 コマ・34×28）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/hermit_small.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 34x28 pixels in one horizontal row (image 34x28), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.44': the final look of the goldfish only, centered, readable at small size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_hermit.png`. Also write a 4x enlarged preview `art/incoming/codex/hermit_small_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/hermit_small.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 34×28 ドットぴったりを 1 コマ横 1 列（画像は 34×28）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：34×28 の図鑑の小さいカード（No.44）：金魚の最後の姿だけを中央に、小さくても分かるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_hermit.png`。4 倍に大きくした確認用 `art/incoming/codex/hermit_small_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.44 人間不信：図鑑のマス（`hermit_cell`・1 コマ・18×10）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/hermit_cell.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 18x10 pixels in one horizontal row (image 18x10), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: An 18x10 tiny zukan cell icon for 'No.44': the silhouette of the goldfish's final look, recognizable at 18x10. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_hermit.png`. Also write a 4x enlarged preview `art/incoming/codex/hermit_cell_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/hermit_cell.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 18×10 ドットぴったりを 1 コマ横 1 列（画像は 18×10）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：18×10 の図鑑のマス（No.44）：金魚の最後の姿の形。18×10 で見分けられるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_hermit.png`。4 倍に大きくした確認用 `art/incoming/codex/hermit_cell_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.45 巨大化：図鑑の小さいカード（`giant_small`・1 コマ・34×28）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/giant_small.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 34x28 pixels in one horizontal row (image 34x28), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.45': the final look of the goldfish only, centered, readable at small size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_giant.png`. Also write a 4x enlarged preview `art/incoming/codex/giant_small_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/giant_small.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 34×28 ドットぴったりを 1 コマ横 1 列（画像は 34×28）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：34×28 の図鑑の小さいカード（No.45）：金魚の最後の姿だけを中央に、小さくても分かるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_giant.png`。4 倍に大きくした確認用 `art/incoming/codex/giant_small_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.45 巨大化：図鑑のマス（`giant_cell`・1 コマ・18×10）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/giant_cell.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 18x10 pixels in one horizontal row (image 18x10), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: An 18x10 tiny zukan cell icon for 'No.45': the silhouette of the goldfish's final look, recognizable at 18x10. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_giant.png`. Also write a 4x enlarged preview `art/incoming/codex/giant_cell_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/giant_cell.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 18×10 ドットぴったりを 1 コマ横 1 列（画像は 18×10）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：18×10 の図鑑のマス（No.45）：金魚の最後の姿の形。18×10 で見分けられるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_giant.png`。4 倍に大きくした確認用 `art/incoming/codex/giant_cell_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.46 子だくさん：図鑑の小さいカード（`babies_small`・1 コマ・34×28）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/babies_small.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 34x28 pixels in one horizontal row (image 34x28), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.46': the final look of the goldfish only, centered, readable at small size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_babies.png`. Also write a 4x enlarged preview `art/incoming/codex/babies_small_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/babies_small.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 34×28 ドットぴったりを 1 コマ横 1 列（画像は 34×28）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：34×28 の図鑑の小さいカード（No.46）：金魚の最後の姿だけを中央に、小さくても分かるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_babies.png`。4 倍に大きくした確認用 `art/incoming/codex/babies_small_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.46 子だくさん：図鑑のマス（`babies_cell`・1 コマ・18×10）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/babies_cell.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 18x10 pixels in one horizontal row (image 18x10), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: An 18x10 tiny zukan cell icon for 'No.46': the silhouette of the goldfish's final look, recognizable at 18x10. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/death_babies.png`. Also write a 4x enlarged preview `art/incoming/codex/babies_cell_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/babies_cell.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 18×10 ドットぴったりを 1 コマ横 1 列（画像は 18×10）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：18×10 の図鑑のマス（No.46）：金魚の最後の姿の形。18×10 で見分けられるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/death_babies.png`。4 倍に大きくした確認用 `art/incoming/codex/babies_cell_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.47 カエルにぱくっ：図鑑の小さいカード（`frog_small`・1 コマ・34×28）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/frog_small.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 34x28 pixels in one horizontal row (image 34x28), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.47': the final look of the goldfish only, centered, readable at small size. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/small_frog.png`, `kingyo/firmware/art/ref_game/card_frog.png`, `kingyo/firmware/art/ref_game/death_frog.png`. Also write a 4x enlarged preview `art/incoming/codex/frog_small_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/frog_small.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 34×28 ドットぴったりを 1 コマ横 1 列（画像は 34×28）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：34×28 の図鑑の小さいカード（No.47）：金魚の最後の姿だけを中央に、小さくても分かるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/small_frog.png`, `kingyo/firmware/art/ref_game/card_frog.png`, `kingyo/firmware/art/ref_game/death_frog.png`。4 倍に大きくした確認用 `art/incoming/codex/frog_small_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## No.47 カエルにぱくっ：図鑑のマス（`frog_cell`・1 コマ・18×10）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/frog_cell.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 1 frame(s) of exactly 18x10 pixels in one horizontal row (image 18x10), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: An 18x10 tiny zukan cell icon for 'No.47': the silhouette of the goldfish's final look, recognizable at 18x10. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/cell_frog.png`, `kingyo/firmware/art/ref_game/card_frog.png`, `kingyo/firmware/art/ref_game/death_frog.png`. Also write a 4x enlarged preview `art/incoming/codex/frog_cell_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/frog_cell.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 18×10 ドットぴったりを 1 コマ横 1 列（画像は 18×10）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：18×10 の図鑑のマス（No.47）：金魚の最後の姿の形。18×10 で見分けられるように。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/cell_frog.png`, `kingyo/firmware/art/ref_game/card_frog.png`, `kingyo/firmware/art/ref_game/death_frog.png`。4 倍に大きくした確認用 `art/incoming/codex/frog_cell_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## タイトルロゴ（`logo`・2 コマ・140×50）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/logo.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). Size: 2 frame(s) of exactly 140x50 pixels in one horizontal row (image 280x50), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: The game title logo in Japanese pixel lettering, playful, with a small goldfish; frame 2 adds a shine sweep. Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): `kingyo/firmware/art/ref_game/logo.png`. Also write a 4x enlarged preview `art/incoming/codex/logo_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/logo.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。大きさ：1 コマ 140×50 ドットぴったりを 2 コマ横 1 列（画像は 280×50）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：日本語のドット文字のタイトルロゴ、楽しい感じ、小さな金魚つき。2 コマ目は光が横切る。今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：`kingyo/firmware/art/ref_game/logo.png`。4 倍に大きくした確認用 `art/incoming/codex/logo_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```
