# 画像生成 AI 用のプロンプト：6. アイコン・図鑑・タイトル

ChatGPT・Gemini などの画像生成にそのまま貼る。**毎回、画風の参考の絵を添付する**（`art/ref_gpt/` にある。番号の一覧は `art/ref_gpt/ref_overview.png`）。添付する画風の参考：`style_ref_goldfish.png`（食べる金魚 12 コマ）。その項目に前に描いた絵（下の「前の絵」）があれば、それも 2 枚目に添付する

画像生成 AI はぴったりのドット数で出せないことが多い。出てきた絵は `kingyo/firmware/art/incoming/<日付>/` に置けば、クラウドの Claude がマス目に合わせて縮め、色をそろえてゲームに入れる。

見方：項目ごとに「英語のプロンプト」と「日本語訳」がある。**貼るのは英語のほう**（日本語訳は中身の確認用）。どれも省略なしで、そのままコピペできる。

（`python3 tools/make_art_prompts.py` で作る。手で書きかえない）

## アイコン：腹ぺこ（`icon_hungry`・1 コマ・12×12）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 12x12 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A tiny 12x12 pixel icon of an empty bowl. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 12×12 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：12×12 の小さなアイコン：腹ぺこ。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
```

## アイコン：満腹（`icon_full`・1 コマ・12×12）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 12x12 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A tiny 12x12 pixel icon of a full round belly. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 12×12 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：12×12 の小さなアイコン：満腹。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
```

## アイコン：したいこと（`icon_want`・1 コマ・12×12）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 12x12 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A tiny 12x12 pixel icon of a speech bubble with a heart. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 12×12 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：12×12 の小さなアイコン：したいこと。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
```

## アイコン：赤ちゃん（`icon_baby`・1 コマ・12×12）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 12x12 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A tiny 12x12 pixel icon of a tiny baby goldfish. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 12×12 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：12×12 の小さなアイコン：赤ちゃん。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
```

## アイコン：時計（`icon_clock`・1 コマ・12×12）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 12x12 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A tiny 12x12 pixel icon of a round clock. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 12×12 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：12×12 の小さなアイコン：時計。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
```

## アイコン：光（`icon_shine`・1 コマ・12×12）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 12x12 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A tiny 12x12 pixel icon of a sparkle. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 12×12 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：12×12 の小さなアイコン：光。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
```

## アイコン：ボタン（`icon_btn`・1 コマ・12×12）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 12x12 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A tiny 12x12 pixel icon of a round push button. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 12×12 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：12×12 の小さなアイコン：ボタン。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
```

## アイコン：イベント：カメラ（`icon_ev_camera`・1 コマ・12×12）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 12x12 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A tiny 12x12 pixel icon of a camera. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 12×12 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：12×12 の小さなアイコン：イベント：カメラ。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
```

## アイコン：イベント：板前（`icon_ev_chef`・1 コマ・12×12）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 12x12 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A tiny 12x12 pixel icon of a sushi chef's hand with a knife. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 12×12 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：12×12 の小さなアイコン：イベント：板前。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
```

## アイコン：イベント：おばけ（`icon_ev_ghost`・1 コマ・12×12）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 12x12 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A tiny 12x12 pixel icon of a ghost. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 12×12 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：12×12 の小さなアイコン：イベント：おばけ。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
```

## アイコン：イベント：猛暑（`icon_ev_heat`・1 コマ・12×12）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 12x12 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A tiny 12x12 pixel icon of a hot sun. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 12×12 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：12×12 の小さなアイコン：イベント：猛暑。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
```

## アイコン：イベント：釣り針（`icon_ev_hook`・1 コマ・12×12）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 12x12 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A tiny 12x12 pixel icon of a fishing hook with a worm. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 12×12 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：12×12 の小さなアイコン：イベント：釣り針。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
```

## アイコン：イベント：手品師（`icon_ev_magic`・1 コマ・12×12）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 12x12 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A tiny 12x12 pixel icon of a top hat. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 12×12 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：12×12 の小さなアイコン：イベント：手品師。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
```

## アイコン：イベント：隕石（`icon_ev_meteor`・1 コマ・12×12）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 12x12 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A tiny 12x12 pixel icon of a flaming meteor. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 12×12 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：12×12 の小さなアイコン：イベント：隕石。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
```

## アイコン：イベント：UFO（`icon_ev_ufo`・1 コマ・12×12）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 12x12 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A tiny 12x12 pixel icon of a UFO. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 12×12 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：12×12 の小さなアイコン：イベント：UFO。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
```

## アイコン：イベント：ネコ（`icon_ev_cat`・1 コマ・12×12）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 12x12 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A tiny 12x12 pixel icon of a cat face. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 12×12 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：12×12 の小さなアイコン：イベント：ネコ。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
```

## アイコン：イベント：停電（`icon_ev_blackout`・1 コマ・12×12）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 12x12 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A tiny 12x12 pixel icon of a light bulb turned off. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 12×12 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：12×12 の小さなアイコン：イベント：停電。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
```

## アイコン：イベント：なぞの粒（`icon_ev_mystery`・1 コマ・12×12）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 12x12 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A tiny 12x12 pixel icon of a glowing mystery pellet. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 12×12 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：12×12 の小さなアイコン：イベント：なぞの粒。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
```

## アイコン：しぐさ：ごつん（`icon_g_bonk`・1 コマ・12×12）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 12x12 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A tiny 12x12 pixel icon of a bump with stars. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 12×12 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：12×12 の小さなアイコン：しぐさ：ごつん。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
```

## アイコン：しぐさ：しゃっくり（`icon_g_hiccup`・1 コマ・12×12）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 12x12 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A tiny 12x12 pixel icon of a small 'hic' bubble. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 12×12 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：12×12 の小さなアイコン：しぐさ：しゃっくり。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
```

## アイコン：しぐさ：うたた寝（`icon_g_nap`・1 コマ・12×12）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 12x12 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A tiny 12x12 pixel icon of Zzz. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 12×12 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：12×12 の小さなアイコン：しぐさ：うたた寝。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
```

## アイコン：しぐさ：くしゃみ（`icon_g_sneeze`・1 コマ・12×12）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 12x12 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A tiny 12x12 pixel icon of a sneeze burst. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 12×12 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：12×12 の小さなアイコン：しぐさ：くしゃみ。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
```

## アイコン：しぐさ：しっぽ追い（`icon_g_tail`・1 コマ・12×12）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 12x12 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A tiny 12x12 pixel icon of a curled fish tail with a circular arrow. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 12×12 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：12×12 の小さなアイコン：しぐさ：しっぽ追い。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
```

## アイコン：粒：金（`icon_p_gold`・1 コマ・12×12）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 12x12 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A tiny 12x12 pixel icon of a gold pellet. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 12×12 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：12×12 の小さなアイコン：粒：金。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
```

## アイコン：粒：熱い（`icon_p_hot`・1 コマ・12×12）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 12x12 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A tiny 12x12 pixel icon of a red pellet with a flame. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 12×12 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：12×12 の小さなアイコン：粒：熱い。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
```

## アイコン：粒：冷たい（`icon_p_ice`・1 コマ・12×12）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 12x12 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A tiny 12x12 pixel icon of a snowflake pellet. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 12×12 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：12×12 の小さなアイコン：粒：冷たい。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
```

## アイコン：粒：毒（`icon_p_poison`・1 コマ・12×12）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 12x12 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A tiny 12x12 pixel icon of a purple pellet with green dots. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 12×12 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：12×12 の小さなアイコン：粒：毒。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
```

## アイコン：粒：種（`icon_p_seed`・1 コマ・12×12）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 12x12 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A tiny 12x12 pixel icon of a seed. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 12×12 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：12×12 の小さなアイコン：粒：種。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
```

## アイコン：粒：ビリビリ（`icon_p_spark`・1 コマ・12×12）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 12x12 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A tiny 12x12 pixel icon of a pellet with a lightning bolt. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 12×12 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：12×12 の小さなアイコン：粒：ビリビリ。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
```

## アイコン：芸：泡（`icon_t_bubble`・1 コマ・12×12）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 12x12 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A tiny 12x12 pixel icon of a big bubble. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 12×12 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：12×12 の小さなアイコン：芸：泡。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
```

## アイコン：芸：ジャンプ（`icon_t_jump`・1 コマ・12×12）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 12x12 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A tiny 12x12 pixel icon of a fish jumping arc. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 12×12 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：12×12 の小さなアイコン：芸：ジャンプ。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
```

## アイコン：芸：撫でる（`icon_t_pet`・1 コマ・12×12）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 12x12 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A tiny 12x12 pixel icon of a petting hand. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 12×12 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：12×12 の小さなアイコン：芸：撫でる。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
```

## アイコン：芸：ふくらむ（`icon_t_puff`・1 コマ・12×12）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 12x12 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A tiny 12x12 pixel icon of a puffed round fish. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 12×12 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：12×12 の小さなアイコン：芸：ふくらむ。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
```

## アイコン：芸：ロケット（`icon_t_rocket`・1 コマ・12×12）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 12x12 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A tiny 12x12 pixel icon of a fish pointing up with a trail. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 12×12 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：12×12 の小さなアイコン：芸：ロケット。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
```

## アイコン：芸：回転（`icon_t_spin`・1 コマ・12×12）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 12x12 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A tiny 12x12 pixel icon of a circular arrow. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 12×12 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：12×12 の小さなアイコン：芸：回転。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
```

## アイコン：お客さん：タニシ（`icon_v_snail`・1 コマ・12×12）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 12x12 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A tiny 12x12 pixel icon of a pond snail. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 12×12 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：12×12 の小さなアイコン：お客さん：タニシ。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
```

## アイコン：お客さん：カニ（`icon_v_crab`・1 コマ・12×12）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 12x12 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A tiny 12x12 pixel icon of a crab. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 12×12 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：12×12 の小さなアイコン：お客さん：カニ。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
```

## アイコン：お客さん：エビ（`icon_v_shrimp`・1 コマ・12×12）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 12x12 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A tiny 12x12 pixel icon of a shrimp. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 12×12 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：12×12 の小さなアイコン：お客さん：エビ。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
```

## アイコン：お客さん：カメ（`icon_v_turtle`・1 コマ・12×12）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 12x12 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A tiny 12x12 pixel icon of a turtle. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 12×12 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：12×12 の小さなアイコン：お客さん：カメ。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
```

## アイコン：お客さん：ドジョウ（`icon_v_loach`・1 コマ・12×12）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 12x12 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A tiny 12x12 pixel icon of a loach. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 12×12 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：12×12 の小さなアイコン：お客さん：ドジョウ。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
```

## アイコン：お客さん：ナマズ（`icon_v_catfish`・1 コマ・12×12）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 12x12 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A tiny 12x12 pixel icon of a catfish. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 12×12 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：12×12 の小さなアイコン：お客さん：ナマズ。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
```

## アイコン：お客さん：カエル（`icon_v_frog`・1 コマ・12×12）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 12x12 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A tiny 12x12 pixel icon of a frog. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 12×12 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：12×12 の小さなアイコン：お客さん：カエル。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
```

## No.1 即死：図鑑の小さいカード（`instant_small`・1 コマ・34×28）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 34x28 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.1': the final look of the goldfish only, centered, readable at small size.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 34×28 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：34×28 の図鑑の小さいカード（No.1）：金魚の最後の姿だけを中央に、小さくても分かるように。
```

## No.1 即死：図鑑のマス（`instant_cell`・1 コマ・18×10）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 18x10 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: An 18x10 tiny zukan cell icon for 'No.1': the silhouette of the goldfish's final look, recognizable at 18x10.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 18×10 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：18×10 の図鑑のマス（No.1）：金魚の最後の姿の形。18×10 で見分けられるように。
```

## No.2 毒入り：図鑑の小さいカード（`poison_small`・1 コマ・34×28）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 34x28 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.2': the final look of the goldfish only, centered, readable at small size.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 34×28 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：34×28 の図鑑の小さいカード（No.2）：金魚の最後の姿だけを中央に、小さくても分かるように。
```

## No.2 毒入り：図鑑のマス（`poison_cell`・1 コマ・18×10）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 18x10 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: An 18x10 tiny zukan cell icon for 'No.2': the silhouette of the goldfish's final look, recognizable at 18x10.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 18×10 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：18×10 の図鑑のマス（No.2）：金魚の最後の姿の形。18×10 で見分けられるように。
```

## No.3 冷凍魚：図鑑の小さいカード（`frozen_small`・1 コマ・34×28）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 34x28 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.3': the final look of the goldfish only, centered, readable at small size.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 34×28 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：34×28 の図鑑の小さいカード（No.3）：金魚の最後の姿だけを中央に、小さくても分かるように。
```

## No.3 冷凍魚：図鑑のマス（`frozen_cell`・1 コマ・18×10）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 18x10 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: An 18x10 tiny zukan cell icon for 'No.3': the silhouette of the goldfish's final look, recognizable at 18x10.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 18×10 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：18×10 の図鑑のマス（No.3）：金魚の最後の姿の形。18×10 で見分けられるように。
```

## No.4 頭に開花：図鑑の小さいカード（`flower_small`・1 コマ・34×28）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 34x28 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.4': the final look of the goldfish only, centered, readable at small size.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 34×28 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：34×28 の図鑑の小さいカード（No.4）：金魚の最後の姿だけを中央に、小さくても分かるように。
```

## No.4 頭に開花：図鑑のマス（`flower_cell`・1 コマ・18×10）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 18x10 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: An 18x10 tiny zukan cell icon for 'No.4': the silhouette of the goldfish's final look, recognizable at 18x10.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 18×10 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：18×10 の図鑑のマス（No.4）：金魚の最後の姿の形。18×10 で見分けられるように。
```

## No.5 自分もこんがり：図鑑の小さいカード（`burnt_small`・1 コマ・34×28）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 34x28 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.5': the final look of the goldfish only, centered, readable at small size.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 34×28 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：34×28 の図鑑の小さいカード（No.5）：金魚の最後の姿だけを中央に、小さくても分かるように。
```

## No.5 自分もこんがり：図鑑のマス（`burnt_cell`・1 コマ・18×10）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 18x10 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: An 18x10 tiny zukan cell icon for 'No.5': the silhouette of the goldfish's final look, recognizable at 18x10.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 18×10 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：18×10 の図鑑のマス（No.5）：金魚の最後の姿の形。18×10 で見分けられるように。
```

## No.6 感電：図鑑の小さいカード（`shock_small`・1 コマ・34×28）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 34x28 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.6': the final look of the goldfish only, centered, readable at small size.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 34×28 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：34×28 の図鑑の小さいカード（No.6）：金魚の最後の姿だけを中央に、小さくても分かるように。
```

## No.6 感電：図鑑のマス（`shock_cell`・1 コマ・18×10）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 18x10 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: An 18x10 tiny zukan cell icon for 'No.6': the silhouette of the goldfish's final look, recognizable at 18x10.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 18×10 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：18×10 の図鑑のマス（No.6）：金魚の最後の姿の形。18×10 で見分けられるように。
```

## No.7 吸い込まれた：図鑑の小さいカード（`sucked_small`・1 コマ・34×28）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 34x28 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.7': the final look of the goldfish only, centered, readable at small size.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 34×28 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：34×28 の図鑑の小さいカード（No.7）：金魚の最後の姿だけを中央に、小さくても分かるように。
```

## No.7 吸い込まれた：図鑑のマス（`sucked_cell`・1 コマ・18×10）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 18x10 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: An 18x10 tiny zukan cell icon for 'No.7': the silhouette of the goldfish's final look, recognizable at 18x10.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 18×10 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：18×10 の図鑑のマス（No.7）：金魚の最後の姿の形。18×10 で見分けられるように。
```

## No.8 磨きすぎ：図鑑の小さいカード（`overpolished_small`・1 コマ・34×28・前の絵あり：05）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 34x28 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.8': the final look of the goldfish only, centered, readable at small size. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 34×28 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：34×28 の図鑑の小さいカード（No.8）：金魚の最後の姿だけを中央に、小さくても分かるように。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## No.8 磨きすぎ：図鑑のマス（`overpolished_cell`・1 コマ・18×10・前の絵あり：05）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 18x10 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: An 18x10 tiny zukan cell icon for 'No.8': the silhouette of the goldfish's final look, recognizable at 18x10. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 18×10 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：18×10 の図鑑のマス（No.8）：金魚の最後の姿の形。18×10 で見分けられるように。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## No.9 猫の手だった：図鑑の小さいカード（`cat_small`・1 コマ・34×28・前の絵あり：22）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 34x28 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.9': the final look of the goldfish only, centered, readable at small size. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 34×28 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：34×28 の図鑑の小さいカード（No.9）：金魚の最後の姿だけを中央に、小さくても分かるように。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## No.9 猫の手だった：図鑑のマス（`cat_cell`・1 コマ・18×10・前の絵あり：22）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 18x10 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: An 18x10 tiny zukan cell icon for 'No.9': the silhouette of the goldfish's final look, recognizable at 18x10. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 18×10 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：18×10 の図鑑のマス（No.9）：金魚の最後の姿の形。18×10 で見分けられるように。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## No.10 鳥のおやつ：図鑑の小さいカード（`bird_small`・1 コマ・34×28・前の絵あり：10・14）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 34x28 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.10': the final look of the goldfish only, centered, readable at small size. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 34×28 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：34×28 の図鑑の小さいカード（No.10）：金魚の最後の姿だけを中央に、小さくても分かるように。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## No.10 鳥のおやつ：図鑑のマス（`bird_cell`・1 コマ・18×10・前の絵あり：10・14）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 18x10 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: An 18x10 tiny zukan cell icon for 'No.10': the silhouette of the goldfish's final look, recognizable at 18x10. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 18×10 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：18×10 の図鑑のマス（No.10）：金魚の最後の姿の形。18×10 で見分けられるように。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## No.11 回りすぎ：図鑑の小さいカード（`dizzy_small`・1 コマ・34×28）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 34x28 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.11': the final look of the goldfish only, centered, readable at small size.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 34×28 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：34×28 の図鑑の小さいカード（No.11）：金魚の最後の姿だけを中央に、小さくても分かるように。
```

## No.11 回りすぎ：図鑑のマス（`dizzy_cell`・1 コマ・18×10）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 18x10 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: An 18x10 tiny zukan cell icon for 'No.11': the silhouette of the goldfish's final look, recognizable at 18x10.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 18×10 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：18×10 の図鑑のマス（No.11）：金魚の最後の姿の形。18×10 で見分けられるように。
```

## No.12 泡と消えた：図鑑の小さいカード（`bubblegone_small`・1 コマ・34×28）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 34x28 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.12': the final look of the goldfish only, centered, readable at small size.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 34×28 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：34×28 の図鑑の小さいカード（No.12）：金魚の最後の姿だけを中央に、小さくても分かるように。
```

## No.12 泡と消えた：図鑑のマス（`bubblegone_cell`・1 コマ・18×10）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 18x10 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: An 18x10 tiny zukan cell icon for 'No.12': the silhouette of the goldfish's final look, recognizable at 18x10.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 18×10 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：18×10 の図鑑のマス（No.12）：金魚の最後の姿の形。18×10 で見分けられるように。
```

## No.13 浮いたまま：図鑑の小さいカード（`floataway_small`・1 コマ・34×28）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 34x28 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.13': the final look of the goldfish only, centered, readable at small size.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 34×28 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：34×28 の図鑑の小さいカード（No.13）：金魚の最後の姿だけを中央に、小さくても分かるように。
```

## No.13 浮いたまま：図鑑のマス（`floataway_cell`・1 コマ・18×10）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 18x10 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: An 18x10 tiny zukan cell icon for 'No.13': the silhouette of the goldfish's final look, recognizable at 18x10.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 18×10 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：18×10 の図鑑のマス（No.13）：金魚の最後の姿の形。18×10 で見分けられるように。
```

## No.14 すくえちゃった：図鑑の小さいカード（`netted_small`・1 コマ・34×28）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 34x28 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.14': the final look of the goldfish only, centered, readable at small size.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 34×28 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：34×28 の図鑑の小さいカード（No.14）：金魚の最後の姿だけを中央に、小さくても分かるように。
```

## No.14 すくえちゃった：図鑑のマス（`netted_cell`・1 コマ・18×10）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 18x10 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: An 18x10 tiny zukan cell icon for 'No.14': the silhouette of the goldfish's final look, recognizable at 18x10.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 18×10 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：18×10 の図鑑のマス（No.14）：金魚の最後の姿の形。18×10 で見分けられるように。
```

## No.15 ガラスに刺さった：図鑑の小さいカード（`stuck_small`・1 コマ・34×28）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 34x28 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.15': the final look of the goldfish only, centered, readable at small size.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 34×28 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：34×28 の図鑑の小さいカード（No.15）：金魚の最後の姿だけを中央に、小さくても分かるように。
```

## No.15 ガラスに刺さった：図鑑のマス（`stuck_cell`・1 コマ・18×10）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 18x10 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: An 18x10 tiny zukan cell icon for 'No.15': the silhouette of the goldfish's final look, recognizable at 18x10.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 18×10 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：18×10 の図鑑のマス（No.15）：金魚の最後の姿の形。18×10 で見分けられるように。
```

## No.16 結んじゃった：図鑑の小さいカード（`knotted_small`・1 コマ・34×28）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 34x28 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.16': the final look of the goldfish only, centered, readable at small size.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 34×28 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：34×28 の図鑑の小さいカード（No.16）：金魚の最後の姿だけを中央に、小さくても分かるように。
```

## No.16 結んじゃった：図鑑のマス（`knotted_cell`・1 コマ・18×10）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 18x10 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: An 18x10 tiny zukan cell icon for 'No.16': the silhouette of the goldfish's final look, recognizable at 18x10.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 18×10 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：18×10 の図鑑のマス（No.16）：金魚の最後の姿の形。18×10 で見分けられるように。
```

## No.17 ぺらぺら：図鑑の小さいカード（`flat_small`・1 コマ・34×28）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 34x28 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.17': the final look of the goldfish only, centered, readable at small size.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 34×28 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：34×28 の図鑑の小さいカード（No.17）：金魚の最後の姿だけを中央に、小さくても分かるように。
```

## No.17 ぺらぺら：図鑑のマス（`flat_cell`・1 コマ・18×10）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 18x10 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: An 18x10 tiny zukan cell icon for 'No.17': the silhouette of the goldfish's final look, recognizable at 18x10.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 18×10 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：18×10 の図鑑のマス（No.17）：金魚の最後の姿の形。18×10 で見分けられるように。
```

## No.18 起きなかった：図鑑の小さいカード（`nowake_small`・1 コマ・34×28）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 34x28 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.18': the final look of the goldfish only, centered, readable at small size.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 34×28 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：34×28 の図鑑の小さいカード（No.18）：金魚の最後の姿だけを中央に、小さくても分かるように。
```

## No.18 起きなかった：図鑑のマス（`nowake_cell`・1 コマ・18×10）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 18x10 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: An 18x10 tiny zukan cell icon for 'No.18': the silhouette of the goldfish's final look, recognizable at 18x10.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 18×10 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：18×10 の図鑑のマス（No.18）：金魚の最後の姿の形。18×10 で見分けられるように。
```

## No.19 飛び出した：図鑑の小さいカード（`jumpout_small`・1 コマ・34×28）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 34x28 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.19': the final look of the goldfish only, centered, readable at small size.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 34×28 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：34×28 の図鑑の小さいカード（No.19）：金魚の最後の姿だけを中央に、小さくても分かるように。
```

## No.19 飛び出した：図鑑のマス（`jumpout_cell`・1 コマ・18×10）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 18x10 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: An 18x10 tiny zukan cell icon for 'No.19': the silhouette of the goldfish's final look, recognizable at 18x10.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 18×10 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：18×10 の図鑑のマス（No.19）：金魚の最後の姿の形。18×10 で見分けられるように。
```

## No.20 宇宙人にさらわれた：図鑑の小さいカード（`abducted_small`・1 コマ・34×28）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 34x28 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.20': the final look of the goldfish only, centered, readable at small size.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 34×28 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：34×28 の図鑑の小さいカード（No.20）：金魚の最後の姿だけを中央に、小さくても分かるように。
```

## No.20 宇宙人にさらわれた：図鑑のマス（`abducted_cell`・1 コマ・18×10）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 18x10 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: An 18x10 tiny zukan cell icon for 'No.20': the silhouette of the goldfish's final look, recognizable at 18x10.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 18×10 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：18×10 の図鑑のマス（No.20）：金魚の最後の姿の形。18×10 で見分けられるように。
```

## No.21 寿司にされた：図鑑の小さいカード（`sushi_small`・1 コマ・34×28・前の絵あり：07）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 34x28 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.21': the final look of the goldfish only, centered, readable at small size. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 34×28 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：34×28 の図鑑の小さいカード（No.21）：金魚の最後の姿だけを中央に、小さくても分かるように。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## No.21 寿司にされた：図鑑のマス（`sushi_cell`・1 コマ・18×10・前の絵あり：07）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 18x10 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: An 18x10 tiny zukan cell icon for 'No.21': the silhouette of the goldfish's final look, recognizable at 18x10. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 18×10 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：18×10 の図鑑のマス（No.21）：金魚の最後の姿の形。18×10 で見分けられるように。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## No.22 隕石直撃：図鑑の小さいカード（`meteor_small`・1 コマ・34×28）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 34x28 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.22': the final look of the goldfish only, centered, readable at small size.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 34×28 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：34×28 の図鑑の小さいカード（No.22）：金魚の最後の姿だけを中央に、小さくても分かるように。
```

## No.22 隕石直撃：図鑑のマス（`meteor_cell`・1 コマ・18×10）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 18x10 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: An 18x10 tiny zukan cell icon for 'No.22': the silhouette of the goldfish's final look, recognizable at 18x10.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 18×10 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：18×10 の図鑑のマス（No.22）：金魚の最後の姿の形。18×10 で見分けられるように。
```

## No.23 おばけになった：図鑑の小さいカード（`possessed_small`・1 コマ・34×28・前の絵あり：17・29）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 34x28 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.23': the final look of the goldfish only, centered, readable at small size. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 34×28 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：34×28 の図鑑の小さいカード（No.23）：金魚の最後の姿だけを中央に、小さくても分かるように。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## No.23 おばけになった：図鑑のマス（`possessed_cell`・1 コマ・18×10・前の絵あり：17・29）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 18x10 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: An 18x10 tiny zukan cell icon for 'No.23': the silhouette of the goldfish's final look, recognizable at 18x10. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 18×10 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：18×10 の図鑑のマス（No.23）：金魚の最後の姿の形。18×10 で見分けられるように。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## No.24 釣られた：図鑑の小さいカード（`fished_small`・1 コマ・34×28）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 34x28 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.24': the final look of the goldfish only, centered, readable at small size.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 34×28 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：34×28 の図鑑の小さいカード（No.24）：金魚の最後の姿だけを中央に、小さくても分かるように。
```

## No.24 釣られた：図鑑のマス（`fished_cell`・1 コマ・18×10）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 18x10 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: An 18x10 tiny zukan cell icon for 'No.24': the silhouette of the goldfish's final look, recognizable at 18x10.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 18×10 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：18×10 の図鑑のマス（No.24）：金魚の最後の姿の形。18×10 で見分けられるように。
```

## No.25 のぼせた：図鑑の小さいカード（`boiled_small`・1 コマ・34×28）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 34x28 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.25': the final look of the goldfish only, centered, readable at small size.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 34×28 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：34×28 の図鑑の小さいカード（No.25）：金魚の最後の姿だけを中央に、小さくても分かるように。
```

## No.25 のぼせた：図鑑のマス（`boiled_cell`・1 コマ・18×10）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 18x10 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: An 18x10 tiny zukan cell icon for 'No.25': the silhouette of the goldfish's final look, recognizable at 18x10.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 18×10 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：18×10 の図鑑のマス（No.25）：金魚の最後の姿の形。18×10 で見分けられるように。
```

## No.26 写真になった：図鑑の小さいカード（`photo_small`・1 コマ・34×28）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 34x28 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.26': the final look of the goldfish only, centered, readable at small size.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 34×28 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：34×28 の図鑑の小さいカード（No.26）：金魚の最後の姿だけを中央に、小さくても分かるように。
```

## No.26 写真になった：図鑑のマス（`photo_cell`・1 コマ・18×10）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 18x10 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: An 18x10 tiny zukan cell icon for 'No.26': the silhouette of the goldfish's final look, recognizable at 18x10.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 18×10 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：18×10 の図鑑のマス（No.26）：金魚の最後の姿の形。18×10 で見分けられるように。
```

## No.27 ハトにされた：図鑑の小さいカード（`pigeon_small`・1 コマ・34×28・前の絵あり：08）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 34x28 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.27': the final look of the goldfish only, centered, readable at small size. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 34×28 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：34×28 の図鑑の小さいカード（No.27）：金魚の最後の姿だけを中央に、小さくても分かるように。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## No.27 ハトにされた：図鑑のマス（`pigeon_cell`・1 コマ・18×10・前の絵あり：08）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 18x10 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: An 18x10 tiny zukan cell icon for 'No.27': the silhouette of the goldfish's final look, recognizable at 18x10. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 18×10 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：18×10 の図鑑のマス（No.27）：金魚の最後の姿の形。18×10 で見分けられるように。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## No.28 散髪されすぎ：図鑑の小さいカード（`haircut_small`・1 コマ・34×28）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 34x28 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.28': the final look of the goldfish only, centered, readable at small size.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 34×28 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：34×28 の図鑑の小さいカード（No.28）：金魚の最後の姿だけを中央に、小さくても分かるように。
```

## No.28 散髪されすぎ：図鑑のマス（`haircut_cell`・1 コマ・18×10）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 18x10 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: An 18x10 tiny zukan cell icon for 'No.28': the silhouette of the goldfish's final look, recognizable at 18x10.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 18×10 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：18×10 の図鑑のマス（No.28）：金魚の最後の姿の形。18×10 で見分けられるように。
```

## No.29 カメにつぶされた：図鑑の小さいカード（`squashed_small`・1 コマ・34×28）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 34x28 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.29': the final look of the goldfish only, centered, readable at small size.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 34×28 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：34×28 の図鑑の小さいカード（No.29）：金魚の最後の姿だけを中央に、小さくても分かるように。
```

## No.29 カメにつぶされた：図鑑のマス（`squashed_cell`・1 コマ・18×10）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 18x10 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: An 18x10 tiny zukan cell icon for 'No.29': the silhouette of the goldfish's final look, recognizable at 18x10.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 18×10 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：18×10 の図鑑のマス（No.29）：金魚の最後の姿の形。18×10 で見分けられるように。
```

## No.30 まねして抜けなくなった：図鑑の小さいカード（`loach_small`・1 コマ・34×28・前の絵あり：23）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 34x28 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.30': the final look of the goldfish only, centered, readable at small size. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 34×28 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：34×28 の図鑑の小さいカード（No.30）：金魚の最後の姿だけを中央に、小さくても分かるように。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## No.30 まねして抜けなくなった：図鑑のマス（`loach_cell`・1 コマ・18×10・前の絵あり：23）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 18x10 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: An 18x10 tiny zukan cell icon for 'No.30': the silhouette of the goldfish's final look, recognizable at 18x10. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 18×10 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：18×10 の図鑑のマス（No.30）：金魚の最後の姿の形。18×10 で見分けられるように。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## No.31 ナマズにのまれた：図鑑の小さいカード（`catfish_small`・1 コマ・34×28・前の絵あり：12・15）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 34x28 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.31': the final look of the goldfish only, centered, readable at small size. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 34×28 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：34×28 の図鑑の小さいカード（No.31）：金魚の最後の姿だけを中央に、小さくても分かるように。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## No.31 ナマズにのまれた：図鑑のマス（`catfish_cell`・1 コマ・18×10・前の絵あり：12・15）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 18x10 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: An 18x10 tiny zukan cell icon for 'No.31': the silhouette of the goldfish's final look, recognizable at 18x10. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 18×10 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：18×10 の図鑑のマス（No.31）：金魚の最後の姿の形。18×10 で見分けられるように。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## No.32 エビにけられた：図鑑の小さいカード（`kicked_small`・1 コマ・34×28）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 34x28 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.32': the final look of the goldfish only, centered, readable at small size.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 34×28 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：34×28 の図鑑の小さいカード（No.32）：金魚の最後の姿だけを中央に、小さくても分かるように。
```

## No.32 エビにけられた：図鑑のマス（`kicked_cell`・1 コマ・18×10）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 18x10 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: An 18x10 tiny zukan cell icon for 'No.32': the silhouette of the goldfish's final look, recognizable at 18x10.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 18×10 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：18×10 の図鑑のマス（No.32）：金魚の最後の姿の形。18×10 で見分けられるように。
```

## No.33 バグった：図鑑の小さいカード（`bug_small`・1 コマ・34×28）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 34x28 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.33': the final look of the goldfish only, centered, readable at small size.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 34×28 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：34×28 の図鑑の小さいカード（No.33）：金魚の最後の姿だけを中央に、小さくても分かるように。
```

## No.33 バグった：図鑑のマス（`bug_cell`・1 コマ・18×10）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 18x10 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: An 18x10 tiny zukan cell icon for 'No.33': the silhouette of the goldfish's final look, recognizable at 18x10.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 18×10 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：18×10 の図鑑のマス（No.33）：金魚の最後の姿の形。18×10 で見分けられるように。
```

## No.34 アヒルに交代：図鑑の小さいカード（`duck_small`・1 コマ・34×28）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 34x28 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.34': the final look of the goldfish only, centered, readable at small size.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 34×28 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：34×28 の図鑑の小さいカード（No.34）：金魚の最後の姿だけを中央に、小さくても分かるように。
```

## No.34 アヒルに交代：図鑑のマス（`duck_cell`・1 コマ・18×10）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 18x10 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: An 18x10 tiny zukan cell icon for 'No.34': the silhouette of the goldfish's final look, recognizable at 18x10.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 18×10 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：18×10 の図鑑のマス（No.34）：金魚の最後の姿の形。18×10 で見分けられるように。
```

## No.35 コケまみれ：図鑑の小さいカード（`moss_small`・1 コマ・34×28）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 34x28 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.35': the final look of the goldfish only, centered, readable at small size.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 34×28 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：34×28 の図鑑の小さいカード（No.35）：金魚の最後の姿だけを中央に、小さくても分かるように。
```

## No.35 コケまみれ：図鑑のマス（`moss_cell`・1 コマ・18×10）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 18x10 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: An 18x10 tiny zukan cell icon for 'No.35': the silhouette of the goldfish's final look, recognizable at 18x10.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 18×10 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：18×10 の図鑑のマス（No.35）：金魚の最後の姿の形。18×10 で見分けられるように。
```

## No.36 緊張で石化：図鑑の小さいカード（`stone_small`・1 コマ・34×28・前の絵あり：06）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 34x28 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.36': the final look of the goldfish only, centered, readable at small size. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 34×28 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：34×28 の図鑑の小さいカード（No.36）：金魚の最後の姿だけを中央に、小さくても分かるように。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## No.36 緊張で石化：図鑑のマス（`stone_cell`・1 コマ・18×10・前の絵あり：06）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 18x10 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: An 18x10 tiny zukan cell icon for 'No.36': the silhouette of the goldfish's final look, recognizable at 18x10. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 18×10 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：18×10 の図鑑のマス（No.36）：金魚の最後の姿の形。18×10 で見分けられるように。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## No.37 分裂失敗：図鑑の小さいカード（`split_small`・1 コマ・34×28・前の絵あり：21・25）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 34x28 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.37': the final look of the goldfish only, centered, readable at small size. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 34×28 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：34×28 の図鑑の小さいカード（No.37）：金魚の最後の姿だけを中央に、小さくても分かるように。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## No.37 分裂失敗：図鑑のマス（`split_cell`・1 コマ・18×10・前の絵あり：21・25）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 18x10 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: An 18x10 tiny zukan cell icon for 'No.37': the silhouette of the goldfish's final look, recognizable at 18x10. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 18×10 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：18×10 の図鑑のマス（No.37）：金魚の最後の姿の形。18×10 で見分けられるように。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## No.38 空腹でスケルトン：図鑑の小さいカード（`skeleton_small`・1 コマ・34×28・前の絵あり：28）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 34x28 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.38': the final look of the goldfish only, centered, readable at small size. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 34×28 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：34×28 の図鑑の小さいカード（No.38）：金魚の最後の姿だけを中央に、小さくても分かるように。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## No.38 空腹でスケルトン：図鑑のマス（`skeleton_cell`・1 コマ・18×10・前の絵あり：28）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 18x10 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: An 18x10 tiny zukan cell icon for 'No.38': the silhouette of the goldfish's final look, recognizable at 18x10. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 18×10 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：18×10 の図鑑のマス（No.38）：金魚の最後の姿の形。18×10 で見分けられるように。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## No.39 食べすぎ：図鑑の小さいカード（`overeat_small`・1 コマ・34×28・前の絵あり：20・16・24）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 34x28 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.39': the final look of the goldfish only, centered, readable at small size. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 34×28 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：34×28 の図鑑の小さいカード（No.39）：金魚の最後の姿だけを中央に、小さくても分かるように。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## No.39 食べすぎ：図鑑のマス（`overeat_cell`・1 コマ・18×10・前の絵あり：20・16・24）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 18x10 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: An 18x10 tiny zukan cell icon for 'No.39': the silhouette of the goldfish's final look, recognizable at 18x10. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 18×10 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：18×10 の図鑑のマス（No.39）：金魚の最後の姿の形。18×10 で見分けられるように。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## No.40 魚人なのに溺死：図鑑の小さいカード（`fishman_small`・1 コマ・34×28・前の絵あり：18・27）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 34x28 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.40': the final look of the goldfish only, centered, readable at small size. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 34×28 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：34×28 の図鑑の小さいカード（No.40）：金魚の最後の姿だけを中央に、小さくても分かるように。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## No.40 魚人なのに溺死：図鑑のマス（`fishman_cell`・1 コマ・18×10・前の絵あり：18・27）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 18x10 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: An 18x10 tiny zukan cell icon for 'No.40': the silhouette of the goldfish's final look, recognizable at 18x10. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 18×10 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：18×10 の図鑑のマス（No.40）：金魚の最後の姿の形。18×10 で見分けられるように。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## No.41 大往生：図鑑の小さいカード（`oldage_small`・1 コマ・34×28・前の絵あり：09）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 34x28 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.41': the final look of the goldfish only, centered, readable at small size. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 34×28 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：34×28 の図鑑の小さいカード（No.41）：金魚の最後の姿だけを中央に、小さくても分かるように。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## No.41 大往生：図鑑のマス（`oldage_cell`・1 コマ・18×10・前の絵あり：09）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 18x10 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: An 18x10 tiny zukan cell icon for 'No.41': the silhouette of the goldfish's final look, recognizable at 18x10. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 18×10 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：18×10 の図鑑のマス（No.41）：金魚の最後の姿の形。18×10 で見分けられるように。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## No.42 竜になった：図鑑の小さいカード（`dragon_small`・1 コマ・34×28・前の絵あり：19・26）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 34x28 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.42': the final look of the goldfish only, centered, readable at small size. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 34×28 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：34×28 の図鑑の小さいカード（No.42）：金魚の最後の姿だけを中央に、小さくても分かるように。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## No.42 竜になった：図鑑のマス（`dragon_cell`・1 コマ・18×10・前の絵あり：19・26）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 18x10 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: An 18x10 tiny zukan cell icon for 'No.42': the silhouette of the goldfish's final look, recognizable at 18x10. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 18×10 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：18×10 の図鑑のマス（No.42）：金魚の最後の姿の形。18×10 で見分けられるように。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## No.43 純金になった：図鑑の小さいカード（`golden_small`・1 コマ・34×28）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 34x28 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.43': the final look of the goldfish only, centered, readable at small size.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 34×28 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：34×28 の図鑑の小さいカード（No.43）：金魚の最後の姿だけを中央に、小さくても分かるように。
```

## No.43 純金になった：図鑑のマス（`golden_cell`・1 コマ・18×10）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 18x10 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: An 18x10 tiny zukan cell icon for 'No.43': the silhouette of the goldfish's final look, recognizable at 18x10.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 18×10 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：18×10 の図鑑のマス（No.43）：金魚の最後の姿の形。18×10 で見分けられるように。
```

## No.44 人間不信：図鑑の小さいカード（`hermit_small`・1 コマ・34×28）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 34x28 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.44': the final look of the goldfish only, centered, readable at small size.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 34×28 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：34×28 の図鑑の小さいカード（No.44）：金魚の最後の姿だけを中央に、小さくても分かるように。
```

## No.44 人間不信：図鑑のマス（`hermit_cell`・1 コマ・18×10）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 18x10 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: An 18x10 tiny zukan cell icon for 'No.44': the silhouette of the goldfish's final look, recognizable at 18x10.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 18×10 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：18×10 の図鑑のマス（No.44）：金魚の最後の姿の形。18×10 で見分けられるように。
```

## No.45 巨大化：図鑑の小さいカード（`giant_small`・1 コマ・34×28）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 34x28 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.45': the final look of the goldfish only, centered, readable at small size.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 34×28 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：34×28 の図鑑の小さいカード（No.45）：金魚の最後の姿だけを中央に、小さくても分かるように。
```

## No.45 巨大化：図鑑のマス（`giant_cell`・1 コマ・18×10）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 18x10 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: An 18x10 tiny zukan cell icon for 'No.45': the silhouette of the goldfish's final look, recognizable at 18x10.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 18×10 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：18×10 の図鑑のマス（No.45）：金魚の最後の姿の形。18×10 で見分けられるように。
```

## No.46 子だくさん：図鑑の小さいカード（`babies_small`・1 コマ・34×28）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 34x28 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.46': the final look of the goldfish only, centered, readable at small size.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 34×28 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：34×28 の図鑑の小さいカード（No.46）：金魚の最後の姿だけを中央に、小さくても分かるように。
```

## No.46 子だくさん：図鑑のマス（`babies_cell`・1 コマ・18×10）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 18x10 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: An 18x10 tiny zukan cell icon for 'No.46': the silhouette of the goldfish's final look, recognizable at 18x10.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 18×10 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：18×10 の図鑑のマス（No.46）：金魚の最後の姿の形。18×10 で見分けられるように。
```

## No.47 カエルにぱくっ：図鑑の小さいカード（`frog_small`・1 コマ・34×28）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 34x28 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.47': the final look of the goldfish only, centered, readable at small size.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 34×28 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：34×28 の図鑑の小さいカード（No.47）：金魚の最後の姿だけを中央に、小さくても分かるように。
```

## No.47 カエルにぱくっ：図鑑のマス（`frog_cell`・1 コマ・18×10）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 18x10 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: An 18x10 tiny zukan cell icon for 'No.47': the silhouette of the goldfish's final look, recognizable at 18x10.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 18×10 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：18×10 の図鑑のマス（No.47）：金魚の最後の姿の形。18×10 で見分けられるように。
```

## タイトルロゴ（`logo`・2 コマ・140×50）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 2 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 140x50 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: The game title logo in Japanese pixel lettering, playful, with a small goldfish; frame 2 adds a shine sweep.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：2 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 140×50 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：日本語のドット文字のタイトルロゴ、楽しい感じ、小さな金魚つき。2 コマ目は光が横切る。
```
