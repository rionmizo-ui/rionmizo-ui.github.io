# 画像生成 AI 用のプロンプト：2. 金魚の基本

ChatGPT・Gemini などの画像生成にそのまま貼る。**毎回、画風の参考の絵を添付する**（`art/ref_gpt/` にある。番号の一覧は `art/ref_gpt/ref_overview.png`）。添付する画風の参考：`style_ref_goldfish.png`（食べる金魚 12 コマ）。その項目に前に描いた絵（下の「前の絵」）があれば、それも 2 枚目に添付する

画像生成 AI はぴったりのドット数で出せないことが多い。出てきた絵は `kingyo/firmware/art/incoming/<日付>/` に置けば、クラウドの Claude がマス目に合わせて縮め、色をそろえてゲームに入れる。

見方：項目ごとに「英語のプロンプト」と「日本語訳」がある。**貼るのは英語のほう**（日本語訳は中身の確認用）。どれも省略なしで、そのままコピペできる。

（`python3 tools/make_art_prompts.py` で作る。手で書きかえない）

## 泳ぐ（大人）（`adult44_swim`・4 コマ・44×40・前の絵あり：31）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 4 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 44x40 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: The goldfish swimming: frames 1-4 swing the tail left, center, right, center; fins move slightly; eyes open, calm smile. The goldfish faces LEFT. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：4 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 44×40 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：金魚が泳ぐ：1〜4 コマで尾を 左・まん中・右・まん中 とふる。ひれも少し動く。目は開いて、おだやかな笑顔。金魚は左向き。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## 向きかえ（大人）（`adult44_turn`・5 コマ・44×40・前の絵あり：31）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 5 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 44x40 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: The goldfish turning around: 1 side view facing left, 2 three-quarter view, 3 front view facing the viewer, 4 three-quarter view the other way, 5 side view facing right. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：5 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 44×40 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：金魚が向きをかえる：1 左向きの横、2 ななめ、3 こちらを向いた正面、4 反対のななめ、5 右向きの横。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## 食べる（大人）（`adult44_eat`・5 コマ・44×40・前の絵あり：30）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 5 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 44x40 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: The goldfish eating: 1 mouth wide open, 2 mouth closing on food, 3 chewing with puffed cheeks, 4 chewing again, 5 gulp with a happy face. The goldfish faces LEFT. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：5 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 44×40 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：金魚が食べる：1 口を大きく開ける、2 えさをくわえて閉じる、3 ほっぺをふくらませてもぐもぐ、4 もう一度もぐもぐ、5 ごっくんしてうれしい顔。金魚は左向き。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## 泳ぐ（若魚）（`young38_swim`・4 コマ・38×35・前の絵あり：31）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 4 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 38x35 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: The goldfish swimming: frames 1-4 swing the tail left, center, right, center; fins move slightly; eyes open, calm smile. The goldfish faces LEFT. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：4 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 38×35 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：金魚が泳ぐ：1〜4 コマで尾を 左・まん中・右・まん中 とふる。ひれも少し動く。目は開いて、おだやかな笑顔。金魚は左向き。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## 向きかえ（若魚）（`young38_turn`・5 コマ・38×35・前の絵あり：31）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 5 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 38x35 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: The goldfish turning around: 1 side view facing left, 2 three-quarter view, 3 front view facing the viewer, 4 three-quarter view the other way, 5 side view facing right. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：5 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 38×35 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：金魚が向きをかえる：1 左向きの横、2 ななめ、3 こちらを向いた正面、4 反対のななめ、5 右向きの横。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## 食べる（若魚）（`young38_eat`・5 コマ・38×35・前の絵あり：30）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 5 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 38x35 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: The goldfish eating: 1 mouth wide open, 2 mouth closing on food, 3 chewing with puffed cheeks, 4 chewing again, 5 gulp with a happy face. The goldfish faces LEFT. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：5 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 38×35 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：金魚が食べる：1 口を大きく開ける、2 えさをくわえて閉じる、3 ほっぺをふくらませてもぐもぐ、4 もう一度もぐもぐ、5 ごっくんしてうれしい顔。金魚は左向き。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## 泳ぐ（子ども）（`child32_swim`・4 コマ・32×29・前の絵あり：31）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 4 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 32x29 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: The goldfish swimming: frames 1-4 swing the tail left, center, right, center; fins move slightly; eyes open, calm smile. The goldfish faces LEFT. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：4 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 32×29 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：金魚が泳ぐ：1〜4 コマで尾を 左・まん中・右・まん中 とふる。ひれも少し動く。目は開いて、おだやかな笑顔。金魚は左向き。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## 向きかえ（子ども）（`child32_turn`・5 コマ・32×29・前の絵あり：31）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 5 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 32x29 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: The goldfish turning around: 1 side view facing left, 2 three-quarter view, 3 front view facing the viewer, 4 three-quarter view the other way, 5 side view facing right. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：5 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 32×29 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：金魚が向きをかえる：1 左向きの横、2 ななめ、3 こちらを向いた正面、4 反対のななめ、5 右向きの横。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## 食べる（子ども）（`child32_eat`・5 コマ・32×29・前の絵あり：30）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 5 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 32x29 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: The goldfish eating: 1 mouth wide open, 2 mouth closing on food, 3 chewing with puffed cheeks, 4 chewing again, 5 gulp with a happy face. The goldfish faces LEFT. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：5 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 32×29 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：金魚が食べる：1 口を大きく開ける、2 えさをくわえて閉じる、3 ほっぺをふくらませてもぐもぐ、4 もう一度もぐもぐ、5 ごっくんしてうれしい顔。金魚は左向き。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## 表情の部品（大人）（`adult44_faces`・11 コマ・44×40・前の絵あり：31）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 11 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 44x40 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: Eleven heads of the same goldfish with different eyes: normal, sparkling, surprised (wide), sleepy (half-closed), happy closed (arcs), squeezed shut, side glance, looking up, teary, spiral (dizzy), X eyes (dead). The goldfish faces LEFT. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：11 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 44×40 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：同じ金魚の顔で目だけちがう 11 コマ：ふつう、きらきら、びっくり（大きく）、ねむい（半目）、にっこり閉じ（弧）、ぎゅっとつぶる、横目、上を見る、涙目、うず巻き（目が回る）、×（死んだ）。金魚は左向き。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## 口の部品（大人）（`adult44_mouths`・6 コマ・44×40・前の絵あり：30）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 6 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 44x40 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: Six heads of the same goldfish with different mouths: normal lips, smile, big open mouth, small round 'o', wavy worried mouth, tongue out. The goldfish faces LEFT. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：6 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 44×40 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：同じ金魚で口だけちがう 6 コマ：ふつうのくちびる、にっこり、大口、小さなまるい「o」、波線のこまった口、舌をべーっ。金魚は左向き。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## しぐさ：あくび（`g_yawn`・4 コマ・44×44・前の絵あり：31）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 4 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 44x44 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: Yawning: 1 mouth starts to open with eyes closing, 2 mouth half open, 3 mouth fully and widely open with eyes squeezed shut and a tear, 4 mouth closing, sleepy eyes. The goldfish faces LEFT. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：4 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 44×44 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：あくび：1 目を閉じながら口が開きはじめる、2 口が半分、3 口を大きく全開・目はぎゅっ・涙が 1 つぶ、4 口を閉じる・ねむい目。金魚は左向き。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## しぐさ：見せびらかし（`g_show`・2 コマ・44×44・前の絵あり：32）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 2 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 44x44 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: Showing off: chest puffed out, fins spread wide, proud closed-eye smile; 2 frames of fins fluttering. The eyes must stay clean and symmetric. The goldfish faces LEFT. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：2 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 44×44 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：見せびらかし：胸をはって、ひれを大きく広げ、目を閉じて得意げに笑う。ひれがはためく 2 コマ。目はくずさず左右そろえる。金魚は左向き。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## しぐさ：ごつん（`g_bonk`・3 コマ・44×44）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 3 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 44x44 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: Bonk: 1 swimming fast, 2 head squashed against glass (flat front), 3 dazed with a bump on the head and small stars. The goldfish faces LEFT.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：3 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 44×44 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：ごつん：1 いきおいよく泳ぐ、2 ガラスに頭がぶつかってつぶれる、3 頭にたんこぶ・小さな星でくらくら。金魚は左向き。
```

## しぐさ：しゃっくり（`g_hiccup`・2 コマ・44×44）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 2 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 44x44 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: Hiccup: 1 normal with closed mouth, 2 body jolts up a little, eyes wide, cheeks puffed. The goldfish faces LEFT.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：2 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 44×44 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：しゃっくり：1 口を閉じてふつう、2 体がぴくっと上がる・目を見開く・ほっぺがぷく。金魚は左向き。
```

## しぐさ：しっぽ追い（`g_tail`・4 コマ・44×44・前の絵あり：31）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 4 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 44x44 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: Chasing its own tail: the body curls into a C shape and spins; 4 frames rotating a quarter turn each. The goldfish faces LEFT. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：4 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 44×44 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：しっぽ追い：体を C の字に丸めてくるくる。4 コマで 4 分の 1 回転ずつ。金魚は左向き。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## しぐさ：くしゃみ（`g_sneeze`・3 コマ・44×44・前の絵あり：31）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 3 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 44x44 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: Sneeze: 1 'ha...' face scrunching, nose up, 2 'ha...' more scrunched, 3 'achoo' with the body thrown backward and a splash of bubbles from the mouth. The goldfish faces LEFT. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：3 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 44×44 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：くしゃみ：1「は…」顔をくしゃっ・上を向く、2「は…」もっとくしゃっ、3「くしゅん」で体が後ろへ・口から泡がぱっ。金魚は左向き。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## しぐさ：うたた寝（`g_nap`・2 コマ・44×44・前の絵あり：31）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 2 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 44x44 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: Dozing: eyes closed, body tilted slightly down, small 'z' bubbles; 2 frames of slow breathing. The goldfish faces LEFT. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：2 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 44×44 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：うたた寝：目を閉じて少し前に傾く、小さな z の泡。ゆっくり息をする 2 コマ。金魚は左向き。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## 芸：撫でる（`t_pet`・2 コマ・44×44・前の絵あり：32）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 2 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 44x44 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: Being petted: eyes closed happily, blushing cheeks, little hearts; 2 frames swaying. The goldfish faces LEFT. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：2 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 44×44 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：撫でられる：うれしそうに目を閉じる、ほっぺ赤、小さなハート。ゆれる 2 コマ。金魚は左向き。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## 芸：ジャンプ（`t_jump`・2 コマ・44×44・前の絵あり：31）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 2 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 44x44 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: Jump: 1 leaping out of the water with the body arched back, 2 curled in the air at the top of the jump. The goldfish faces LEFT. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：2 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 44×44 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：ジャンプ：1 体をそらして水から飛び出す、2 てっぺんで空中に丸まる。金魚は左向き。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## 芸：回転（`t_spin`・4 コマ・44×44・前の絵あり：31）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 4 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 44x44 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: Spin: the goldfish seen from the side rotating; 4 frames with the body pointing left, up, right, down. The goldfish faces LEFT. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：4 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 44×44 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：回転：横から見た金魚が回る。体が 左・上・右・下 を向いた 4 コマ。金魚は左向き。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```

## 芸：泡（`t_bubble`・3 コマ・44×44）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 3 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 44x44 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: Blowing a bubble: 1 cheeks puffed, 2 lips push out a growing bubble, 3 a big round bubble floats away. The goldfish faces LEFT.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：3 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 44×44 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：泡：1 ほっぺをふくらませる、2 くちびるから泡がふくらむ、3 大きなまるい泡がはなれていく。金魚は左向き。
```

## 芸：ふくらむ（`t_puff`・3 コマ・44×44）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 3 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 44x44 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: Puffing up: the body inflates in 3 steps (110%, 125%, 140% round), fins stick out, eyes proud. The goldfish faces LEFT.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：3 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 44×44 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：ふくらむ：体が 3 段でふくらむ（110%・125%・140% のまんまる）、ひれがぴんと出る、得意げな目。金魚は左向き。
```

## 芸：ロケット（`t_rocket`・2 コマ・44×44・前の絵あり：31）

英語のプロンプト

```text
Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, and two tiny stubby orange feet under the body. Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. Every pixel is a clean square on one grid, and the pixel size is the same in every frame. No text, no numbers, no frame borders, no watermark. Fully transparent background. Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, so use orange only for the goldfish body. Props and other creatures must avoid that orange range (use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys). Sprite sheet: 2 frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. Target in-game size 44x44 pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size. Content: Rocket: body stretched straight pointing up, fins tucked, a trail of bubbles under the tail; 2 frames of the trail flickering. The goldfish faces LEFT. Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.
```

日本語訳

```text
かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、体の下に小さなずんぐりしたオレンジの足が 2 つ。色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。文字・数字・枠・すかしは入れない。背景は完全に透明。色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。スプライトシート：2 コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。ゲームでの大きさは 1 コマ 44×44 ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。中身：ロケット：体をまっすぐにして上を向く、ひれをたたむ、尾の下に泡のすじ。すじがちらちらする 2 コマ。金魚は左向き。2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。
```
