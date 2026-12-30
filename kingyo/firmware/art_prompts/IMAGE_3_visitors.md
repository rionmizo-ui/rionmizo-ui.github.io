# 画像生成 AI 用のプロンプト：4. お客さん

ChatGPT・Gemini などの画像生成にそのまま貼る。**毎回、画風の参考の絵を添付する**（`art/ref_gpt/` にある。番号の一覧は `art/ref_gpt/ref_overview.png`）。添付する画風の参考：`style_ref_goldfish.png`（食べる金魚 12 コマ）。その項目に前に描いた絵（下の「前の絵」）があれば、それも 2 枚目に添付する

画像生成 AI はぴったりのドット数で出せないことが多い。出てきた絵は `kingyo/firmware/art/incoming/<日付>/` に置けば、クラウドの Claude がマス目に合わせて縮め、色をそろえてゲームに入れる。

見方：項目ごとに「英語のプロンプト」と「日本語訳」がある。**貼るのは英語のほう**（日本語訳は中身の確認用）。どれも省略なしで、そのままコピペできる。

（`python3 tools/make_art_prompts.py` で作る。手で書きかえない）

## お客さん：タニシ（`snail`・3 コマ・16×14）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 3 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 16x14 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A small pond snail: 2 frames crawling on glass, 1 frame hiding in its shell. Brown-grey shell, not orange. The goldfish faces LEFT.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：3 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 16×14 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：小さなタニシ：ガラスをはう 2 コマ、殻にかくれる 1 コマ。殻は茶灰色（オレンジはさける）。金魚は左向き。
```

## お客さん：カニ（`crab`・6 コマ・40×30）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 6 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 40x30 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A red crab (deep red, not orange): 2 frames walking sideways, 2 frames claws open/closed, 1 angry face, 1 friendly pose making a heart with its claws. The goldfish faces LEFT.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：6 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 40×30 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：赤いカニ（濃い赤、オレンジはさける）：横歩き 2、はさみ開く/閉じる 2、おこった顔 1、はさみでハートを作るなかよし 1。金魚は左向き。
```

## お客さん：エビ（`shrimp`・4 コマ・36×26）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 4 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 36x26 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A pink-and-white striped shrimp: 2 frames swimming, 1 back kick with the tail, 1 friendly pose waving its antennae. The goldfish faces LEFT.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：4 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 36×26 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：ピンクと白のしまのエビ：泳ぐ 2、尾で後ろげり 1、ひげをふるなかよし 1。金魚は左向き。
```

## お客さん：カメ（`turtle`・6 コマ・50×28・前の絵あり：11）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 6 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 50x28 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A green pond turtle: 3 frames swimming, 1 looking at the viewer, 1 blinking, 1 friendly pose with a goldfish riding on its back. The goldfish faces LEFT. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：6 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 50×28 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：緑のカメ：泳ぐ 3、こちらを見る 1、まばたき 1、背中に金魚を乗せるなかよし 1。金魚は左向き。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## お客さん：ドジョウ（`loach`・7 コマ・50×12・前の絵あり：23）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 7 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 50x12 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A brown spotted loach: 3 frames wiggling, 3 frames diving into sand, 1 face peeking out of the sand happily. The goldfish faces LEFT. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：7 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 50×12 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：茶色の点々のドジョウ：くねくね 3、砂にもぐる 3、砂から顔を出してうれしそう 1。金魚は左向き。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## お客さん：ナマズ（`catfish`・8 コマ・70×40・前の絵あり：12・15）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 8 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 70x40 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A dark blue-grey catfish with long whiskers: 3 frames swimming, 3 frames mouth opening wider and wider, 1 belly full after eating, 1 friendly pose stroking with its whiskers. The goldfish faces LEFT. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：8 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 70×40 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：長いひげの濃い青灰色のナマズ：泳ぐ 3、口がだんだん大きく開く 3、食べたあとおなかがふくれる 1、ひげでなでるなかよし 1。金魚は左向き。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## お客さん：カエル：座る（`frog_sit`・2 コマ・40×34・前の絵あり：02）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 2 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 40x34 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: A bright green frog with big round eyes and red lips, cream belly, sitting facing the viewer: 2 frames breathing. The goldfish faces LEFT. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：2 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 40×34 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：大きなまるい目と赤いくちびる、クリームのおなかの黄緑のカエルが、正面向きで座る：息をする 2 コマ。金魚は左向き。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## お客さん：カエル：泳ぐ（`frog_swim`・4 コマ・40×34・前の絵あり：01）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 4 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 40x34 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: The same frog swimming sideways facing left: legs stretch back, pull in, stretch, pull in (4 frames). The goldfish faces LEFT. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：4 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 40×34 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：同じカエルが左向きで泳ぐ：足を後ろへのばす・ちぢめる・のばす・ちぢめる（4 コマ）。金魚は左向き。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## お客さん：カエル：ジャンプ（`frog_hop`・6 コマ・40×34・前の絵あり：03）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 6 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 40x34 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: The same frog hopping on sand, side view facing left: crouch, push off, mid-air stretched, land, settle (6 frames). The goldfish faces LEFT. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：6 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 40×34 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：同じカエルが砂の上をぴょん、左向き：かがむ・けり出す・空中でのびる・着地・おちつく（6 コマ）。金魚は左向き。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## お客さん：カエル：ゲコ（`frog_croak`・4 コマ・40×34・前の絵あり：02）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 4 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 40x34 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: The same frog croaking, front view: mouth closed, half open, wide open with eyes squeezed, closing (4 frames). The goldfish faces LEFT. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：4 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 40×34 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：同じカエルが鳴く、正面：口を閉じる・半分・目をぎゅっとして大きく開ける・閉じる（4 コマ）。金魚は左向き。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## お客さん：カエル：舌（`frog_tongue`・8 コマ・80×34・前の絵あり：04）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 8 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 80x34 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: The same frog shooting its tongue to the left: mouth opens, tongue starts, extends 25%, 50%, 100% (tip slightly larger and round), retracts 50%, 25%, mouth closes (8 frames). The goldfish faces LEFT. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：8 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 80×34 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：同じカエルが左へ舌をのばす：口を開ける・舌が出る・25%・50%・100%（先は少し大きくまるい）・50% にもどる・25%・口を閉じる（8 コマ）。金魚は左向き。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## お客さん：カエル：おなかいっぱい（`frog_full`・2 コマ・40×34・前の絵あり：02）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 2 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 40x34 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: The same frog with a round full belly after eating, satisfied face, 2 frames. The goldfish faces LEFT. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：2 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 40×34 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：同じカエルが食べたあと、まるくふくれたおなかで満足そう（2 コマ）。金魚は左向き。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## お客さん：カエル：なかよし（`frog_friend`・1 コマ・40×34・前の絵あり：02）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Single image. Target in-game size 40x34 pixels; draw it on an exact pixel grid so it reduces cleanly to that size. Content: The same frog smiling with eyes closed, friendly. The goldfish faces LEFT. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。1 枚の絵。ゲームでの大きさは 40×34 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：同じカエルが目を閉じてにっこり、なかよし。金魚は左向き。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```
