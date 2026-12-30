# 画像生成 AI 用のプロンプト：5. イベントの道具

ChatGPT・Gemini などの画像生成にそのまま貼る。**毎回、画風の参考の絵を添付する**（`art/ref_gpt/` にある。番号の一覧は `art/ref_gpt/ref_overview.png`）。添付する画風の参考：`style_ref_goldfish.png`（食べる金魚 12 コマ）。その項目に前に描いた絵（下の「前の絵」）があれば、それも 2 枚目に添付する

画像生成 AI はぴったりのドット数で出せないことが多い。出てきた絵は `kingyo/firmware/art/incoming/<日付>/` に置けば、クラウドの Claude がマス目に合わせて縮め、色をそろえてゲームに入れる。

見方：項目ごとに「英語のプロンプト」と「日本語訳」がある。**貼るのは英語のほう**（日本語訳は中身の確認用）。どれも省略なしで、そのままコピペできる。

（`python3 tools/make_art_prompts.py` で作る。手で書きかえない）

## 道具：ネコ：奥の飼い猫（`house_cat`・3 コマ・60×50・前の絵あり：13）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 3 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 60x50 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A grey tabby house cat seen behind the aquarium glass: 1 sitting, 2 leaning in and staring, 3 angry with ears back. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：3 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 60×50 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：水槽のガラスの向こうの灰色しまの飼い猫：1 座る、2 身を乗り出してのぞきこむ、3 耳をふせておこる。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## 道具：ネコ：大きい手（`cat_paw`・2 コマ・40×50・前の絵あり：22）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 2 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 40x50 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A big furry grey tabby cat paw with pink pads and claws: 1 open, 2 grabbing. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：2 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 40×50 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：ピンクの肉球と爪のある、太くて大きい灰色しまの猫の手：1 開いた形、2 つかんだ形。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## 道具：掃除機のノズル（`vacuum`・1 コマ・30×40）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 30x40 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A vacuum cleaner hose and nozzle in grey-blue plastic coming down from above.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 30×40 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：上から下りてくる、灰青のプラスチックの掃除機のホースとノズル。
```

## 道具：鳥（`bird`・5 コマ・40×30・前の絵あり：10・14）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 5 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 40x30 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A white-and-grey bird: 3 frames flapping, 1 swooping, 1 carrying something in its beak. Separately one white feather (6x10), 2 frames swaying. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：5 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 40×30 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：白と灰色の鳥：羽ばたき 3、急降下 1、くちばしで何かをくわえる 1。べつに白い羽 1 枚（6×10）、ゆれる 2 コマ。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## 道具：風船のひも（`balloon_string`・1 コマ・4×24）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 4x24 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A thin curly balloon string, white.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 4×24 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：白くて細い、くるっとした風船のひも。
```

## 道具：停電：電球（`bulb`・2 コマ・10×14）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 2 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 10x14 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A light bulb: 1 lit (lemon yellow), 2 off (grey).
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：2 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 10×14 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：電球：1 点く（レモン色）、2 消える（灰色）。
```

## 道具：なぞの粒（`mystery`・2 コマ・8×8）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 2 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 8x8 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A mysterious glowing pellet, purple and cyan, 2 frames pulsing.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：2 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 8×8 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：なぞの光る粒、紫と水色、ぴかぴか 2 コマ。
```

## 道具：UFO（`ufo`・2 コマ・48×20）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 2 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 48x20 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A silver flying saucer with a glass dome and a little green alien inside, lights blinking (2 frames).
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：2 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 48×20 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：ガラスのドームに小さな緑の宇宙人が乗った銀色の空飛ぶ円盤、ライトが点滅（2 コマ）。
```

## 道具：板前の腕と手（`chef_hand`・2 コマ・30×60・前の絵あり：07）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 2 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 30x60 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A sushi chef's arm in a white sleeve coming down from the top: 1 hand holding a knife, 2 hand gripping. Hand only, no face. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：2 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 30×60 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：上から下りてくる白い袖の板前の腕：1 包丁を持つ手、2 にぎる手。手だけで顔はなし。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## 道具：隕石（`meteor`・4 コマ・20×20）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 4 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 20x20 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A rocky meteor glowing red-hot, 4 frames rotating, with a separate fire trail (20x30) and a sand crater (30x8).
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：4 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 20×20 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：赤く焼けた岩の隕石、回る 4 コマ。べつに火の尾（20×30）と砂のクレーター（30×8）。
```

## 道具：おばけ（`ghost`・3 コマ・30×30）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 3 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 30x30 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A cute white ghost with a wavy hem: 2 frames swaying, 1 angry. Separately a blue will-o'-the-wisp (6x8), 2 frames.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：3 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 30×30 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：すそが波形のかわいい白いおばけ：ゆれる 2、おこる 1。べつに青いひとだま（6×8）、2 コマ。
```

## 道具：釣り針とミミズ（`hook`・2 コマ・10×16）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 2 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 10x16 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A fishing line, a silver hook and a pink worm on it, 2 frames wiggling.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：2 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 10×16 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：釣り糸、銀の針、ピンクのミミズ。くねる 2 コマ。
```

## 道具：猛暑：太陽・温度計・氷（`heat`・4 コマ・30×30）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 4 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 30x30 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A smiling hot sun (2 frames, rays rotating), a red thermometer (8x30), and an ice cube (12x12).
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：4 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 30×30 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：にっこり笑う暑い太陽（光が回る 2 コマ）、赤い温度計（8×30）、氷（12×12）。
```

## 道具：カメラと写真（`camera`・3 コマ・30×24）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 3 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 30x24 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A small camera (2 frames: idle, flash) and a photo frame (30x24) with a goldfish picture.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：3 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 30×24 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：小さなカメラ（ふつう・フラッシュの 2 コマ）と、金魚の写真が入った額（30×24）。
```

## 道具：手品師の道具（`magic`・5 コマ・30×30・前の絵あり：08）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 5 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 30x30 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: Magician props: a black top hat, a white glove (2 frames: grab, point), a magic wand (2 frames: plain, sparkling tip). Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：5 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 30×30 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：手品師の道具：黒いシルクハット、白い手袋（つかむ・指さすの 2 コマ）、魔法の杖（ふつう・先が光るの 2 コマ）。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## 道具：ハト（飛ぶ）（`pigeon_fly`・4 コマ・30×26・前の絵あり：08）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 4 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 30x26 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A white pigeon flying, 4 frames of flapping. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：4 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 30×26 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：飛ぶ白いハト、羽ばたき 4 コマ。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## 道具：アヒルのおもちゃ（`duck_toy`・2 コマ・16×13）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 2 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 16x13 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A lemon-yellow rubber duck toy floating, 2 frames bobbing.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：2 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 16×13 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：水に浮かぶレモン色のアヒルのおもちゃ、ゆれる 2 コマ。
```

## 道具：指（はじく）（`finger`・2 コマ・14×20）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 2 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 14x20 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A human finger flicking: 1 ready, 2 flicked.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：2 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 14×20 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：はじく指：1 かまえ、2 はじいた形。
```

## 道具：網（`net`・3 コマ・30×40）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 3 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 30x40 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A fishing net with a dark wooden handle: 1 dry, 2 wet, 3 sagging with weight.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：3 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 30×40 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：暗い木の柄の網：1 かわいた網、2 ぬれた網、3 重みでたるんだ網。
```

## 道具：そうじのブラシ（`brush`・2 コマ・20×10）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 2 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 20x10 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A cleaning brush with a dark brown handle and white bristles, 2 frames scrubbing.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：2 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 20×10 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：こげ茶の柄と白い毛のそうじブラシ、こする 2 コマ。
```
