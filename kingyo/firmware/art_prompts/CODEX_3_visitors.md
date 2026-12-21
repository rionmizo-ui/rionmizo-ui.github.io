# Codex 用のプロンプト：4. お客さん

Codex にそのまま渡す（`codex exec` の引数か、TODO_FOR_CODEX.md の [X#] に貼る）。Codex はプログラムで 1 ドットずつ PNG を作る。

見方：項目ごとに「英語のプロンプト」と「日本語訳」がある。**貼るのは英語のほう**（日本語訳は中身の確認用）。どれも省略なしで、そのままコピペできる。

（`python3 tools/make_art_prompts.py` で作る。手で書きかえない）

## お客さん：タニシ（`snail`・3 コマ・16×14）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/snail.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` (sections 1-2 and the section for this item) and match the existing goldfish in `kingyo/firmware/art/new/ref/adult44_idle.png` (also `_front`, `_swim`, `_open`) pixel for pixel in style. Size: 3 frame(s) of exactly 16x14 pixels in one horizontal row (image 48x14), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #f5821e, shade #dc6419, highlight #ffaf5a, belly #ffcda0, lips #e63c28 / #961e14, pupils #140f0f, whites #ffffff, outline #3c1e14. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A small pond snail: 2 frames crawling on glass, 1 frame hiding in its shell. Brown-grey shell, not orange. Goldfish faces left. Also write a 4x enlarged preview `art/incoming/codex/snail_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/snail.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md`（1・2 章と、この項目の所）を読み、`kingyo/firmware/art/new/ref/adult44_idle.png`（`_front`・`_swim`・`_open` も）の金魚と、ドット単位で同じ絵柄にする。大きさ：1 コマ 16×14 ドットぴったりを 3 コマ横 1 列（画像は 48×14）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #f5821e・かげ #dc6419・光 #ffaf5a・おなか #ffcda0・くちびる #e63c28／#961e14・黒目 #140f0f・白目 #ffffff・輪郭 #3c1e14。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：小さなタニシ：ガラスをはう 2 コマ、殻にかくれる 1 コマ。殻は茶灰色（オレンジはさける）。金魚は左向き。4 倍に大きくした確認用 `art/incoming/codex/snail_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## お客さん：カニ（`crab`・6 コマ・40×30）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/crab.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` (sections 1-2 and the section for this item) and match the existing goldfish in `kingyo/firmware/art/new/ref/adult44_idle.png` (also `_front`, `_swim`, `_open`) pixel for pixel in style. Size: 6 frame(s) of exactly 40x30 pixels in one horizontal row (image 240x30), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #f5821e, shade #dc6419, highlight #ffaf5a, belly #ffcda0, lips #e63c28 / #961e14, pupils #140f0f, whites #ffffff, outline #3c1e14. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A red crab (deep red, not orange): 2 frames walking sideways, 2 frames claws open/closed, 1 angry face, 1 friendly pose making a heart with its claws. Goldfish faces left. Also write a 4x enlarged preview `art/incoming/codex/crab_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/crab.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md`（1・2 章と、この項目の所）を読み、`kingyo/firmware/art/new/ref/adult44_idle.png`（`_front`・`_swim`・`_open` も）の金魚と、ドット単位で同じ絵柄にする。大きさ：1 コマ 40×30 ドットぴったりを 6 コマ横 1 列（画像は 240×30）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #f5821e・かげ #dc6419・光 #ffaf5a・おなか #ffcda0・くちびる #e63c28／#961e14・黒目 #140f0f・白目 #ffffff・輪郭 #3c1e14。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：赤いカニ（濃い赤、オレンジはさける）：横歩き 2、はさみ開く/閉じる 2、おこった顔 1、はさみでハートを作るなかよし 1。金魚は左向き。4 倍に大きくした確認用 `art/incoming/codex/crab_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## お客さん：エビ（`shrimp`・4 コマ・36×26）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/shrimp.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` (sections 1-2 and the section for this item) and match the existing goldfish in `kingyo/firmware/art/new/ref/adult44_idle.png` (also `_front`, `_swim`, `_open`) pixel for pixel in style. Size: 4 frame(s) of exactly 36x26 pixels in one horizontal row (image 144x26), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #f5821e, shade #dc6419, highlight #ffaf5a, belly #ffcda0, lips #e63c28 / #961e14, pupils #140f0f, whites #ffffff, outline #3c1e14. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A pink-and-white striped shrimp: 2 frames swimming, 1 back kick with the tail, 1 friendly pose waving its antennae. Goldfish faces left. Also write a 4x enlarged preview `art/incoming/codex/shrimp_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/shrimp.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md`（1・2 章と、この項目の所）を読み、`kingyo/firmware/art/new/ref/adult44_idle.png`（`_front`・`_swim`・`_open` も）の金魚と、ドット単位で同じ絵柄にする。大きさ：1 コマ 36×26 ドットぴったりを 4 コマ横 1 列（画像は 144×26）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #f5821e・かげ #dc6419・光 #ffaf5a・おなか #ffcda0・くちびる #e63c28／#961e14・黒目 #140f0f・白目 #ffffff・輪郭 #3c1e14。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：ピンクと白のしまのエビ：泳ぐ 2、尾で後ろげり 1、ひげをふるなかよし 1。金魚は左向き。4 倍に大きくした確認用 `art/incoming/codex/shrimp_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## お客さん：カメ（`turtle`・6 コマ・50×28）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/turtle.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` (sections 1-2 and the section for this item) and match the existing goldfish in `kingyo/firmware/art/new/ref/adult44_idle.png` (also `_front`, `_swim`, `_open`) pixel for pixel in style. Size: 6 frame(s) of exactly 50x28 pixels in one horizontal row (image 300x28), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #f5821e, shade #dc6419, highlight #ffaf5a, belly #ffcda0, lips #e63c28 / #961e14, pupils #140f0f, whites #ffffff, outline #3c1e14. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A green pond turtle: 3 frames swimming, 1 looking at the viewer, 1 blinking, 1 friendly pose with a goldfish riding on its back. Goldfish faces left. Also write a 4x enlarged preview `art/incoming/codex/turtle_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/turtle.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md`（1・2 章と、この項目の所）を読み、`kingyo/firmware/art/new/ref/adult44_idle.png`（`_front`・`_swim`・`_open` も）の金魚と、ドット単位で同じ絵柄にする。大きさ：1 コマ 50×28 ドットぴったりを 6 コマ横 1 列（画像は 300×28）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #f5821e・かげ #dc6419・光 #ffaf5a・おなか #ffcda0・くちびる #e63c28／#961e14・黒目 #140f0f・白目 #ffffff・輪郭 #3c1e14。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：緑のカメ：泳ぐ 3、こちらを見る 1、まばたき 1、背中に金魚を乗せるなかよし 1。金魚は左向き。4 倍に大きくした確認用 `art/incoming/codex/turtle_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## お客さん：ドジョウ（`loach`・7 コマ・50×12）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/loach.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` (sections 1-2 and the section for this item) and match the existing goldfish in `kingyo/firmware/art/new/ref/adult44_idle.png` (also `_front`, `_swim`, `_open`) pixel for pixel in style. Size: 7 frame(s) of exactly 50x12 pixels in one horizontal row (image 350x12), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #f5821e, shade #dc6419, highlight #ffaf5a, belly #ffcda0, lips #e63c28 / #961e14, pupils #140f0f, whites #ffffff, outline #3c1e14. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A brown spotted loach: 3 frames wiggling, 3 frames diving into sand, 1 face peeking out of the sand happily. Goldfish faces left. Also write a 4x enlarged preview `art/incoming/codex/loach_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/loach.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md`（1・2 章と、この項目の所）を読み、`kingyo/firmware/art/new/ref/adult44_idle.png`（`_front`・`_swim`・`_open` も）の金魚と、ドット単位で同じ絵柄にする。大きさ：1 コマ 50×12 ドットぴったりを 7 コマ横 1 列（画像は 350×12）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #f5821e・かげ #dc6419・光 #ffaf5a・おなか #ffcda0・くちびる #e63c28／#961e14・黒目 #140f0f・白目 #ffffff・輪郭 #3c1e14。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：茶色の点々のドジョウ：くねくね 3、砂にもぐる 3、砂から顔を出してうれしそう 1。金魚は左向き。4 倍に大きくした確認用 `art/incoming/codex/loach_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## お客さん：ナマズ（`catfish`・8 コマ・70×40）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/catfish.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` (sections 1-2 and the section for this item) and match the existing goldfish in `kingyo/firmware/art/new/ref/adult44_idle.png` (also `_front`, `_swim`, `_open`) pixel for pixel in style. Size: 8 frame(s) of exactly 70x40 pixels in one horizontal row (image 560x40), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #f5821e, shade #dc6419, highlight #ffaf5a, belly #ffcda0, lips #e63c28 / #961e14, pupils #140f0f, whites #ffffff, outline #3c1e14. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A dark blue-grey catfish with long whiskers: 3 frames swimming, 3 frames mouth opening wider and wider, 1 belly full after eating, 1 friendly pose stroking with its whiskers. Goldfish faces left. Also write a 4x enlarged preview `art/incoming/codex/catfish_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/catfish.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md`（1・2 章と、この項目の所）を読み、`kingyo/firmware/art/new/ref/adult44_idle.png`（`_front`・`_swim`・`_open` も）の金魚と、ドット単位で同じ絵柄にする。大きさ：1 コマ 70×40 ドットぴったりを 8 コマ横 1 列（画像は 560×40）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #f5821e・かげ #dc6419・光 #ffaf5a・おなか #ffcda0・くちびる #e63c28／#961e14・黒目 #140f0f・白目 #ffffff・輪郭 #3c1e14。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：長いひげの濃い青灰色のナマズ：泳ぐ 3、口がだんだん大きく開く 3、食べたあとおなかがふくれる 1、ひげでなでるなかよし 1。金魚は左向き。4 倍に大きくした確認用 `art/incoming/codex/catfish_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## お客さん：カエル：座る（`frog_sit`・2 コマ・40×34）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/frog_sit.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` (sections 1-2 and the section for this item) and match the existing goldfish in `kingyo/firmware/art/new/ref/adult44_idle.png` (also `_front`, `_swim`, `_open`) pixel for pixel in style. Size: 2 frame(s) of exactly 40x34 pixels in one horizontal row (image 80x34), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #f5821e, shade #dc6419, highlight #ffaf5a, belly #ffcda0, lips #e63c28 / #961e14, pupils #140f0f, whites #ffffff, outline #3c1e14. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: A bright green frog with big round eyes and red lips, cream belly, sitting facing the viewer: 2 frames breathing. Goldfish faces left. Also write a 4x enlarged preview `art/incoming/codex/frog_sit_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/frog_sit.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md`（1・2 章と、この項目の所）を読み、`kingyo/firmware/art/new/ref/adult44_idle.png`（`_front`・`_swim`・`_open` も）の金魚と、ドット単位で同じ絵柄にする。大きさ：1 コマ 40×34 ドットぴったりを 2 コマ横 1 列（画像は 80×34）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #f5821e・かげ #dc6419・光 #ffaf5a・おなか #ffcda0・くちびる #e63c28／#961e14・黒目 #140f0f・白目 #ffffff・輪郭 #3c1e14。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：大きなまるい目と赤いくちびる、クリームのおなかの黄緑のカエルが、正面向きで座る：息をする 2 コマ。金魚は左向き。4 倍に大きくした確認用 `art/incoming/codex/frog_sit_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## お客さん：カエル：泳ぐ（`frog_swim`・4 コマ・40×34）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/frog_swim.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` (sections 1-2 and the section for this item) and match the existing goldfish in `kingyo/firmware/art/new/ref/adult44_idle.png` (also `_front`, `_swim`, `_open`) pixel for pixel in style. Size: 4 frame(s) of exactly 40x34 pixels in one horizontal row (image 160x34), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #f5821e, shade #dc6419, highlight #ffaf5a, belly #ffcda0, lips #e63c28 / #961e14, pupils #140f0f, whites #ffffff, outline #3c1e14. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: The same frog swimming sideways facing left: legs stretch back, pull in, stretch, pull in (4 frames). Goldfish faces left. Also write a 4x enlarged preview `art/incoming/codex/frog_swim_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/frog_swim.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md`（1・2 章と、この項目の所）を読み、`kingyo/firmware/art/new/ref/adult44_idle.png`（`_front`・`_swim`・`_open` も）の金魚と、ドット単位で同じ絵柄にする。大きさ：1 コマ 40×34 ドットぴったりを 4 コマ横 1 列（画像は 160×34）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #f5821e・かげ #dc6419・光 #ffaf5a・おなか #ffcda0・くちびる #e63c28／#961e14・黒目 #140f0f・白目 #ffffff・輪郭 #3c1e14。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：同じカエルが左向きで泳ぐ：足を後ろへのばす・ちぢめる・のばす・ちぢめる（4 コマ）。金魚は左向き。4 倍に大きくした確認用 `art/incoming/codex/frog_swim_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## お客さん：カエル：ジャンプ（`frog_hop`・6 コマ・40×34）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/frog_hop.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` (sections 1-2 and the section for this item) and match the existing goldfish in `kingyo/firmware/art/new/ref/adult44_idle.png` (also `_front`, `_swim`, `_open`) pixel for pixel in style. Size: 6 frame(s) of exactly 40x34 pixels in one horizontal row (image 240x34), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #f5821e, shade #dc6419, highlight #ffaf5a, belly #ffcda0, lips #e63c28 / #961e14, pupils #140f0f, whites #ffffff, outline #3c1e14. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: The same frog hopping on sand, side view facing left: crouch, push off, mid-air stretched, land, settle (6 frames). Goldfish faces left. Also write a 4x enlarged preview `art/incoming/codex/frog_hop_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/frog_hop.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md`（1・2 章と、この項目の所）を読み、`kingyo/firmware/art/new/ref/adult44_idle.png`（`_front`・`_swim`・`_open` も）の金魚と、ドット単位で同じ絵柄にする。大きさ：1 コマ 40×34 ドットぴったりを 6 コマ横 1 列（画像は 240×34）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #f5821e・かげ #dc6419・光 #ffaf5a・おなか #ffcda0・くちびる #e63c28／#961e14・黒目 #140f0f・白目 #ffffff・輪郭 #3c1e14。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：同じカエルが砂の上をぴょん、左向き：かがむ・けり出す・空中でのびる・着地・おちつく（6 コマ）。金魚は左向き。4 倍に大きくした確認用 `art/incoming/codex/frog_hop_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## お客さん：カエル：ゲコ（`frog_croak`・4 コマ・40×34）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/frog_croak.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` (sections 1-2 and the section for this item) and match the existing goldfish in `kingyo/firmware/art/new/ref/adult44_idle.png` (also `_front`, `_swim`, `_open`) pixel for pixel in style. Size: 4 frame(s) of exactly 40x34 pixels in one horizontal row (image 160x34), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #f5821e, shade #dc6419, highlight #ffaf5a, belly #ffcda0, lips #e63c28 / #961e14, pupils #140f0f, whites #ffffff, outline #3c1e14. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: The same frog croaking, front view: mouth closed, half open, wide open with eyes squeezed, closing (4 frames). Goldfish faces left. Also write a 4x enlarged preview `art/incoming/codex/frog_croak_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/frog_croak.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md`（1・2 章と、この項目の所）を読み、`kingyo/firmware/art/new/ref/adult44_idle.png`（`_front`・`_swim`・`_open` も）の金魚と、ドット単位で同じ絵柄にする。大きさ：1 コマ 40×34 ドットぴったりを 4 コマ横 1 列（画像は 160×34）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #f5821e・かげ #dc6419・光 #ffaf5a・おなか #ffcda0・くちびる #e63c28／#961e14・黒目 #140f0f・白目 #ffffff・輪郭 #3c1e14。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：同じカエルが鳴く、正面：口を閉じる・半分・目をぎゅっとして大きく開ける・閉じる（4 コマ）。金魚は左向き。4 倍に大きくした確認用 `art/incoming/codex/frog_croak_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## お客さん：カエル：舌（`frog_tongue`・8 コマ・80×34）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/frog_tongue.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` (sections 1-2 and the section for this item) and match the existing goldfish in `kingyo/firmware/art/new/ref/adult44_idle.png` (also `_front`, `_swim`, `_open`) pixel for pixel in style. Size: 8 frame(s) of exactly 80x34 pixels in one horizontal row (image 640x34), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #f5821e, shade #dc6419, highlight #ffaf5a, belly #ffcda0, lips #e63c28 / #961e14, pupils #140f0f, whites #ffffff, outline #3c1e14. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: The same frog shooting its tongue to the left: mouth opens, tongue starts, extends 25%, 50%, 100% (tip slightly larger and round), retracts 50%, 25%, mouth closes (8 frames). Goldfish faces left. Also write a 4x enlarged preview `art/incoming/codex/frog_tongue_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/frog_tongue.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md`（1・2 章と、この項目の所）を読み、`kingyo/firmware/art/new/ref/adult44_idle.png`（`_front`・`_swim`・`_open` も）の金魚と、ドット単位で同じ絵柄にする。大きさ：1 コマ 80×34 ドットぴったりを 8 コマ横 1 列（画像は 640×34）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #f5821e・かげ #dc6419・光 #ffaf5a・おなか #ffcda0・くちびる #e63c28／#961e14・黒目 #140f0f・白目 #ffffff・輪郭 #3c1e14。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：同じカエルが左へ舌をのばす：口を開ける・舌が出る・25%・50%・100%（先は少し大きくまるい）・50% にもどる・25%・口を閉じる（8 コマ）。金魚は左向き。4 倍に大きくした確認用 `art/incoming/codex/frog_tongue_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## お客さん：カエル：おなかいっぱい（`frog_full`・2 コマ・40×34）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/frog_full.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` (sections 1-2 and the section for this item) and match the existing goldfish in `kingyo/firmware/art/new/ref/adult44_idle.png` (also `_front`, `_swim`, `_open`) pixel for pixel in style. Size: 2 frame(s) of exactly 40x34 pixels in one horizontal row (image 80x34), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #f5821e, shade #dc6419, highlight #ffaf5a, belly #ffcda0, lips #e63c28 / #961e14, pupils #140f0f, whites #ffffff, outline #3c1e14. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: The same frog with a round full belly after eating, satisfied face, 2 frames. Goldfish faces left. Also write a 4x enlarged preview `art/incoming/codex/frog_full_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/frog_full.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md`（1・2 章と、この項目の所）を読み、`kingyo/firmware/art/new/ref/adult44_idle.png`（`_front`・`_swim`・`_open` も）の金魚と、ドット単位で同じ絵柄にする。大きさ：1 コマ 40×34 ドットぴったりを 2 コマ横 1 列（画像は 80×34）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #f5821e・かげ #dc6419・光 #ffaf5a・おなか #ffcda0・くちびる #e63c28／#961e14・黒目 #140f0f・白目 #ffffff・輪郭 #3c1e14。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：同じカエルが食べたあと、まるくふくれたおなかで満足そう（2 コマ）。金魚は左向き。4 倍に大きくした確認用 `art/incoming/codex/frog_full_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```

## お客さん：カエル：なかよし（`frog_friend`・1 コマ・40×34）

英語のプロンプト

```text
Task: create the pixel art `kingyo/firmware/art/incoming/codex/frog_friend.png` for the kingyo goldfish game. First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` (sections 1-2 and the section for this item) and match the existing goldfish in `kingyo/firmware/art/new/ref/adult44_idle.png` (also `_front`, `_swim`, `_open`) pixel for pixel in style. Size: 1 frame(s) of exactly 40x34 pixels in one horizontal row (image 40x34), RGBA. Fully transparent background. 1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. Palette: body #f5821e, shade #dc6419, highlight #ffaf5a, belly #ffcda0, lips #e63c28 / #961e14, pupils #140f0f, whites #ffffff, outline #3c1e14. Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. Content: The same frog smiling with eyes closed, friendly. Goldfish faces left. Also write a 4x enlarged preview `art/incoming/codex/frog_friend_x4.png`. Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits.
```

日本語訳

```text
やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/frog_friend.png` を作る。最初に `git pull`。`kingyo/firmware/ART_SPEC.md`（1・2 章と、この項目の所）を読み、`kingyo/firmware/art/new/ref/adult44_idle.png`（`_front`・`_swim`・`_open` も）の金魚と、ドット単位で同じ絵柄にする。大きさ：1 コマ 40×34 ドットぴったりを 1 コマ横 1 列（画像は 40×34）、RGBA。背景は完全に透明。1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。色：体 #f5821e・かげ #dc6419・光 #ffaf5a・おなか #ffcda0・くちびる #e63c28／#961e14・黒目 #140f0f・白目 #ffffff・輪郭 #3c1e14。オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。中身：同じカエルが目を閉じてにっこり、なかよし。金魚は左向き。4 倍に大きくした確認用 `art/incoming/codex/frog_friend_x4.png` も作る。結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。
```
