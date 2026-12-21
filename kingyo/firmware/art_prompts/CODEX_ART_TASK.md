# CODEX_ART_TASK.md — 金魚ゲームの絵を描く（Codex への指示書）

**Codex へ：このファイルを渡されたら、下の「やり方」に従ってすぐ作業を始めてください。質問で止まらず、迷った所は確信度つきで CODEX_LOG.md に書いて先へ進む。**

（このファイルは `python3 tools/make_art_prompts.py` で作る。手で書きかえない）

## やり方（毎回これを守る）

1. `git pull` する（`.git` に書けない設定なら飛ばしてよい）。作業する場所は `kingyo/firmware/`。
2. 下の「項目の一覧」を上から見て、`art/incoming/codex/<key>.png` が**まだ無い項目**を 10 個まで選ぶ（1 回の作業は 10 個まで）。
3. 1 項目ずつ、Python と Pillow で **1 ドットずつ** PNG を作る。描画のスクリプトは `art/incoming/codex/src/<key>.py` に置く（あとで直せるように）。
4. 同じ絵を 4 倍に拡大した確認用 `art/incoming/codex/<key>_x4.png` も作る（拡大は最近傍法）。
5. `python3 tools/check_codex_art.py` を実行し、エラーが出た項目は直す。
6. 4 倍の確認用を自分で開いて見る。参考の絵と見くらべて、ぎょろ目 2 つ・赤いくちびる・足・太い輪郭がそろっているか確かめる。
7. `CODEX_LOG.md` の一番上に `## [K#番号] 日時 絵 N 個の結果：…` で、描いた項目・自信のない所（確信度：高／中／低）・検査の結果を書く。
8. commit・push する（件名は `codex: K#番号 絵 …`）。PC の Claude から `codex exec` で呼ばれたとき（`.git` に書けない）は commit せずに止まる。

## 守ること

- 画風は `art/ref_gpt/style_ref_goldfish.png` に合わせる（ぎょろ目 2 つ・赤いだ円のくちびる・ピーチのおなか・小さな足 2 つ・太い暗い輪郭・頭は左）。**これがいちばん優先**。
- 色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。
- オレンジ（色相 14〜48°）は金魚の体だけに使う（ゲームがその色を金魚の 6 色にぬりかえる）。道具やほかの生き物はその範囲をさける。
- 大きさ：1 コマ W×H ドットぴったりを、コマ数ぶん横 1 列に並べる（画像の幅＝W×コマ数）。どのコマも体の中心は同じ位置。
- 背景は透明（アルファは 0 か 255 だけ。半透明なし）。**カード（`_card`）だけは不透明**で、うすい青緑の水槽の背景を描く。
- なめらか処理・ぼかし・グラデーションは使わない。
- 参考の絵は 3 種類：
  - 画風の参考 `art/ref_gpt/style_ref_goldfish.png`：見た目はこれに合わせる
  - 前の絵 `art/ref_gpt/NN_*.png`：ポーズ・動きの流れ・アイデアを残す（大きさとコマ数はこの指示書に合わせる）
  - 今のゲームの画面 `art/ref_game/*.png`：場面・大きさのつり合い・動きの流れを見るだけ。**金魚の絵柄は古い（目 1 つ）ので、まねしない**
- `ART_SPEC.md` は場面の説明として読んでよい。ただし金魚の見た目の説明は古いので、画風の参考を優先する。
- 書いてよいのは `art/incoming/codex/` の中と `CODEX_LOG.md` だけ。ほかのファイルは書きかえない。
- ESP32 への書き込み・シリアル操作はしない。PR は作らない。実名・PC のユーザー名のパスをファイルや commit に入れない。

## 項目の一覧（上から順にやる）

### 2. 金魚の基本

#### `adult44_swim` 泳ぐ（大人）

- 出力：`art/incoming/codex/adult44_swim.png`（4 コマ × 44×40 ＝ 画像 176×40・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/31_basic_moves.png`（前の絵）、`art/ref_game/fish_adult44_swim.png`（今のゲーム・見るだけ）、`art/ref_game/fish_adult44_turn.png`（今のゲーム・見るだけ）、`art/ref_game/fish_adult44_eat.png`（今のゲーム・見るだけ）
- 中身：金魚が泳ぐ：1〜4 コマで尾を 左・まん中・右・まん中 とふる。ひれも少し動く。目は開いて、おだやかな笑顔。（金魚は左向き）
- Content (EN): The goldfish swimming: frames 1-4 swing the tail left, center, right, center; fins move slightly; eyes open, calm smile.

#### `adult44_turn` 向きかえ（大人）

- 出力：`art/incoming/codex/adult44_turn.png`（5 コマ × 44×40 ＝ 画像 220×40・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/31_basic_moves.png`（前の絵）、`art/ref_game/fish_adult44_swim.png`（今のゲーム・見るだけ）、`art/ref_game/fish_adult44_turn.png`（今のゲーム・見るだけ）、`art/ref_game/fish_adult44_eat.png`（今のゲーム・見るだけ）
- 中身：金魚が向きをかえる：1 左向きの横、2 ななめ、3 こちらを向いた正面、4 反対のななめ、5 右向きの横。
- Content (EN): The goldfish turning around: 1 side view facing left, 2 three-quarter view, 3 front view facing the viewer, 4 three-quarter view the other way, 5 side view facing right.

#### `adult44_eat` 食べる（大人）

- 出力：`art/incoming/codex/adult44_eat.png`（5 コマ × 44×40 ＝ 画像 220×40・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/30_eat.png`（前の絵）、`art/ref_game/fish_adult44_swim.png`（今のゲーム・見るだけ）、`art/ref_game/fish_adult44_turn.png`（今のゲーム・見るだけ）、`art/ref_game/fish_adult44_eat.png`（今のゲーム・見るだけ）
- 中身：金魚が食べる：1 口を大きく開ける、2 えさをくわえて閉じる、3 ほっぺをふくらませてもぐもぐ、4 もう一度もぐもぐ、5 ごっくんしてうれしい顔。（金魚は左向き）
- Content (EN): The goldfish eating: 1 mouth wide open, 2 mouth closing on food, 3 chewing with puffed cheeks, 4 chewing again, 5 gulp with a happy face.

#### `young38_swim` 泳ぐ（若魚）

- 出力：`art/incoming/codex/young38_swim.png`（4 コマ × 38×35 ＝ 画像 152×35・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/31_basic_moves.png`（前の絵）、`art/ref_game/fish_young38_swim.png`（今のゲーム・見るだけ）、`art/ref_game/fish_young38_turn.png`（今のゲーム・見るだけ）
- 中身：金魚が泳ぐ：1〜4 コマで尾を 左・まん中・右・まん中 とふる。ひれも少し動く。目は開いて、おだやかな笑顔。（金魚は左向き）
- Content (EN): The goldfish swimming: frames 1-4 swing the tail left, center, right, center; fins move slightly; eyes open, calm smile.

#### `young38_turn` 向きかえ（若魚）

- 出力：`art/incoming/codex/young38_turn.png`（5 コマ × 38×35 ＝ 画像 190×35・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/31_basic_moves.png`（前の絵）、`art/ref_game/fish_young38_swim.png`（今のゲーム・見るだけ）、`art/ref_game/fish_young38_turn.png`（今のゲーム・見るだけ）
- 中身：金魚が向きをかえる：1 左向きの横、2 ななめ、3 こちらを向いた正面、4 反対のななめ、5 右向きの横。
- Content (EN): The goldfish turning around: 1 side view facing left, 2 three-quarter view, 3 front view facing the viewer, 4 three-quarter view the other way, 5 side view facing right.

#### `young38_eat` 食べる（若魚）

- 出力：`art/incoming/codex/young38_eat.png`（5 コマ × 38×35 ＝ 画像 190×35・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/30_eat.png`（前の絵）、`art/ref_game/fish_young38_swim.png`（今のゲーム・見るだけ）、`art/ref_game/fish_young38_turn.png`（今のゲーム・見るだけ）
- 中身：金魚が食べる：1 口を大きく開ける、2 えさをくわえて閉じる、3 ほっぺをふくらませてもぐもぐ、4 もう一度もぐもぐ、5 ごっくんしてうれしい顔。（金魚は左向き）
- Content (EN): The goldfish eating: 1 mouth wide open, 2 mouth closing on food, 3 chewing with puffed cheeks, 4 chewing again, 5 gulp with a happy face.

#### `child32_swim` 泳ぐ（子ども）

- 出力：`art/incoming/codex/child32_swim.png`（4 コマ × 32×29 ＝ 画像 128×29・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/31_basic_moves.png`（前の絵）、`art/ref_game/fish_child32_swim.png`（今のゲーム・見るだけ）、`art/ref_game/fish_child32_turn.png`（今のゲーム・見るだけ）
- 中身：金魚が泳ぐ：1〜4 コマで尾を 左・まん中・右・まん中 とふる。ひれも少し動く。目は開いて、おだやかな笑顔。（金魚は左向き）
- Content (EN): The goldfish swimming: frames 1-4 swing the tail left, center, right, center; fins move slightly; eyes open, calm smile.

#### `child32_turn` 向きかえ（子ども）

- 出力：`art/incoming/codex/child32_turn.png`（5 コマ × 32×29 ＝ 画像 160×29・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/31_basic_moves.png`（前の絵）、`art/ref_game/fish_child32_swim.png`（今のゲーム・見るだけ）、`art/ref_game/fish_child32_turn.png`（今のゲーム・見るだけ）
- 中身：金魚が向きをかえる：1 左向きの横、2 ななめ、3 こちらを向いた正面、4 反対のななめ、5 右向きの横。
- Content (EN): The goldfish turning around: 1 side view facing left, 2 three-quarter view, 3 front view facing the viewer, 4 three-quarter view the other way, 5 side view facing right.

#### `child32_eat` 食べる（子ども）

- 出力：`art/incoming/codex/child32_eat.png`（5 コマ × 32×29 ＝ 画像 160×29・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/30_eat.png`（前の絵）、`art/ref_game/fish_child32_swim.png`（今のゲーム・見るだけ）、`art/ref_game/fish_child32_turn.png`（今のゲーム・見るだけ）
- 中身：金魚が食べる：1 口を大きく開ける、2 えさをくわえて閉じる、3 ほっぺをふくらませてもぐもぐ、4 もう一度もぐもぐ、5 ごっくんしてうれしい顔。（金魚は左向き）
- Content (EN): The goldfish eating: 1 mouth wide open, 2 mouth closing on food, 3 chewing with puffed cheeks, 4 chewing again, 5 gulp with a happy face.

#### `adult44_faces` 表情の部品（大人）

- 出力：`art/incoming/codex/adult44_faces.png`（11 コマ × 44×40 ＝ 画像 484×40・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/31_basic_moves.png`（前の絵）、`art/ref_game/fish_adult44_swim.png`（今のゲーム・見るだけ）、`art/ref_game/fish_adult44_turn.png`（今のゲーム・見るだけ）、`art/ref_game/fish_adult44_eat.png`（今のゲーム・見るだけ）
- 中身：同じ金魚の顔で目だけちがう 11 コマ：ふつう、きらきら、びっくり（大きく）、ねむい（半目）、にっこり閉じ（弧）、ぎゅっとつぶる、横目、上を見る、涙目、うず巻き（目が回る）、×（死んだ）。（金魚は左向き）
- Content (EN): Eleven heads of the same goldfish with different eyes: normal, sparkling, surprised (wide), sleepy (half-closed), happy closed (arcs), squeezed shut, side glance, looking up, teary, spiral (dizzy), X eyes (dead).

#### `adult44_mouths` 口の部品（大人）

- 出力：`art/incoming/codex/adult44_mouths.png`（6 コマ × 44×40 ＝ 画像 264×40・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/30_eat.png`（前の絵）、`art/ref_game/fish_adult44_swim.png`（今のゲーム・見るだけ）、`art/ref_game/fish_adult44_turn.png`（今のゲーム・見るだけ）、`art/ref_game/fish_adult44_eat.png`（今のゲーム・見るだけ）
- 中身：同じ金魚で口だけちがう 6 コマ：ふつうのくちびる、にっこり、大口、小さなまるい「o」、波線のこまった口、舌をべーっ。（金魚は左向き）
- Content (EN): Six heads of the same goldfish with different mouths: normal lips, smile, big open mouth, small round 'o', wavy worried mouth, tongue out.

#### `g_yawn` しぐさ：あくび

- 出力：`art/incoming/codex/g_yawn.png`（4 コマ × 44×44 ＝ 画像 176×44・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/31_basic_moves.png`（前の絵）、`art/ref_game/fish_adult44_swim.png`（今のゲーム・見るだけ）
- 中身：あくび：1 目を閉じながら口が開きはじめる、2 口が半分、3 口を大きく全開・目はぎゅっ・涙が 1 つぶ、4 口を閉じる・ねむい目。（金魚は左向き）
- Content (EN): Yawning: 1 mouth starts to open with eyes closing, 2 mouth half open, 3 mouth fully and widely open with eyes squeezed shut and a tear, 4 mouth closing, sleepy eyes.

#### `g_show` しぐさ：見せびらかし

- 出力：`art/incoming/codex/g_show.png`（2 コマ × 44×44 ＝ 画像 88×44・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/32_gestures.png`（前の絵）、`art/ref_game/fish_adult44_swim.png`（今のゲーム・見るだけ）
- 中身：見せびらかし：胸をはって、ひれを大きく広げ、目を閉じて得意げに笑う。ひれがはためく 2 コマ。目はくずさず左右そろえる。（金魚は左向き）
- Content (EN): Showing off: chest puffed out, fins spread wide, proud closed-eye smile; 2 frames of fins fluttering. The eyes must stay clean and symmetric.

#### `g_bonk` しぐさ：ごつん

- 出力：`art/incoming/codex/g_bonk.png`（3 コマ × 44×44 ＝ 画像 132×44・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/fish_adult44_swim.png`（今のゲーム・見るだけ）
- 中身：ごつん：1 いきおいよく泳ぐ、2 ガラスに頭がぶつかってつぶれる、3 頭にたんこぶ・小さな星でくらくら。（金魚は左向き）
- Content (EN): Bonk: 1 swimming fast, 2 head squashed against glass (flat front), 3 dazed with a bump on the head and small stars.

#### `g_hiccup` しぐさ：しゃっくり

- 出力：`art/incoming/codex/g_hiccup.png`（2 コマ × 44×44 ＝ 画像 88×44・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/fish_adult44_swim.png`（今のゲーム・見るだけ）
- 中身：しゃっくり：1 口を閉じてふつう、2 体がぴくっと上がる・目を見開く・ほっぺがぷく。（金魚は左向き）
- Content (EN): Hiccup: 1 normal with closed mouth, 2 body jolts up a little, eyes wide, cheeks puffed.

#### `g_tail` しぐさ：しっぽ追い

- 出力：`art/incoming/codex/g_tail.png`（4 コマ × 44×44 ＝ 画像 176×44・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/31_basic_moves.png`（前の絵）、`art/ref_game/fish_adult44_swim.png`（今のゲーム・見るだけ）
- 中身：しっぽ追い：体を C の字に丸めてくるくる。4 コマで 4 分の 1 回転ずつ。（金魚は左向き）
- Content (EN): Chasing its own tail: the body curls into a C shape and spins; 4 frames rotating a quarter turn each.

#### `g_sneeze` しぐさ：くしゃみ

- 出力：`art/incoming/codex/g_sneeze.png`（3 コマ × 44×44 ＝ 画像 132×44・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/31_basic_moves.png`（前の絵）、`art/ref_game/fish_adult44_swim.png`（今のゲーム・見るだけ）
- 中身：くしゃみ：1「は…」顔をくしゃっ・上を向く、2「は…」もっとくしゃっ、3「くしゅん」で体が後ろへ・口から泡がぱっ。（金魚は左向き）
- Content (EN): Sneeze: 1 'ha...' face scrunching, nose up, 2 'ha...' more scrunched, 3 'achoo' with the body thrown backward and a splash of bubbles from the mouth.

#### `g_nap` しぐさ：うたた寝

- 出力：`art/incoming/codex/g_nap.png`（2 コマ × 44×44 ＝ 画像 88×44・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/31_basic_moves.png`（前の絵）、`art/ref_game/fish_adult44_swim.png`（今のゲーム・見るだけ）
- 中身：うたた寝：目を閉じて少し前に傾く、小さな z の泡。ゆっくり息をする 2 コマ。（金魚は左向き）
- Content (EN): Dozing: eyes closed, body tilted slightly down, small 'z' bubbles; 2 frames of slow breathing.

#### `t_pet` 芸：撫でる

- 出力：`art/incoming/codex/t_pet.png`（2 コマ × 44×44 ＝ 画像 88×44・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/32_gestures.png`（前の絵）、`art/ref_game/fish_adult44_swim.png`（今のゲーム・見るだけ）
- 中身：撫でられる：うれしそうに目を閉じる、ほっぺ赤、小さなハート。ゆれる 2 コマ。（金魚は左向き）
- Content (EN): Being petted: eyes closed happily, blushing cheeks, little hearts; 2 frames swaying.

#### `t_jump` 芸：ジャンプ

- 出力：`art/incoming/codex/t_jump.png`（2 コマ × 44×44 ＝ 画像 88×44・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/31_basic_moves.png`（前の絵）、`art/ref_game/fish_adult44_swim.png`（今のゲーム・見るだけ）
- 中身：ジャンプ：1 体をそらして水から飛び出す、2 てっぺんで空中に丸まる。（金魚は左向き）
- Content (EN): Jump: 1 leaping out of the water with the body arched back, 2 curled in the air at the top of the jump.

#### `t_spin` 芸：回転

- 出力：`art/incoming/codex/t_spin.png`（4 コマ × 44×44 ＝ 画像 176×44・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/31_basic_moves.png`（前の絵）、`art/ref_game/fish_adult44_swim.png`（今のゲーム・見るだけ）
- 中身：回転：横から見た金魚が回る。体が 左・上・右・下 を向いた 4 コマ。（金魚は左向き）
- Content (EN): Spin: the goldfish seen from the side rotating; 4 frames with the body pointing left, up, right, down.

#### `t_bubble` 芸：泡

- 出力：`art/incoming/codex/t_bubble.png`（3 コマ × 44×44 ＝ 画像 132×44・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/fish_adult44_swim.png`（今のゲーム・見るだけ）
- 中身：泡：1 ほっぺをふくらませる、2 くちびるから泡がふくらむ、3 大きなまるい泡がはなれていく。（金魚は左向き）
- Content (EN): Blowing a bubble: 1 cheeks puffed, 2 lips push out a growing bubble, 3 a big round bubble floats away.

#### `t_puff` 芸：ふくらむ

- 出力：`art/incoming/codex/t_puff.png`（3 コマ × 44×44 ＝ 画像 132×44・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/fish_adult44_swim.png`（今のゲーム・見るだけ）
- 中身：ふくらむ：体が 3 段でふくらむ（110%・125%・140% のまんまる）、ひれがぴんと出る、得意げな目。（金魚は左向き）
- Content (EN): Puffing up: the body inflates in 3 steps (110%, 125%, 140% round), fins stick out, eyes proud.

#### `t_rocket` 芸：ロケット

- 出力：`art/incoming/codex/t_rocket.png`（2 コマ × 44×44 ＝ 画像 88×44・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/31_basic_moves.png`（前の絵）、`art/ref_game/fish_adult44_swim.png`（今のゲーム・見るだけ）
- 中身：ロケット：体をまっすぐにして上を向く、ひれをたたむ、尾の下に泡のすじ。すじがちらちらする 2 コマ。（金魚は左向き）
- Content (EN): Rocket: body stretched straight pointing up, fins tucked, a trail of bubbles under the tail; 2 frames of the trail flickering.

### 3. 死因 47 種

#### `instant_seq` No.1 即死：変化のコマ

- 出力：`art/incoming/codex/instant_seq.png`（6 コマ × 50×46 ＝ 画像 300×46・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_instant.png`（今のゲーム・見るだけ）
- 中身：コマ：1 ふつうの金魚、2 目が点できょとん、3 30° 傾く、4 60°、5 90°、6 ひっくり返っておなかが上・目×・口が半開き。（金魚は左向き）
- Content (EN): Frames: 1 normal goldfish, 2 blank stare with dot eyes, 3 tilted 30 degrees, 4 tilted 60 degrees, 5 tilted 90 degrees, 6 upside down (belly up) with X eyes and mouth half open.

#### `instant_card` No.1 即死：カード

- 出力：`art/incoming/codex/instant_card.png`（1 コマ × 126×83 ＝ 画像 126×83・不透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_instant.png`（今のゲーム・見るだけ）、`art/ref_game/card_instant.png`（今のゲーム・見るだけ）
- 中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：水面ちかくでおなかを上にして浮く金魚、目×、口から小さな泡が 1 つ。（金魚は左向き）
- Content (EN): Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): The goldfish floating belly-up near the water surface, X eyes, one small bubble rising from its mouth.

#### `poison_seq` No.2 毒入り：変化のコマ

- 出力：`art/incoming/codex/poison_seq.png`（7 コマ × 50×46 ＝ 画像 350×46・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_poison.png`（今のゲーム・見るだけ）
- 中身：コマ：1 紫に緑の点の粒をごっくん、2 体が少し紫に、3 半分紫で緑のぶつぶつ、4 全部紫で緑のぶつぶつ、5 ぶるぶる（左へずれる）、6 ぶるぶる（右へ）、7 おなかが上・目×・舌をぺろっ。（金魚は左向き）
- Content (EN): Frames: 1 normal goldfish gulping a purple pellet with green dots, 2 body turns slightly purple, 3 half purple with green spots, 4 fully purple with green spots, 5 shivering (body offset left), 6 shivering (offset right), 7 belly up, X eyes, tongue sticking out.

#### `poison_card` No.2 毒入り：カード

- 出力：`art/incoming/codex/poison_card.png`（1 コマ × 126×83 ＝ 画像 126×83・不透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_poison.png`（今のゲーム・見るだけ）、`art/ref_game/card_poison.png`（今のゲーム・見るだけ）
- 中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：緑のぶつぶつの紫の金魚、目×で舌を出す、上に小さなドクロ。（金魚は左向き）
- Content (EN): Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A purple goldfish with green spots, X eyes and tongue out, with a small skull mark floating above it.

#### `frozen_seq` No.3 冷凍魚：変化のコマ

- 出力：`art/incoming/codex/frozen_seq.png`（6 コマ × 52×48 ＝ 画像 312×48・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_frozen.png`（今のゲーム・見るだけ）
- 中身：コマ：1 震える金魚、2 尾の先に白い霜、3 体の半分が霜、4 全身が霜（青白い）、5 まわりにうすい四角い氷、6 はっきりした四角い氷の中に凍った金魚・目×。（金魚は左向き）
- Content (EN): Frames: 1 shivering goldfish, 2 white frost on the tail tip, 3 frost covers half the body, 4 frost covers the whole body (pale blue-white), 5 a faint square ice block forms around it, 6 solid square ice block with the frozen fish inside, X eyes.

#### `frozen_card` No.3 冷凍魚：カード

- 出力：`art/incoming/codex/frozen_card.png`（1 コマ × 126×83 ＝ 画像 126×83・不透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_frozen.png`（今のゲーム・見るだけ）、`art/ref_game/card_frozen.png`（今のゲーム・見るだけ）
- 中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：四角い氷の中の青白い凍った金魚、まつげに霜。（金魚は左向き）
- Content (EN): Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A pale frozen goldfish inside a square block of ice, frost on its eyelashes.

#### `flower_seq` No.4 頭に開花：変化のコマ

- 出力：`art/incoming/codex/flower_seq.png`（6 コマ × 50×56 ＝ 画像 300×56・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_flower.png`（今のゲーム・見るだけ）
- 中身：コマ：1 種を飲んでほっぺがぷく、2 頭のてっぺんに小さな芽、3 双葉、4 つぼみ、5 花が開く、6 大きな花が満開（ピンクの花びらに黄色のまん中、輪郭はっきり）、金魚は目×。（金魚は左向き）
- Content (EN): Frames: 1 goldfish with puffed cheeks after swallowing a seed, 2 a tiny sprout on top of the head, 3 two leaves, 4 a bud, 5 the flower opens, 6 big flower in full bloom (pink petals with a yellow center, clear outline), fish with X eyes.

#### `flower_card` No.4 頭に開花：カード

- 出力：`art/incoming/codex/flower_card.png`（1 コマ × 126×83 ＝ 画像 126×83・不透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_flower.png`（今のゲーム・見るだけ）、`art/ref_game/card_flower.png`（今のゲーム・見るだけ）
- 中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：頭に大きな花を咲かせてのんびり浮く金魚、花びらが少しちる。（金魚は左向き）
- Content (EN): Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A goldfish floating peacefully with a big flower blooming on its head and a few petals falling.

#### `burnt_seq` No.5 自分もこんがり：変化のコマ

- 出力：`art/incoming/codex/burnt_seq.png`（6 コマ × 56×50 ＝ 画像 336×50・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_burnt.png`（今のゲーム・見るだけ）
- 中身：コマ：1 ほっぺがまっ赤、2 頭から湯気、3 口から火をふく、4 反動で後ろへ、5 半分こんがり茶色、6 全部こんがり（焼き魚の茶色に黒いこげ目）・目×・頭から煙。（金魚は左向き）
- Content (EN): Frames: 1 cheeks turn bright red, 2 steam rises from the head, 3 the goldfish breathes a flame from its mouth, 4 recoil backward, 5 half grilled brown, 6 fully grilled (toasty brown with black char marks), X eyes, smoke from the head.

#### `burnt_card` No.5 自分もこんがり：カード

- 出力：`art/incoming/codex/burnt_card.png`（1 コマ × 126×83 ＝ 画像 126×83・不透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_burnt.png`（今のゲーム・見るだけ）、`art/ref_game/card_burnt.png`（今のゲーム・見るだけ）
- 中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：死ぬ場面の最後と同じ見た目：黒いこげ目のあるこんがり茶色の金魚、目×、煙がひとすじ。（金魚は左向き）
- Content (EN): Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): Exactly the final grilled look: a toasty brown grilled goldfish with black char marks, X eyes, a wisp of smoke.

#### `shock_seq` No.6 感電：変化のコマ

- 出力：`art/incoming/codex/shock_seq.png`（4 コマ × 52×48 ＝ 画像 208×48・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_shock.png`（今のゲーム・見るだけ）
- 中身：コマ：1 ふつうの金魚と小さないなずま、2 レントゲン（黒い体に白い骨がすける）、3 ひれがぴんと逆立つ・少しこげる、4 おなかが上・目×・ひれがちりちり。（金魚は左向き）
- Content (EN): Frames: 1 normal goldfish with a small lightning bolt, 2 X-ray look (dark body showing a white skeleton), 3 fins standing up stiff, slightly scorched, 4 floating belly up, X eyes, frizzy fins.

#### `shock_card` No.6 感電：カード

- 出力：`art/incoming/codex/shock_card.png`（1 コマ × 126×83 ＝ 画像 126×83・不透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_shock.png`（今のゲーム・見るだけ）、`art/ref_game/card_shock.png`（今のゲーム・見るだけ）
- 中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：白い骨がすけたレントゲンの金魚、まわりに黄色いいなずま。（金魚は左向き）
- Content (EN): Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): An X-ray goldfish showing its white skeleton with yellow lightning bolts around it.

#### `sucked_seq` No.7 吸い込まれた：変化のコマ

- 出力：`art/incoming/codex/sucked_seq.png`（4 コマ × 60×48 ＝ 画像 240×48・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_sucked.png`（今のゲーム・見るだけ）
- 中身：コマ：1 右の掃除機のノズルへ引っぱられてびっくりする金魚、2 体がノズルのほうへ細長くのびる、3 もっとのびる、4 体の半分がノズルの中。ノズル（灰青のプラスチック、20×14）はどのコマにも描く。（金魚は左向き）
- Content (EN): Frames: 1 surprised goldfish being pulled toward a vacuum nozzle on the right, 2 body stretches long toward the nozzle, 3 stretched even more, 4 half of the body inside the nozzle. Draw the nozzle (grey-blue plastic, 20x14) in every frame.

#### `sucked_card` No.7 吸い込まれた：カード

- 出力：`art/incoming/codex/sucked_card.png`（1 コマ × 126×83 ＝ 画像 126×83・不透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_sucked.png`（今のゲーム・見るだけ）、`art/ref_game/card_sucked.png`（今のゲーム・見るだけ）
- 中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：掃除機のノズルの前で吸われかけている金魚、ノズルへのびる体、吸いこむ線。（金魚は左向き）
- Content (EN): Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A goldfish being sucked into a vacuum cleaner nozzle, stretched toward it, with suction lines.

#### `overpolished_seq` No.8 磨きすぎ：変化のコマ

- 出力：`art/incoming/codex/overpolished_seq.png`（6 コマ × 52×48 ＝ 画像 312×48・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/05_overpolished.png`（前の絵）、`art/ref_game/death_overpolished.png`（今のゲーム・見るだけ）
- 中身：コマ：1 ふつう、2 少し白く、3 半分白、4 ほぼ白、5 つやつやの真っ白、6 真っ白に強い光とキラキラ・目×。（金魚は左向き）
- Content (EN): Frames: 1 normal goldfish, 2 slightly whitened, 3 half white, 4 almost white, 5 pure glossy white, 6 pure white with a bright shine burst and sparkle pixels, X eyes.

#### `overpolished_card` No.8 磨きすぎ：カード

- 出力：`art/incoming/codex/overpolished_card.png`（1 コマ × 126×83 ＝ 画像 126×83・不透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/05_overpolished.png`（前の絵）、`art/ref_game/death_overpolished.png`（今のゲーム・見るだけ）、`art/ref_game/card_overpolished.png`（今のゲーム・見るだけ）
- 中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：真っ白でつやつやに光る金魚と、そばにブラシ。（金魚は左向き）
- Content (EN): Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A pure white, glossy goldfish shining brightly, with a cleaning brush beside it.

#### `cat_seq` No.9 猫の手だった：変化のコマ

- 出力：`art/incoming/codex/cat_seq.png`（3 コマ × 60×64 ＝ 画像 180×64・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/22_cat_paw.png`（前の絵）、`art/ref_game/death_cat.png`（今のゲーム・見るだけ）
- 中身：コマ：1 太くて大きい猫の手（灰色のしま、ピンクの肉球、爪が見える）が上から金魚へ、2 手が金魚をつかむ（手の中でびっくりする金魚）、3 しずくを落としながら持ち上げる。（金魚は左向き）
- Content (EN): Frames: 1 a big furry cat paw (grey tabby, pink paw pads, visible claws) comes down from above toward the goldfish, 2 the paw grabs the goldfish (fish surprised inside the paw), 3 the paw lifts the fish up with water drops.

#### `cat_card` No.9 猫の手だった：カード

- 出力：`art/incoming/codex/cat_card.png`（1 コマ × 126×83 ＝ 画像 126×83・不透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/22_cat_paw.png`（前の絵）、`art/ref_game/death_cat.png`（今のゲーム・見るだけ）、`art/ref_game/card_cat.png`（今のゲーム・見るだけ）
- 中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：大きな猫の手につかまれて水から出される、びっくりした金魚。（金魚は左向き）
- Content (EN): Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A big furry cat paw grabbing a surprised goldfish and lifting it out of the water.

#### `bird_seq` No.10 鳥のおやつ：変化のコマ

- 出力：`art/incoming/codex/bird_seq.png`（4 コマ × 64×56 ＝ 画像 256×56・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/10_bird.png`（前の絵）、`art/ref_gpt/14_bird_carry.png`（前の絵）、`art/ref_game/death_bird.png`（今のゲーム・見るだけ）
- 中身：コマ：1 水から飛び出す金魚、2 鳥（白と灰色のカモメ風。オレンジは使わない）が急降下、3 くちばしで金魚をくわえる、4 鳥が飛び去り、羽が 1 枚ひらひら落ちる。（金魚は左向き）
- Content (EN): Frames: 1 goldfish jumping out of the water, 2 a bird (white and grey gull-like, not orange) swoops down, 3 the bird catches the fish in its beak, 4 the bird flies away and one feather drifts down.

#### `bird_card` No.10 鳥のおやつ：カード

- 出力：`art/incoming/codex/bird_card.png`（1 コマ × 126×83 ＝ 画像 126×83・不透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/10_bird.png`（前の絵）、`art/ref_gpt/14_bird_carry.png`（前の絵）、`art/ref_game/death_bird.png`（今のゲーム・見るだけ）、`art/ref_game/card_bird.png`（今のゲーム・見るだけ）
- 中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：金魚をくわえて飛ぶ鳥、羽が 1 枚落ちてくる。（金魚は左向き）
- Content (EN): Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A bird carrying a goldfish in its beak, one feather falling down.

#### `dizzy_seq` No.11 回りすぎ：変化のコマ

- 出力：`art/incoming/codex/dizzy_seq.png`（4 コマ × 50×48 ＝ 画像 200×48・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_dizzy.png`（今のゲーム・見るだけ）
- 中身：コマ：1 回転（体が上向き）、2 回転（下向き）、3 うず巻き目でふらふら、4 ひっくり返ってうず巻き目・頭のまわりに小さな星。（金魚は左向き）
- Content (EN): Frames: 1 spinning (body pointing up), 2 spinning (body pointing down), 3 wobbling with spiral eyes, 4 upside down with spiral eyes and little stars circling the head.

#### `dizzy_card` No.11 回りすぎ：カード

- 出力：`art/incoming/codex/dizzy_card.png`（1 コマ × 126×83 ＝ 画像 126×83・不透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_dizzy.png`（今のゲーム・見るだけ）、`art/ref_game/card_dizzy.png`（今のゲーム・見るだけ）
- 中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：うず巻きの目、頭のまわりを星が回る、ふらふらの金魚。（金魚は左向き）
- Content (EN): Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A goldfish with spiral eyes and stars circling its head, wobbling.

#### `bubblegone_seq` No.12 泡と消えた：変化のコマ

- 出力：`art/incoming/codex/bubblegone_seq.png`（5 コマ × 50×56 ＝ 画像 250×56・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_bubblegone.png`（今のゲーム・見るだけ）
- 中身：コマ：1 ふつう、2 体の表面に小さな泡がぽつぽつ、3 体の半分が泡、4 形だけ残ってほとんど泡、5 泡がばらばらにほどけて上へ。（金魚は左向き）
- Content (EN): Frames: 1 normal goldfish, 2 small bubbles appear on the body surface, 3 half of the body turned into bubbles, 4 only the outline shape remains made of bubbles, 5 the bubbles come apart and drift upward.

#### `bubblegone_card` No.12 泡と消えた：カード

- 出力：`art/incoming/codex/bubblegone_card.png`（1 コマ × 126×83 ＝ 画像 126×83・不透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_bubblegone.png`（今のゲーム・見るだけ）、`art/ref_game/card_bubblegone.png`（今のゲーム・見るだけ）
- 中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：尾のほうから泡になってほどけていく金魚、泡がのぼる。（金魚は左向き）
- Content (EN): Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A goldfish dissolving into bubbles from the tail, bubbles rising.

#### `floataway_seq` No.13 浮いたまま：変化のコマ

- 出力：`art/incoming/codex/floataway_seq.png`（4 コマ × 50×60 ＝ 画像 200×60・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_floataway.png`（今のゲーム・見るだけ）
- 中身：コマ：1 ふくらみはじめる、2 もっとまるく、3 まんまるの風船（36×36）で小さなひれと尾、4 おなかから風船のひもがたれる。（金魚は左向き）
- Content (EN): Frames: 1 goldfish starts puffing up, 2 rounder, 3 a perfect round balloon shape (36x36) with tiny fins and tail, 4 a balloon string hangs from its belly.

#### `floataway_card` No.13 浮いたまま：カード

- 出力：`art/incoming/codex/floataway_card.png`（1 コマ × 126×83 ＝ 画像 126×83・不透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_floataway.png`（今のゲーム・見るだけ）、`art/ref_game/card_floataway.png`（今のゲーム・見るだけ）
- 中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：ひものついた風船の金魚が空へのぼっていく。（金魚は左向き）
- Content (EN): Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A round balloon goldfish with a string, floating up into the sky.

#### `netted_seq` No.14 すくえちゃった：変化のコマ

- 出力：`art/incoming/codex/netted_seq.png`（4 コマ × 50×46 ＝ 画像 200×46・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_netted.png`（今のゲーム・見るだけ）
- 中身：網の中であわてる金魚のコマ：1 目を見開き・口を開け・汗、2 尾を上にばたつかせる、3 尾を下にばたつかせる、4 泣きそう。（金魚は左向き）
- Content (EN): Frames of the goldfish panicking inside a fishing net: 1 wide surprised eyes, open mouth, sweat drop, 2 flapping the tail up, 3 flapping the tail down, 4 almost crying.

#### `netted_card` No.14 すくえちゃった：カード

- 出力：`art/incoming/codex/netted_card.png`（1 コマ × 126×83 ＝ 画像 126×83・不透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_netted.png`（今のゲーム・見るだけ）、`art/ref_game/card_netted.png`（今のゲーム・見るだけ）
- 中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：持ち上げられる網の中であわてる、いつもの金魚。水しぶき。（金魚は左向き）
- Content (EN): Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): The usual goldfish panicking inside a fishing net being lifted, water splashing.

#### `stuck_seq` No.15 ガラスに刺さった：変化のコマ

- 出力：`art/incoming/codex/stuck_seq.png`（3 コマ × 50×48 ＝ 画像 150×48・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_stuck.png`（今のゲーム・見るだけ）
- 中身：コマ：1 体をのばしていきおいよく泳ぐ、2 頭がガラスにぶつかってつぶれる、3 頭がガラスにめりこんでひび、しっぽだけぴんと立つ。（金魚は左向き）
- Content (EN): Frames: 1 swimming fast with the body stretched, 2 head hits the glass and squashes, 3 head stuck into the glass with cracks, only the tail sticking up.

#### `stuck_card` No.15 ガラスに刺さった：カード

- 出力：`art/incoming/codex/stuck_card.png`（1 コマ × 126×83 ＝ 画像 126×83・不透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_stuck.png`（今のゲーム・見るだけ）、`art/ref_game/card_stuck.png`（今のゲーム・見るだけ）
- 中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：ひびの入ったガラスに頭から刺さり、しっぽがぴんと立つ金魚。（金魚は左向き）
- Content (EN): Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A goldfish stuck head-first in cracked glass, tail sticking straight up.

#### `knotted_seq` No.16 結んじゃった：変化のコマ

- 出力：`art/incoming/codex/knotted_seq.png`（4 コマ × 48×48 ＝ 画像 192×48・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_knotted.png`（今のゲーム・見るだけ）
- 中身：コマ：1 しっぽを追って丸くなる、2 体が輪になる、3 ねじれる、4 体がはっきり 1 回結ばれる・目×。（金魚は左向き）
- Content (EN): Frames: 1 curling up chasing its tail, 2 the body forms a ring, 3 twisting, 4 the body tied into one clear knot, X eyes.

#### `knotted_card` No.16 結んじゃった：カード

- 出力：`art/incoming/codex/knotted_card.png`（1 コマ × 126×83 ＝ 画像 126×83・不透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_knotted.png`（今のゲーム・見るだけ）、`art/ref_game/card_knotted.png`（今のゲーム・見るだけ）
- 中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：体が大きくはっきり結び目になった金魚。（金魚は左向き）
- Content (EN): Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A goldfish whose body is tied in a big clear knot.

#### `flat_seq` No.17 ぺらぺら：変化のコマ

- 出力：`art/incoming/codex/flat_seq.png`（6 コマ × 56×50 ＝ 画像 336×50・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_flat.png`（今のゲーム・見るだけ）
- 中身：コマ：1 くしゃみの反動でガラスにぶつかる、2 はばが 75% につぶれる、3 55%、4 35%、5 紙のようにうすい正面の金魚、6 ななめにひらひらする紙の金魚・目×。（金魚は左向き）
- Content (EN): Frames: 1 hits the glass after a sneeze, 2 squashed to 75% width, 3 squashed to 55%, 4 squashed to 35%, 5 paper-thin flat goldfish seen from the front, 6 the paper goldfish fluttering at an angle, X eyes.

#### `flat_card` No.17 ぺらぺら：カード

- 出力：`art/incoming/codex/flat_card.png`（1 コマ × 126×83 ＝ 画像 126×83・不透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_flat.png`（今のゲーム・見るだけ）、`art/ref_game/card_flat.png`（今のゲーム・見るだけ）
- 中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：紙のようにぺらぺらになって、ひらひら落ちる金魚。（金魚は左向き）
- Content (EN): Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A paper-thin flat goldfish fluttering down like a sheet of paper.

#### `nowake_seq` No.18 起きなかった：変化のコマ

- 出力：`art/incoming/codex/nowake_seq.png`（3 コマ × 50×60 ＝ 画像 150×60・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_nowake.png`（今のゲーム・見るだけ）
- 中身：コマ：1 目を閉じて z の寝ている金魚、2 白とうす水色の小さな魂の金魚（16×12）が体から半分出る、3 魂がぬけて上にうかび、体は下で眠ったまま。（金魚は左向き）
- Content (EN): Frames: 1 sleeping goldfish with closed eyes and a 'z', 2 a small white-and-light-blue ghost goldfish (soul, 16x12) half out of the body, 3 the soul fully out and floating above, the body asleep below.

#### `nowake_card` No.18 起きなかった：カード

- 出力：`art/incoming/codex/nowake_card.png`（1 コマ × 126×83 ＝ 画像 126×83・不透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_nowake.png`（今のゲーム・見るだけ）、`art/ref_game/card_nowake.png`（今のゲーム・見るだけ）
- 中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：眠った金魚から、小さな魂がふわっと出ている。（金魚は左向き）
- Content (EN): Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A sleeping goldfish with its little ghost soul floating out of it.

#### `jumpout_seq` No.19 飛び出した：変化のコマ

- 出力：`art/incoming/codex/jumpout_seq.png`（3 コマ × 52×52 ＝ 画像 156×52・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_jumpout.png`（今のゲーム・見るだけ）
- 中身：コマ：1 体をそらして水から飛び出す、2 空中で丸まる、3 少しあせった顔で水槽の縁をこえる。（金魚は左向き）
- Content (EN): Frames: 1 leaping out of the water with the body arched back, 2 curled in mid-air, 3 flying over the tank rim with a slightly worried face.

#### `jumpout_card` No.19 飛び出した：カード

- 出力：`art/incoming/codex/jumpout_card.png`（1 コマ × 126×83 ＝ 画像 126×83・不透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_jumpout.png`（今のゲーム・見るだけ）、`art/ref_game/card_jumpout.png`（今のゲーム・見るだけ）
- 中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：水槽の縁をこえて外へ飛んでいく金魚、下に水しぶき。（金魚は左向き）
- Content (EN): Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A goldfish flying over the rim of the tank and out, with a splash below.

#### `abducted_seq` No.20 宇宙人にさらわれた：変化のコマ

- 出力：`art/incoming/codex/abducted_seq.png`（3 コマ × 50×50 ＝ 画像 150×50・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_abducted.png`（今のゲーム・見るだけ）
- 中身：光線の中の金魚のコマ：1 びっくり、2 ななめに回る、3 吸い上げられて小さく。（金魚は左向き）
- Content (EN): Frames of the goldfish in a tractor beam: 1 surprised, 2 spinning at an angle, 3 smaller as it is pulled up.

#### `abducted_card` No.20 宇宙人にさらわれた：カード

- 出力：`art/incoming/codex/abducted_card.png`（1 コマ × 126×83 ＝ 画像 126×83・不透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_abducted.png`（今のゲーム・見るだけ）、`art/ref_game/card_abducted.png`（今のゲーム・見るだけ）
- 中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：UFO の太い緑の光線で吸い上げられる金魚。（金魚は左向き）
- Content (EN): Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A UFO pulling a goldfish up with a wide green beam of light.

#### `sushi_seq` No.21 寿司にされた：変化のコマ

- 出力：`art/incoming/codex/sushi_seq.png`（7 コマ × 58×68 ＝ 画像 406×68・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/07_sushi.png`（前の絵）、`art/ref_game/death_sushi.png`（今のゲーム・見るだけ）
- 中身：コマ：1 白い袖の板前の腕が包丁を持って下りてくる（手だけ、顔なし）、2 手が金魚をにぎる、3 シャリの上にのせる、4 にぎる、5 形をととのえる、6 ほぼにぎり、7 シャリの上のにぎり寿司になった金魚・目×。（金魚は左向き）
- Content (EN): Frames: 1 a chef's arm in a white sleeve holding a knife comes down (hand only, no face), 2 the hand grips the goldfish, 3 the fish is placed on a block of sushi rice, 4 pressed, 5 shaped, 6 almost nigiri, 7 the goldfish as nigiri sushi on rice, X eyes.

#### `sushi_card` No.21 寿司にされた：カード

- 出力：`art/incoming/codex/sushi_card.png`（1 コマ × 126×83 ＝ 画像 126×83・不透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/07_sushi.png`（前の絵）、`art/ref_game/death_sushi.png`（今のゲーム・見るだけ）、`art/ref_game/card_sushi.png`（今のゲーム・見るだけ）
- 中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：シャリにのったにぎり寿司の金魚、そばに白い袖の板前の手。（金魚は左向き）
- Content (EN): Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A goldfish turned into nigiri sushi on rice, a chef's hand in a white sleeve beside it.

#### `meteor_seq` No.22 隕石直撃：変化のコマ

- 出力：`art/incoming/codex/meteor_seq.png`（3 コマ × 52×52 ＝ 画像 156×52・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_meteor.png`（今のゲーム・見るだけ）
- 中身：コマ：1 燃える隕石が金魚に当たる瞬間（金魚がつぶれる）、2 こげて目×、3 頭に隕石がのる。（金魚は左向き）
- Content (EN): Frames: 1 the instant a flaming meteor hits the goldfish (fish squashed), 2 scorched with X eyes, 3 the meteor resting on its head.

#### `meteor_card` No.22 隕石直撃：カード

- 出力：`art/incoming/codex/meteor_card.png`（1 コマ × 126×83 ＝ 画像 126×83・不透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_meteor.png`（今のゲーム・見るだけ）、`art/ref_game/card_meteor.png`（今のゲーム・見るだけ）
- 中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：火の尾を引く燃える隕石が金魚に落ちてくる。（金魚は左向き）
- Content (EN): Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A burning meteor with a fire trail falling onto a goldfish.

#### `possessed_seq` No.23 おばけになった：変化のコマ

- 出力：`art/incoming/codex/possessed_seq.png`（6 コマ × 56×52 ＝ 画像 336×52・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/17_possessed.png`（前の絵）、`art/ref_gpt/29_possessed_end.png`（前の絵）、`art/ref_game/death_possessed.png`（今のゲーム・見るだけ）
- 中身：コマ：1 ふつう、2 白っぽくなりはじめる、3 半分が白とうす水色、4 おばけの白、5 下が波形のおばけのすそになる、6 白いおばけの金魚がふわっとのぼる。（金魚は左向き）
- Content (EN): Frames: 1 normal goldfish, 2 starting to turn pale, 3 half white-and-light-blue, 4 ghostly white, 5 the bottom becomes a wavy ghost hem, 6 a white ghost goldfish floating up.

#### `possessed_card` No.23 おばけになった：カード

- 出力：`art/incoming/codex/possessed_card.png`（1 コマ × 126×83 ＝ 画像 126×83・不透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/17_possessed.png`（前の絵）、`art/ref_gpt/29_possessed_end.png`（前の絵）、`art/ref_game/death_possessed.png`（今のゲーム・見るだけ）、`art/ref_game/card_possessed.png`（今のゲーム・見るだけ）
- 中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：白くてすそが波形のおばけ金魚が、青いひとだまとふわふわのぼる。（金魚は左向き）
- Content (EN): Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A ghost goldfish (white with a wavy hem) floating up with a blue will-o'-the-wisp.

#### `fished_seq` No.24 釣られた：変化のコマ

- 出力：`art/incoming/codex/fished_seq.png`（3 コマ × 50×60 ＝ 画像 150×60・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_fished.png`（今のゲーム・見るだけ）
- 中身：コマ：1 釣り針のミミズに食いつく、2 くちびるが針で上へ引っぱられ体がのびる、3 引き上げられながら尾をばたばた。（金魚は左向き）
- Content (EN): Frames: 1 the goldfish bites a worm on a fishing hook, 2 its lips are pulled upward by the hook and the body stretches, 3 flapping its tail in panic while pulled up.

#### `fished_card` No.24 釣られた：カード

- 出力：`art/incoming/codex/fished_card.png`（1 コマ × 126×83 ＝ 画像 126×83・不透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_fished.png`（今のゲーム・見るだけ）、`art/ref_game/card_fished.png`（今のゲーム・見るだけ）
- 中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：くちびるに針がかかって、釣り糸で水の外へ引き上げられる金魚（分かりやすく）。（金魚は左向き）
- Content (EN): Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A goldfish clearly pulled up out of the water by a fishing line hooked in its lips.

#### `boiled_seq` No.25 のぼせた：変化のコマ

- 出力：`art/incoming/codex/boiled_seq.png`（4 コマ × 50×50 ＝ 画像 200×50・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_boiled.png`（今のゲーム・見るだけ）
- 中身：コマ：1 少し赤い、2 赤い、3 まっ赤で湯気、4 目×でふらふら・まっ赤・湯気。（金魚は左向き）
- Content (EN): Frames: 1 slightly red, 2 red, 3 bright red with steam, 4 wobbling with X eyes, bright red, steam.

#### `boiled_card` No.25 のぼせた：カード

- 出力：`art/incoming/codex/boiled_card.png`（1 コマ × 126×83 ＝ 画像 126×83・不透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_boiled.png`（今のゲーム・見るだけ）、`art/ref_game/card_boiled.png`（今のゲーム・見るだけ）
- 中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：まっ赤にのぼせた金魚、目×、湯気。（金魚は左向き）
- Content (EN): Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A bright red overheated goldfish with X eyes and steam.

#### `photo_seq` No.26 写真になった：変化のコマ

- 出力：`art/incoming/codex/photo_seq.png`（3 コマ × 50×50 ＝ 画像 150×50・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_photo.png`（今のゲーム・見るだけ）
- 中身：コマ：1 カメラのフラッシュでまぶしそうに目を細める、2 体が平たくなる、3 額縁の写真（30×24）の中の金魚。（金魚は左向き）
- Content (EN): Frames: 1 dazzled by a camera flash, squinting, 2 the body flattens, 3 the goldfish inside a framed photo (30x24 frame).

#### `photo_card` No.26 写真になった：カード

- 出力：`art/incoming/codex/photo_card.png`（1 コマ × 126×83 ＝ 画像 126×83・不透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_photo.png`（今のゲーム・見るだけ）、`art/ref_game/card_photo.png`（今のゲーム・見るだけ）
- 中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：砂の上に落ちた、金魚が写った額縁の写真。（金魚は左向き）
- Content (EN): Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A framed photograph of the goldfish lying on the sand.

#### `pigeon_seq` No.27 ハトにされた：変化のコマ

- 出力：`art/incoming/codex/pigeon_seq.png`（10 コマ × 60×66 ＝ 画像 600×66・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/08_pigeon.png`（前の絵）、`art/ref_game/death_pigeon.png`（今のゲーム・見るだけ）
- 中身：コマ：1 金魚に黒いシルクハットをかぶせる、2 帽子の下から尾だけ見える、3 帽子がゆれる、4 けむりがぽわっ、5 けむりの中に白い羽、6 半分金魚・半分白いハト、7 白いハトの頭が出る、8 帽子の下にハトが立つ、9 ハトが羽を広げる、10 白いハトが飛び立つところ。なめらかに変わるように。（金魚は左向き）
- Content (EN): Frames: 1 a black top hat is put on the goldfish, 2 only the tail sticks out under the hat, 3 the hat wobbles, 4 smoke puffs out, 5 white feathers appear in the smoke, 6 half goldfish half white pigeon, 7 a white pigeon head appears, 8 the pigeon stands under the hat, 9 the pigeon spreads its wings, 10 the white pigeon about to fly away. Smooth transformation.

#### `pigeon_card` No.27 ハトにされた：カード

- 出力：`art/incoming/codex/pigeon_card.png`（1 コマ × 126×83 ＝ 画像 126×83・不透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/08_pigeon.png`（前の絵）、`art/ref_game/death_pigeon.png`（今のゲーム・見るだけ）、`art/ref_game/card_pigeon.png`（今のゲーム・見るだけ）
- 中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：手品師の黒いシルクハットから白いハトが飛び出す。（金魚は左向き）
- Content (EN): Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A white pigeon bursting out of a magician's black top hat.

#### `haircut_seq` No.28 散髪されすぎ：変化のコマ

- 出力：`art/incoming/codex/haircut_seq.png`（4 コマ × 50×46 ＝ 画像 200×46・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_haircut.png`（今のゲーム・見るだけ）
- 中身：コマ：1 ふつう、2 ひれが短く切られる、3 尾も短く、4 ひれも尾もない、つるんとしたまるい体・目×。ふつうの金魚と同じ絵柄で。（金魚は左向き）
- Content (EN): Frames: 1 normal goldfish, 2 fins cut short, 3 tail cut short too, 4 no fins and no tail, a smooth round body, X eyes. Same art style as the normal goldfish.

#### `haircut_card` No.28 散髪されすぎ：カード

- 出力：`art/incoming/codex/haircut_card.png`（1 コマ × 126×83 ＝ 画像 126×83・不透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_haircut.png`（今のゲーム・見るだけ）、`art/ref_game/card_haircut.png`（今のゲーム・見るだけ）
- 中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：カニのはさみと、ひれも尾もないつるつるの金魚（分かりやすく）。（金魚は左向き）
- Content (EN): Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A crab's claw next to a perfectly round goldfish with no fins and no tail.

#### `squashed_seq` No.29 カメにつぶされた：変化のコマ

- 出力：`art/incoming/codex/squashed_seq.png`（3 コマ × 56×40 ＝ 画像 168×40・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_squashed.png`（今のゲーム・見るだけ）
- 中身：コマ：1 少しつぶれる（はばが広く、高さが低く）、2 もっとつぶれる、3 ぺちゃんこ（はば 1.4 倍・高さ半分）・目×。カメの甲羅の下から顔をのぞかせても自然に見えるように。（金魚は左向き）
- Content (EN): Frames: 1 squashed a little (wider, shorter), 2 squashed more, 3 completely flat (1.4x width, half height) with X eyes, face drawn so it looks natural when peeking out from under a turtle shell.

#### `squashed_card` No.29 カメにつぶされた：カード

- 出力：`art/incoming/codex/squashed_card.png`（1 コマ × 126×83 ＝ 画像 126×83・不透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_squashed.png`（今のゲーム・見るだけ）、`art/ref_game/card_squashed.png`（今のゲーム・見るだけ）
- 中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：カメの甲羅の下からはみ出した、ぺちゃんこの金魚。（金魚は左向き）
- Content (EN): Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A flattened goldfish peeking out from under a turtle's shell.

#### `loach_seq` No.30 まねして抜けなくなった：変化のコマ

- 出力：`art/incoming/codex/loach_seq.png`（3 コマ × 50×50 ＝ 画像 150×50・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/23_loach.png`（前の絵）、`art/ref_game/death_loach.png`（今のゲーム・見るだけ）
- 中身：コマ：1 頭からはっきりした砂の山へもぐる、2 半分うまる、3 しっぽだけ砂から出てぱたぱた。砂の山（40×14）はつぶつぶで小石まじり、ひと目で土と分かるように。（金魚は左向き）
- Content (EN): Frames: 1 diving head-first into a clear sand mound, 2 half buried, 3 only the tail sticking out of the sand, flapping. The sand mound (40x14) is grainy with small pebbles and clearly reads as soil.

#### `loach_card` No.30 まねして抜けなくなった：カード

- 出力：`art/incoming/codex/loach_card.png`（1 コマ × 126×83 ＝ 画像 126×83・不透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/23_loach.png`（前の絵）、`art/ref_game/death_loach.png`（今のゲーム・見るだけ）、`art/ref_game/card_loach.png`（今のゲーム・見るだけ）
- 中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：砂の山からしっぽだけ出た金魚、となりにドジョウ（分かりやすく）。（金魚は左向き）
- Content (EN): Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): Only a goldfish tail sticking out of a sand mound, with a loach next to it.

#### `catfish_seq` No.31 ナマズにのまれた：変化のコマ

- 出力：`art/incoming/codex/catfish_seq.png`（3 コマ × 50×46 ＝ 画像 150×46・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/12_catfish_open.png`（前の絵）、`art/ref_gpt/15_catfish.png`（前の絵）、`art/ref_game/death_catfish.png`（今のゲーム・見るだけ）
- 中身：吸いこまれる金魚のコマ：1「?」で興味しんしんに近づく、2 びっくり、3 左の口のほうへのびる。（金魚は左向き）
- Content (EN): Frames of the goldfish being sucked in: 1 curious face with a '?' approaching, 2 surprised, 3 stretched toward a mouth on the left.

#### `catfish_card` No.31 ナマズにのまれた：カード

- 出力：`art/incoming/codex/catfish_card.png`（1 コマ × 126×83 ＝ 画像 126×83・不透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/12_catfish_open.png`（前の絵）、`art/ref_gpt/15_catfish.png`（前の絵）、`art/ref_game/death_catfish.png`（今のゲーム・見るだけ）、`art/ref_game/card_catfish.png`（今のゲーム・見るだけ）
- 中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：大きく開いたナマズの口に吸いこまれる金魚。（金魚は左向き）
- Content (EN): Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A goldfish being sucked into the wide-open mouth of a big catfish.

#### `kicked_seq` No.32 エビにけられた：変化のコマ

- 出力：`art/incoming/codex/kicked_seq.png`（3 コマ × 60×60 ＝ 画像 180×60・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_kicked.png`（今のゲーム・見るだけ）
- 中身：コマ：1 けられて飛ぶ、2 こちらへ回りながら飛んでくる、3 画面のガラスにべちゃっとつぶれた大きな正面の顔・片側がへこむ・目×。（金魚は左向き）
- Content (EN): Frames: 1 kicked, flying, 2 spinning toward the viewer, 3 big front view smashed against the screen glass, one side of the face dented, X eyes.

#### `kicked_card` No.32 エビにけられた：カード

- 出力：`art/incoming/codex/kicked_card.png`（1 コマ × 126×83 ＝ 画像 126×83・不透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_kicked.png`（今のゲーム・見るだけ）、`art/ref_game/card_kicked.png`（今のゲーム・見るだけ）
- 中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：エビにけられて顔の片側がへこんだ金魚。（金魚は左向き）
- Content (EN): Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A goldfish's face with one side dented from a shrimp's kick.

#### `bug_seq` No.33 バグった：変化のコマ

- 出力：`art/incoming/codex/bug_seq.png`（3 コマ × 50×46 ＝ 画像 150×46・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_bug.png`（今のゲーム・見るだけ）
- 中身：バグった金魚のコマ：1 横にスライスされてずれる、2 四角いかたまりで色がおかしい、3 市松もようにドットが欠ける。目は大きく見開く。（金魚は左向き）
- Content (EN): Glitch frames of the goldfish: 1 horizontal slices shifted sideways, 2 wrong colors in blocks, 3 missing pixels in a checker pattern. Eyes wide open.

#### `bug_card` No.33 バグった：カード

- 出力：`art/incoming/codex/bug_card.png`（1 コマ × 126×83 ＝ 画像 126×83・不透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_bug.png`（今のゲーム・見るだけ）、`art/ref_game/card_bug.png`（今のゲーム・見るだけ）
- 中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：横にずれて色がまだらになった、バグった金魚。（金魚は左向き）
- Content (EN): Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A glitched goldfish with shifted slices and wrong-colored blocks.

#### `duck_seq` No.34 アヒルに交代：変化のコマ

- 出力：`art/incoming/codex/duck_seq.png`（3 コマ × 50×46 ＝ 画像 150×46・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_duck.png`（今のゲーム・見るだけ）
- 中身：コマ：1 みがかれてびっくり、2 白っぽく、3 真っ白でぴかぴか。べつに、水に浮かぶレモン寄りの黄色のアヒルのおもちゃ（16×13）、ゆれる 2 コマ。（金魚は左向き）
- Content (EN): Frames: 1 surprised goldfish being scrubbed, 2 turning whitish, 3 pure shiny white. Separately draw a lemon-yellow rubber duck toy (16x13) floating, 2 frames bobbing.

#### `duck_card` No.34 アヒルに交代：カード

- 出力：`art/incoming/codex/duck_card.png`（1 コマ × 126×83 ＝ 画像 126×83・不透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_duck.png`（今のゲーム・見るだけ）、`art/ref_game/card_duck.png`（今のゲーム・見るだけ）
- 中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：水面にうかぶ黄色いアヒルと、けむりの中で消えかける白い金魚（分かりやすく）。（金魚は左向き）
- Content (EN): Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A yellow rubber duck floating at the surface while a white goldfish vanishes in a puff of smoke.

#### `moss_seq` No.35 コケまみれ：変化のコマ

- 出力：`art/incoming/codex/moss_seq.png`（5 コマ × 52×52 ＝ 画像 260×52・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_moss.png`（今のゲーム・見るだけ）
- 中身：コマ：金魚にもこもこの緑のコケが生える：1 10%（ぽつぽつ）、2 30%、3 50%、4 75%、5 全身もこもこ・頭に赤に白い点のキノコと小さな花・ねむい目。（金魚は左向き）
- Content (EN): Frames: green fluffy moss grows on the goldfish: 1 10% (a few spots), 2 30%, 3 50%, 4 75%, 5 100% covered in fluffy moss with a red-and-white mushroom and a tiny flower on the head, sleepy eyes.

#### `moss_card` No.35 コケまみれ：カード

- 出力：`art/incoming/codex/moss_card.png`（1 コマ × 126×83 ＝ 画像 126×83・不透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_moss.png`（今のゲーム・見るだけ）
- 中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：もこもこの緑のコケにおおわれた金魚、頭にキノコ。（金魚は左向き）
- Content (EN): Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A goldfish completely covered in fluffy green moss with a mushroom on its head.

#### `stone_seq` No.36 緊張で石化：変化のコマ

- 出力：`art/incoming/codex/stone_seq.png`（6 コマ × 54×44 ＝ 画像 324×44・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/06_stone.png`（前の絵）、`art/ref_game/death_stone.png`（今のゲーム・見るだけ）
- 中身：コマ：1 ふつう（緊張した顔）、2 尾が灰色の石に、3 半分石、4 ほとんど石、5 全部石（ごつごつした灰色）、6 石にひび。（金魚は左向き）
- Content (EN): Frames: 1 normal goldfish looking tense, 2 the tail turns to grey stone, 3 half stone, 4 mostly stone, 5 all stone (rough grey texture), 6 stone with cracks.

#### `stone_card` No.36 緊張で石化：カード

- 出力：`art/incoming/codex/stone_card.png`（1 コマ × 126×83 ＝ 画像 126×83・不透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/06_stone.png`（前の絵）、`art/ref_game/death_stone.png`（今のゲーム・見るだけ）
- 中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：砂の上の、ひびが入った灰色の石の金魚。（金魚は左向き）
- Content (EN): Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A grey stone goldfish statue with cracks, sitting on the sand.

#### `split_seq` No.37 分裂失敗：変化のコマ

- 出力：`art/incoming/codex/split_seq.png`（6 コマ × 60×52 ＝ 画像 360×52・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/21_split.png`（前の絵）、`art/ref_gpt/25_split_end.png`（前の絵）、`art/ref_game/death_split.png`（今のゲーム・見るだけ）
- 中身：コマ：1 ふつう、2 頭がふくらむ、3 頭が 2 つ、4 2 つ半、5 3 つ、6 頭 3 つでもがく。（金魚は左向き）
- Content (EN): Frames: 1 normal, 2 the head bulges, 3 two heads, 4 two and a half heads, 5 three heads, 6 struggling with three heads.

#### `split_card` No.37 分裂失敗：カード

- 出力：`art/incoming/codex/split_card.png`（1 コマ × 126×83 ＝ 画像 126×83・不透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/21_split.png`（前の絵）、`art/ref_gpt/25_split_end.png`（前の絵）、`art/ref_game/death_split.png`（今のゲーム・見るだけ）
- 中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：頭が 3 つの金魚が、おたがいを見てこまっている。（金魚は左向き）
- Content (EN): Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A goldfish with three heads looking at each other in confusion.

#### `skeleton_seq` No.38 空腹でスケルトン：変化のコマ

- 出力：`art/incoming/codex/skeleton_seq.png`（5 コマ × 50×46 ＝ 画像 250×46・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/28_skeleton.png`（前の絵）、`art/ref_game/death_skeleton.png`（今のゲーム・見るだけ）
- 中身：コマ：1 ふつう、2 やせる、3 とてもやせる、4 骨がすける、5 骨だけ（頭の骨・背骨・尾の骨）で泳ぐ。（金魚は左向き）
- Content (EN): Frames: 1 normal, 2 thinner, 3 very thin, 4 bones showing through, 5 only bones (skull, spine, tail bones) swimming.

#### `skeleton_card` No.38 空腹でスケルトン：カード

- 出力：`art/incoming/codex/skeleton_card.png`（1 コマ × 126×83 ＝ 画像 126×83・不透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/28_skeleton.png`（前の絵）、`art/ref_game/death_skeleton.png`（今のゲーム・見るだけ）
- 中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：おなかが鳴る、骨だけの金魚。（金魚は左向き）
- Content (EN): Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A goldfish skeleton swimming with a hungry growl.

#### `overeat_seq` No.39 食べすぎ：変化のコマ

- 出力：`art/incoming/codex/overeat_seq.png`（6 コマ × 60×52 ＝ 画像 360×52・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/20_overeat.png`（前の絵）、`art/ref_gpt/16_overeat_puff.png`（前の絵）、`art/ref_gpt/24_overeat_end.png`（前の絵）、`art/ref_game/death_overeat.png`（今のゲーム・見るだけ）
- 中身：コマ：5 段でまるくふくらみ、6 まんまるに太った金魚が「げぷっ」。（金魚は左向き）
- Content (EN): Frames: the goldfish gets rounder in 5 steps, then 6 a perfectly round fat goldfish burping.

#### `overeat_card` No.39 食べすぎ：カード

- 出力：`art/incoming/codex/overeat_card.png`（1 コマ × 126×83 ＝ 画像 126×83・不透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/20_overeat.png`（前の絵）、`art/ref_gpt/16_overeat_puff.png`（前の絵）、`art/ref_gpt/24_overeat_end.png`（前の絵）、`art/ref_game/death_overeat.png`（今のゲーム・見るだけ）
- 中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：まんまるに太って「げぷっ」とする金魚。（金魚は左向き）
- Content (EN): Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A perfectly round, overstuffed goldfish burping.

#### `fishman_seq` No.40 魚人なのに溺死：変化のコマ

- 出力：`art/incoming/codex/fishman_seq.png`（6 コマ × 60×82 ＝ 画像 360×82・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/18_fishman.png`（前の絵）、`art/ref_gpt/27_fishman_end.png`（前の絵）、`art/ref_game/death_fishman.png`（今のゲーム・見るだけ）
- 中身：コマ：1 ふつう、2 小さな足が生える、3 足がのびる、4 もっとのびる、5 長い足で砂の上に立つ、6 腕も出て人っぽい魚に。（金魚は左向き）
- Content (EN): Frames: 1 normal, 2 little legs sprout, 3 legs grow longer, 4 longer, 5 standing on long legs on the sand, 6 arms appear too, a humanlike fish.

#### `fishman_card` No.40 魚人なのに溺死：カード

- 出力：`art/incoming/codex/fishman_card.png`（1 コマ × 126×83 ＝ 画像 126×83・不透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/18_fishman.png`（前の絵）、`art/ref_gpt/27_fishman_end.png`（前の絵）、`art/ref_game/death_fishman.png`（今のゲーム・見るだけ）
- 中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：長い足で砂に立ち、おぼれてじたばたする魚人。（金魚は左向き）
- Content (EN): Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A fish-man with long legs standing on the sand, flailing as if drowning.

#### `oldage_seq` No.41 大往生：変化のコマ

- 出力：`art/incoming/codex/oldage_seq.png`（6 コマ × 52×52 ＝ 画像 312×52・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/09_oldage.png`（前の絵）、`art/ref_game/death_oldage.png`（今のゲーム・見るだけ）
- 中身：コマ：1 ふつう、2 しわ、3 白いまゆ、4 白いひげ、5 腰がまがってやさしく笑う、6 頭の上に天使の輪。（金魚は左向き）
- Content (EN): Frames: 1 normal, 2 wrinkles, 3 white eyebrows, 4 a white beard, 5 bent back, gentle smile, 6 a halo appears above the head.

#### `oldage_card` No.41 大往生：カード

- 出力：`art/incoming/codex/oldage_card.png`（1 コマ × 126×83 ＝ 画像 126×83・不透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/09_oldage.png`（前の絵）、`art/ref_game/death_oldage.png`（今のゲーム・見るだけ）
- 中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：白いひげと天使の輪の、おだやかに笑うおじいさん金魚。（金魚は左向き）
- Content (EN): Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): An old goldfish with a white beard and a halo, smiling peacefully.

#### `dragon_seq` No.42 竜になった：変化のコマ

- 出力：`art/incoming/codex/dragon_seq.png`（6 コマ × 80×50 ＝ 画像 480×50・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/19_dragon.png`（前の絵）、`art/ref_gpt/26_dragon_end.png`（前の絵）、`art/ref_game/death_dragon.png`（今のゲーム・見るだけ）
- 中身：コマ：1 ふつう、2 体が長くのびる、3 角とひげが生える、4 うろこが出る、5 目がはっきりした東洋の竜、6 竜がのぼる。ドットはきれいに、目ははっきり。（金魚は左向き）
- Content (EN): Frames: 1 normal, 2 the body stretches long, 3 horns and whiskers grow, 4 scales appear, 5 an Eastern dragon with clear eyes, 6 the dragon rising. Clean pixels, clearly visible eyes.

#### `dragon_card` No.42 竜になった：カード

- 出力：`art/incoming/codex/dragon_card.png`（1 コマ × 126×83 ＝ 画像 126×83・不透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/19_dragon.png`（前の絵）、`art/ref_gpt/26_dragon_end.png`（前の絵）、`art/ref_game/death_dragon.png`（今のゲーム・見るだけ）
- 中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：目のはっきりした東洋の竜が雲へのぼる。（金魚は左向き）
- Content (EN): Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): An Eastern dragon with clear eyes rising into the clouds.

#### `golden_seq` No.43 純金になった：変化のコマ

- 出力：`art/incoming/codex/golden_seq.png`（5 コマ × 50×46 ＝ 画像 250×46・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_golden.png`（今のゲーム・見るだけ）
- 中身：コマ：1 ふつう、2 尾が金に、3 半分金、4 全部金、5 キラキラ光る純金の金魚。金はレモン寄り（色相 50° より上）と白で、オレンジは使わない。（金魚は左向き）
- Content (EN): Frames: 1 normal, 2 the tail turns gold, 3 half gold, 4 all gold, 5 shining pure gold goldfish with sparkles. Use lemon gold (hue above 50 degrees) and white, not orange.

#### `golden_card` No.43 純金になった：カード

- 出力：`art/incoming/codex/golden_card.png`（1 コマ × 126×83 ＝ 画像 126×83・不透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_golden.png`（今のゲーム・見るだけ）
- 中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：砂の上でキラキラ光る純金の金魚（ふつうの金魚と同じ絵柄で）。（金魚は左向き）
- Content (EN): Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A solid gold goldfish sparkling on the sand, same style as the normal goldfish.

#### `hermit_seq` No.44 人間不信：変化のコマ

- 出力：`art/incoming/codex/hermit_seq.png`（8 コマ × 50×46 ＝ 画像 400×46・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_hermit.png`（今のゲーム・見るだけ）
- 中身：コマ：1 砂へ泳ぎ下りる、2 砂にふれる、3 尾がうまる、4 4 分の 1、5 半分、6 4 分の 3、7 頭だけ、8 砂の山から目だけのぞく。（金魚は左向き）
- Content (EN): Frames: 1 swimming down to the sand, 2 touching the sand, 3 tail buried, 4 a quarter buried, 5 half buried, 6 three quarters, 7 only the head, 8 only the eyes peeking out of a sand mound.

#### `hermit_card` No.44 人間不信：カード

- 出力：`art/incoming/codex/hermit_card.png`（1 コマ × 126×83 ＝ 画像 126×83・不透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_hermit.png`（今のゲーム・見るだけ）
- 中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：砂の山から目だけのぞかせて、うたがう金魚。（金魚は左向き）
- Content (EN): Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): Only a goldfish's eyes peeking out of a sand mound, suspicious.

#### `giant_seq` No.45 巨大化：変化のコマ

- 出力：`art/incoming/codex/giant_seq.png`（6 コマ × 120×150 ＝ 画像 720×150・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_giant.png`（今のゲーム・見るだけ）
- 中身：コマ：3 段で大きくなり、160×240 の画面いっぱいに。最後のコマはガラスを内側から押す巨大な金魚、顔は画面の中に全部入る。（金魚は左向き）
- Content (EN): Frames: the goldfish grows in 3 big steps until it fills the whole 160x240 screen; the last frame is a huge goldfish pressing against the glass, face fully inside the screen.

#### `giant_card` No.45 巨大化：カード

- 出力：`art/incoming/codex/giant_card.png`（1 コマ × 126×83 ＝ 画像 126×83・不透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_giant.png`（今のゲーム・見るだけ）
- 中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：水槽からはみ出しそうな巨大な金魚、ガラスにひび（分かりやすく）。（金魚は左向き）
- Content (EN): Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A giant goldfish too big for its tank, pressing against the glass, cracks appearing.

#### `babies_seq` No.46 子だくさん：変化のコマ

- 出力：`art/incoming/codex/babies_seq.png`（5 コマ × 56×56 ＝ 画像 280×56・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_babies.png`（今のゲーム・見るだけ）
- 中身：コマ：1 ふつう、2 おなかが不自然にぼこっとふくらむ、3 もっと、4 もっと、5 いちばん大きく、体が縦にのびる。べつに、稚魚（10×8）：まるい体・大きな目・赤いくちびる・二股の尾、泳ぎ 2 コマ。（金魚は左向き）
- Content (EN): Frames: 1 normal, 2 the belly bulges unnaturally, 3 bigger, 4 bigger, 5 the biggest bulge, body stretched tall. Separately draw a baby goldfish (10x8): round body, big eyes, red lips, forked tail, 2 swim frames.

#### `babies_card` No.46 子だくさん：カード

- 出力：`art/incoming/codex/babies_card.png`（1 コマ × 126×83 ＝ 画像 126×83・不透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_babies.png`（今のゲーム・見るだけ）
- 中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：たくさんの稚魚にかこまれたお母さん金魚（ふつうの金魚と同じ絵柄で）。（金魚は左向き）
- Content (EN): Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A mother goldfish surrounded by many baby goldfish, same style as the normal goldfish.

#### `frog_seq` No.47 カエルにぱくっ：変化のコマ

- 出力：`art/incoming/codex/frog_seq.png`（1 コマ × 50×46 ＝ 画像 50×46・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_frog.png`（今のゲーム・見るだけ）
- 中身：1 コマ：カエルの舌の先にくっついたびっくり顔の金魚。（金魚は左向き）
- Content (EN): One frame: a surprised goldfish stuck to the tip of a frog's tongue.

#### `frog_card` No.47 カエルにぱくっ：カード

- 出力：`art/incoming/codex/frog_card.png`（1 コマ × 126×83 ＝ 画像 126×83・不透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_frog.png`（今のゲーム・見るだけ）、`art/ref_game/card_frog.png`（今のゲーム・見るだけ）
- 中身：死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：カエルの長い舌にくっついた金魚と、大きく開いたカエルの口。（金魚は左向き）
- Content (EN): Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): A goldfish stuck to a frog's long tongue, the frog's mouth wide open.

### 4. お客さん

#### `snail` お客さん：タニシ

- 出力：`art/incoming/codex/snail.png`（3 コマ × 16×14 ＝ 画像 48×14・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/visitor_snail.png`（今のゲーム・見るだけ）
- 中身：小さなタニシ：ガラスをはう 2 コマ、殻にかくれる 1 コマ。殻は茶灰色（オレンジはさける）。（金魚は左向き）
- Content (EN): A small pond snail: 2 frames crawling on glass, 1 frame hiding in its shell. Brown-grey shell, not orange.

#### `crab` お客さん：カニ

- 出力：`art/incoming/codex/crab.png`（6 コマ × 40×30 ＝ 画像 240×30・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/visitor_crab.png`（今のゲーム・見るだけ）
- 中身：赤いカニ（濃い赤、オレンジはさける）：横歩き 2、はさみ開く/閉じる 2、おこった顔 1、はさみでハートを作るなかよし 1。（金魚は左向き）
- Content (EN): A red crab (deep red, not orange): 2 frames walking sideways, 2 frames claws open/closed, 1 angry face, 1 friendly pose making a heart with its claws.

#### `shrimp` お客さん：エビ

- 出力：`art/incoming/codex/shrimp.png`（4 コマ × 36×26 ＝ 画像 144×26・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/visitor_shrimp.png`（今のゲーム・見るだけ）
- 中身：ピンクと白のしまのエビ：泳ぐ 2、尾で後ろげり 1、ひげをふるなかよし 1。（金魚は左向き）
- Content (EN): A pink-and-white striped shrimp: 2 frames swimming, 1 back kick with the tail, 1 friendly pose waving its antennae.

#### `turtle` お客さん：カメ

- 出力：`art/incoming/codex/turtle.png`（6 コマ × 50×28 ＝ 画像 300×28・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/11_turtle.png`（前の絵）、`art/ref_game/visitor_turtle.png`（今のゲーム・見るだけ）
- 中身：緑のカメ：泳ぐ 3、こちらを見る 1、まばたき 1、背中に金魚を乗せるなかよし 1。（金魚は左向き）
- Content (EN): A green pond turtle: 3 frames swimming, 1 looking at the viewer, 1 blinking, 1 friendly pose with a goldfish riding on its back.

#### `loach` お客さん：ドジョウ

- 出力：`art/incoming/codex/loach.png`（7 コマ × 50×12 ＝ 画像 350×12・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/23_loach.png`（前の絵）、`art/ref_game/visitor_loach.png`（今のゲーム・見るだけ）
- 中身：茶色の点々のドジョウ：くねくね 3、砂にもぐる 3、砂から顔を出してうれしそう 1。（金魚は左向き）
- Content (EN): A brown spotted loach: 3 frames wiggling, 3 frames diving into sand, 1 face peeking out of the sand happily.

#### `catfish` お客さん：ナマズ

- 出力：`art/incoming/codex/catfish.png`（8 コマ × 70×40 ＝ 画像 560×40・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/12_catfish_open.png`（前の絵）、`art/ref_gpt/15_catfish.png`（前の絵）、`art/ref_game/visitor_catfish.png`（今のゲーム・見るだけ）
- 中身：長いひげの濃い青灰色のナマズ：泳ぐ 3、口がだんだん大きく開く 3、食べたあとおなかがふくれる 1、ひげでなでるなかよし 1。（金魚は左向き）
- Content (EN): A dark blue-grey catfish with long whiskers: 3 frames swimming, 3 frames mouth opening wider and wider, 1 belly full after eating, 1 friendly pose stroking with its whiskers.

#### `frog_sit` お客さん：カエル：座る

- 出力：`art/incoming/codex/frog_sit.png`（2 コマ × 40×34 ＝ 画像 80×34・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/02_frog_croak.png`（前の絵）、`art/ref_game/visitor_frog.png`（今のゲーム・見るだけ）
- 中身：大きなまるい目と赤いくちびる、クリームのおなかの黄緑のカエルが、正面向きで座る：息をする 2 コマ。（金魚は左向き）
- Content (EN): A bright green frog with big round eyes and red lips, cream belly, sitting facing the viewer: 2 frames breathing.

#### `frog_swim` お客さん：カエル：泳ぐ

- 出力：`art/incoming/codex/frog_swim.png`（4 コマ × 40×34 ＝ 画像 160×34・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/01_frog_swim.png`（前の絵）、`art/ref_game/visitor_frog.png`（今のゲーム・見るだけ）
- 中身：同じカエルが左向きで泳ぐ：足を後ろへのばす・ちぢめる・のばす・ちぢめる（4 コマ）。（金魚は左向き）
- Content (EN): The same frog swimming sideways facing left: legs stretch back, pull in, stretch, pull in (4 frames).

#### `frog_hop` お客さん：カエル：ジャンプ

- 出力：`art/incoming/codex/frog_hop.png`（6 コマ × 40×34 ＝ 画像 240×34・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/03_frog_hop.png`（前の絵）、`art/ref_game/visitor_frog.png`（今のゲーム・見るだけ）
- 中身：同じカエルが砂の上をぴょん、左向き：かがむ・けり出す・空中でのびる・着地・おちつく（6 コマ）。（金魚は左向き）
- Content (EN): The same frog hopping on sand, side view facing left: crouch, push off, mid-air stretched, land, settle (6 frames).

#### `frog_croak` お客さん：カエル：ゲコ

- 出力：`art/incoming/codex/frog_croak.png`（4 コマ × 40×34 ＝ 画像 160×34・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/02_frog_croak.png`（前の絵）、`art/ref_game/visitor_frog.png`（今のゲーム・見るだけ）
- 中身：同じカエルが鳴く、正面：口を閉じる・半分・目をぎゅっとして大きく開ける・閉じる（4 コマ）。（金魚は左向き）
- Content (EN): The same frog croaking, front view: mouth closed, half open, wide open with eyes squeezed, closing (4 frames).

#### `frog_tongue` お客さん：カエル：舌

- 出力：`art/incoming/codex/frog_tongue.png`（8 コマ × 80×34 ＝ 画像 640×34・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/04_frog_tongue.png`（前の絵）、`art/ref_game/visitor_frog.png`（今のゲーム・見るだけ）
- 中身：同じカエルが左へ舌をのばす：口を開ける・舌が出る・25%・50%・100%（先は少し大きくまるい）・50% にもどる・25%・口を閉じる（8 コマ）。（金魚は左向き）
- Content (EN): The same frog shooting its tongue to the left: mouth opens, tongue starts, extends 25%, 50%, 100% (tip slightly larger and round), retracts 50%, 25%, mouth closes (8 frames).

#### `frog_full` お客さん：カエル：おなかいっぱい

- 出力：`art/incoming/codex/frog_full.png`（2 コマ × 40×34 ＝ 画像 80×34・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/02_frog_croak.png`（前の絵）、`art/ref_game/visitor_frog.png`（今のゲーム・見るだけ）
- 中身：同じカエルが食べたあと、まるくふくれたおなかで満足そう（2 コマ）。（金魚は左向き）
- Content (EN): The same frog with a round full belly after eating, satisfied face, 2 frames.

#### `frog_friend` お客さん：カエル：なかよし

- 出力：`art/incoming/codex/frog_friend.png`（1 コマ × 40×34 ＝ 画像 40×34・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/02_frog_croak.png`（前の絵）、`art/ref_game/visitor_frog.png`（今のゲーム・見るだけ）
- 中身：同じカエルが目を閉じてにっこり、なかよし。（金魚は左向き）
- Content (EN): The same frog smiling with eyes closed, friendly.

### 5. イベントの道具

#### `house_cat` 道具：ネコ：奥の飼い猫

- 出力：`art/incoming/codex/house_cat.png`（3 コマ × 60×50 ＝ 画像 180×50・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/13_house_cat.png`（前の絵）、`art/ref_game/event_cat.png`（今のゲーム・見るだけ）
- 中身：水槽のガラスの向こうの灰色しまの飼い猫：1 座る、2 身を乗り出してのぞきこむ、3 耳をふせておこる。
- Content (EN): A grey tabby house cat seen behind the aquarium glass: 1 sitting, 2 leaning in and staring, 3 angry with ears back.

#### `cat_paw` 道具：ネコ：大きい手

- 出力：`art/incoming/codex/cat_paw.png`（2 コマ × 40×50 ＝ 画像 80×50・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/22_cat_paw.png`（前の絵）、`art/ref_game/event_cat.png`（今のゲーム・見るだけ）
- 中身：ピンクの肉球と爪のある、太くて大きい灰色しまの猫の手：1 開いた形、2 つかんだ形。
- Content (EN): A big furry grey tabby cat paw with pink pads and claws: 1 open, 2 grabbing.

#### `vacuum` 道具：掃除機のノズル

- 出力：`art/incoming/codex/vacuum.png`（1 コマ × 30×40 ＝ 画像 30×40・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_sucked.png`（今のゲーム・見るだけ）
- 中身：上から下りてくる、灰青のプラスチックの掃除機のホースとノズル。
- Content (EN): A vacuum cleaner hose and nozzle in grey-blue plastic coming down from above.

#### `bird` 道具：鳥

- 出力：`art/incoming/codex/bird.png`（5 コマ × 40×30 ＝ 画像 200×30・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/10_bird.png`（前の絵）、`art/ref_gpt/14_bird_carry.png`（前の絵）、`art/ref_game/death_bird.png`（今のゲーム・見るだけ）
- 中身：白と灰色の鳥：羽ばたき 3、急降下 1、くちばしで何かをくわえる 1。べつに白い羽 1 枚（6×10）、ゆれる 2 コマ。
- Content (EN): A white-and-grey bird: 3 frames flapping, 1 swooping, 1 carrying something in its beak. Separately one white feather (6x10), 2 frames swaying.

#### `balloon_string` 道具：風船のひも

- 出力：`art/incoming/codex/balloon_string.png`（1 コマ × 4×24 ＝ 画像 4×24・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_floataway.png`（今のゲーム・見るだけ）
- 中身：白くて細い、くるっとした風船のひも。
- Content (EN): A thin curly balloon string, white.

#### `bulb` 道具：停電：電球

- 出力：`art/incoming/codex/bulb.png`（2 コマ × 10×14 ＝ 画像 20×14・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/event_blackout.png`（今のゲーム・見るだけ）
- 中身：電球：1 点く（レモン色）、2 消える（灰色）。
- Content (EN): A light bulb: 1 lit (lemon yellow), 2 off (grey).

#### `mystery` 道具：なぞの粒

- 出力：`art/incoming/codex/mystery.png`（2 コマ × 8×8 ＝ 画像 16×8・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/event_mystery.png`（今のゲーム・見るだけ）
- 中身：なぞの光る粒、紫と水色、ぴかぴか 2 コマ。
- Content (EN): A mysterious glowing pellet, purple and cyan, 2 frames pulsing.

#### `ufo` 道具：UFO

- 出力：`art/incoming/codex/ufo.png`（2 コマ × 48×20 ＝ 画像 96×20・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/event_ufo.png`（今のゲーム・見るだけ）
- 中身：ガラスのドームに小さな緑の宇宙人が乗った銀色の空飛ぶ円盤、ライトが点滅（2 コマ）。
- Content (EN): A silver flying saucer with a glass dome and a little green alien inside, lights blinking (2 frames).

#### `chef_hand` 道具：板前の腕と手

- 出力：`art/incoming/codex/chef_hand.png`（2 コマ × 30×60 ＝ 画像 60×60・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/07_sushi.png`（前の絵）、`art/ref_game/event_sushi.png`（今のゲーム・見るだけ）
- 中身：上から下りてくる白い袖の板前の腕：1 包丁を持つ手、2 にぎる手。手だけで顔はなし。
- Content (EN): A sushi chef's arm in a white sleeve coming down from the top: 1 hand holding a knife, 2 hand gripping. Hand only, no face.

#### `meteor` 道具：隕石

- 出力：`art/incoming/codex/meteor.png`（4 コマ × 20×20 ＝ 画像 80×20・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/event_meteor.png`（今のゲーム・見るだけ）
- 中身：赤く焼けた岩の隕石、回る 4 コマ。べつに火の尾（20×30）と砂のクレーター（30×8）。
- Content (EN): A rocky meteor glowing red-hot, 4 frames rotating, with a separate fire trail (20x30) and a sand crater (30x8).

#### `ghost` 道具：おばけ

- 出力：`art/incoming/codex/ghost.png`（3 コマ × 30×30 ＝ 画像 90×30・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/event_ghost.png`（今のゲーム・見るだけ）
- 中身：すそが波形のかわいい白いおばけ：ゆれる 2、おこる 1。べつに青いひとだま（6×8）、2 コマ。
- Content (EN): A cute white ghost with a wavy hem: 2 frames swaying, 1 angry. Separately a blue will-o'-the-wisp (6x8), 2 frames.

#### `hook` 道具：釣り針とミミズ

- 出力：`art/incoming/codex/hook.png`（2 コマ × 10×16 ＝ 画像 20×16・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/event_hook.png`（今のゲーム・見るだけ）
- 中身：釣り糸、銀の針、ピンクのミミズ。くねる 2 コマ。
- Content (EN): A fishing line, a silver hook and a pink worm on it, 2 frames wiggling.

#### `heat` 道具：猛暑：太陽・温度計・氷

- 出力：`art/incoming/codex/heat.png`（4 コマ × 30×30 ＝ 画像 120×30・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/event_heat.png`（今のゲーム・見るだけ）
- 中身：にっこり笑う暑い太陽（光が回る 2 コマ）、赤い温度計（8×30）、氷（12×12）。
- Content (EN): A smiling hot sun (2 frames, rays rotating), a red thermometer (8x30), and an ice cube (12x12).

#### `camera` 道具：カメラと写真

- 出力：`art/incoming/codex/camera.png`（3 コマ × 30×24 ＝ 画像 90×24・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/event_photo.png`（今のゲーム・見るだけ）
- 中身：小さなカメラ（ふつう・フラッシュの 2 コマ）と、金魚の写真が入った額（30×24）。
- Content (EN): A small camera (2 frames: idle, flash) and a photo frame (30x24) with a goldfish picture.

#### `magic` 道具：手品師の道具

- 出力：`art/incoming/codex/magic.png`（5 コマ × 30×30 ＝ 画像 150×30・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/08_pigeon.png`（前の絵）、`art/ref_game/event_magic.png`（今のゲーム・見るだけ）
- 中身：手品師の道具：黒いシルクハット、白い手袋（つかむ・指さすの 2 コマ）、魔法の杖（ふつう・先が光るの 2 コマ）。
- Content (EN): Magician props: a black top hat, a white glove (2 frames: grab, point), a magic wand (2 frames: plain, sparkling tip).

#### `pigeon_fly` 道具：ハト（飛ぶ）

- 出力：`art/incoming/codex/pigeon_fly.png`（4 コマ × 30×26 ＝ 画像 120×26・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/08_pigeon.png`（前の絵）、`art/ref_game/event_magic.png`（今のゲーム・見るだけ）
- 中身：飛ぶ白いハト、羽ばたき 4 コマ。
- Content (EN): A white pigeon flying, 4 frames of flapping.

#### `duck_toy` 道具：アヒルのおもちゃ

- 出力：`art/incoming/codex/duck_toy.png`（2 コマ × 16×13 ＝ 画像 32×13・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_duck.png`（今のゲーム・見るだけ）
- 中身：水に浮かぶレモン色のアヒルのおもちゃ、ゆれる 2 コマ。
- Content (EN): A lemon-yellow rubber duck toy floating, 2 frames bobbing.

#### `finger` 道具：指（はじく）

- 出力：`art/incoming/codex/finger.png`（2 コマ × 14×20 ＝ 画像 28×20・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）
- 中身：はじく指：1 かまえ、2 はじいた形。
- Content (EN): A human finger flicking: 1 ready, 2 flicked.

#### `net` 道具：網

- 出力：`art/incoming/codex/net.png`（3 コマ × 30×40 ＝ 画像 90×40・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_netted.png`（今のゲーム・見るだけ）
- 中身：暗い木の柄の網：1 かわいた網、2 ぬれた網、3 重みでたるんだ網。
- Content (EN): A fishing net with a dark wooden handle: 1 dry, 2 wet, 3 sagging with weight.

#### `brush` 道具：そうじのブラシ

- 出力：`art/incoming/codex/brush.png`（2 コマ × 20×10 ＝ 画像 40×10・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_overpolished.png`（今のゲーム・見るだけ）
- 中身：こげ茶の柄と白い毛のそうじブラシ、こする 2 コマ。
- Content (EN): A cleaning brush with a dark brown handle and white bristles, 2 frames scrubbing.

### 6. アイコン・図鑑・タイトル

#### `icon_hungry` アイコン：腹ぺこ

- 出力：`art/incoming/codex/icon_hungry.png`（1 コマ × 12×12 ＝ 画像 12×12・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/icon_hungry.png`（今のゲーム・見るだけ）
- 中身：12×12 の小さなアイコン：腹ぺこ。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
- Content (EN): A tiny 12x12 pixel icon of an empty bowl. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.

#### `icon_full` アイコン：満腹

- 出力：`art/incoming/codex/icon_full.png`（1 コマ × 12×12 ＝ 画像 12×12・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/icon_full.png`（今のゲーム・見るだけ）
- 中身：12×12 の小さなアイコン：満腹。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
- Content (EN): A tiny 12x12 pixel icon of a full round belly. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.

#### `icon_want` アイコン：したいこと

- 出力：`art/incoming/codex/icon_want.png`（1 コマ × 12×12 ＝ 画像 12×12・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/icon_want.png`（今のゲーム・見るだけ）
- 中身：12×12 の小さなアイコン：したいこと。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
- Content (EN): A tiny 12x12 pixel icon of a speech bubble with a heart. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.

#### `icon_baby` アイコン：赤ちゃん

- 出力：`art/incoming/codex/icon_baby.png`（1 コマ × 12×12 ＝ 画像 12×12・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/icon_baby.png`（今のゲーム・見るだけ）
- 中身：12×12 の小さなアイコン：赤ちゃん。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
- Content (EN): A tiny 12x12 pixel icon of a tiny baby goldfish. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.

#### `icon_clock` アイコン：時計

- 出力：`art/incoming/codex/icon_clock.png`（1 コマ × 12×12 ＝ 画像 12×12・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/icon_clock.png`（今のゲーム・見るだけ）
- 中身：12×12 の小さなアイコン：時計。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
- Content (EN): A tiny 12x12 pixel icon of a round clock. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.

#### `icon_shine` アイコン：光

- 出力：`art/incoming/codex/icon_shine.png`（1 コマ × 12×12 ＝ 画像 12×12・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/icon_shine.png`（今のゲーム・見るだけ）
- 中身：12×12 の小さなアイコン：光。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
- Content (EN): A tiny 12x12 pixel icon of a sparkle. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.

#### `icon_btn` アイコン：ボタン

- 出力：`art/incoming/codex/icon_btn.png`（1 コマ × 12×12 ＝ 画像 12×12・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/icon_btn.png`（今のゲーム・見るだけ）
- 中身：12×12 の小さなアイコン：ボタン。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
- Content (EN): A tiny 12x12 pixel icon of a round push button. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.

#### `icon_ev_camera` アイコン：イベント：カメラ

- 出力：`art/incoming/codex/icon_ev_camera.png`（1 コマ × 12×12 ＝ 画像 12×12・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/icon_ev_camera.png`（今のゲーム・見るだけ）
- 中身：12×12 の小さなアイコン：イベント：カメラ。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
- Content (EN): A tiny 12x12 pixel icon of a camera. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.

#### `icon_ev_chef` アイコン：イベント：板前

- 出力：`art/incoming/codex/icon_ev_chef.png`（1 コマ × 12×12 ＝ 画像 12×12・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/icon_ev_chef.png`（今のゲーム・見るだけ）
- 中身：12×12 の小さなアイコン：イベント：板前。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
- Content (EN): A tiny 12x12 pixel icon of a sushi chef's hand with a knife. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.

#### `icon_ev_ghost` アイコン：イベント：おばけ

- 出力：`art/incoming/codex/icon_ev_ghost.png`（1 コマ × 12×12 ＝ 画像 12×12・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/icon_ev_ghost.png`（今のゲーム・見るだけ）
- 中身：12×12 の小さなアイコン：イベント：おばけ。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
- Content (EN): A tiny 12x12 pixel icon of a ghost. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.

#### `icon_ev_heat` アイコン：イベント：猛暑

- 出力：`art/incoming/codex/icon_ev_heat.png`（1 コマ × 12×12 ＝ 画像 12×12・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/icon_ev_heat.png`（今のゲーム・見るだけ）
- 中身：12×12 の小さなアイコン：イベント：猛暑。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
- Content (EN): A tiny 12x12 pixel icon of a hot sun. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.

#### `icon_ev_hook` アイコン：イベント：釣り針

- 出力：`art/incoming/codex/icon_ev_hook.png`（1 コマ × 12×12 ＝ 画像 12×12・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/icon_ev_hook.png`（今のゲーム・見るだけ）
- 中身：12×12 の小さなアイコン：イベント：釣り針。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
- Content (EN): A tiny 12x12 pixel icon of a fishing hook with a worm. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.

#### `icon_ev_magic` アイコン：イベント：手品師

- 出力：`art/incoming/codex/icon_ev_magic.png`（1 コマ × 12×12 ＝ 画像 12×12・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/icon_ev_magic.png`（今のゲーム・見るだけ）
- 中身：12×12 の小さなアイコン：イベント：手品師。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
- Content (EN): A tiny 12x12 pixel icon of a top hat. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.

#### `icon_ev_meteor` アイコン：イベント：隕石

- 出力：`art/incoming/codex/icon_ev_meteor.png`（1 コマ × 12×12 ＝ 画像 12×12・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/icon_ev_meteor.png`（今のゲーム・見るだけ）
- 中身：12×12 の小さなアイコン：イベント：隕石。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
- Content (EN): A tiny 12x12 pixel icon of a flaming meteor. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.

#### `icon_ev_ufo` アイコン：イベント：UFO

- 出力：`art/incoming/codex/icon_ev_ufo.png`（1 コマ × 12×12 ＝ 画像 12×12・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/icon_ev_ufo.png`（今のゲーム・見るだけ）
- 中身：12×12 の小さなアイコン：イベント：UFO。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
- Content (EN): A tiny 12x12 pixel icon of a UFO. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.

#### `icon_ev_cat` アイコン：イベント：ネコ

- 出力：`art/incoming/codex/icon_ev_cat.png`（1 コマ × 12×12 ＝ 画像 12×12・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）
- 中身：12×12 の小さなアイコン：イベント：ネコ。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
- Content (EN): A tiny 12x12 pixel icon of a cat face. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.

#### `icon_ev_blackout` アイコン：イベント：停電

- 出力：`art/incoming/codex/icon_ev_blackout.png`（1 コマ × 12×12 ＝ 画像 12×12・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）
- 中身：12×12 の小さなアイコン：イベント：停電。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
- Content (EN): A tiny 12x12 pixel icon of a light bulb turned off. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.

#### `icon_ev_mystery` アイコン：イベント：なぞの粒

- 出力：`art/incoming/codex/icon_ev_mystery.png`（1 コマ × 12×12 ＝ 画像 12×12・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）
- 中身：12×12 の小さなアイコン：イベント：なぞの粒。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
- Content (EN): A tiny 12x12 pixel icon of a glowing mystery pellet. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.

#### `icon_g_bonk` アイコン：しぐさ：ごつん

- 出力：`art/incoming/codex/icon_g_bonk.png`（1 コマ × 12×12 ＝ 画像 12×12・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/icon_g_bonk.png`（今のゲーム・見るだけ）
- 中身：12×12 の小さなアイコン：しぐさ：ごつん。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
- Content (EN): A tiny 12x12 pixel icon of a bump with stars. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.

#### `icon_g_hiccup` アイコン：しぐさ：しゃっくり

- 出力：`art/incoming/codex/icon_g_hiccup.png`（1 コマ × 12×12 ＝ 画像 12×12・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/icon_g_hiccup.png`（今のゲーム・見るだけ）
- 中身：12×12 の小さなアイコン：しぐさ：しゃっくり。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
- Content (EN): A tiny 12x12 pixel icon of a small 'hic' bubble. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.

#### `icon_g_nap` アイコン：しぐさ：うたた寝

- 出力：`art/incoming/codex/icon_g_nap.png`（1 コマ × 12×12 ＝ 画像 12×12・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/icon_g_nap.png`（今のゲーム・見るだけ）
- 中身：12×12 の小さなアイコン：しぐさ：うたた寝。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
- Content (EN): A tiny 12x12 pixel icon of Zzz. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.

#### `icon_g_sneeze` アイコン：しぐさ：くしゃみ

- 出力：`art/incoming/codex/icon_g_sneeze.png`（1 コマ × 12×12 ＝ 画像 12×12・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/icon_g_sneeze.png`（今のゲーム・見るだけ）
- 中身：12×12 の小さなアイコン：しぐさ：くしゃみ。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
- Content (EN): A tiny 12x12 pixel icon of a sneeze burst. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.

#### `icon_g_tail` アイコン：しぐさ：しっぽ追い

- 出力：`art/incoming/codex/icon_g_tail.png`（1 コマ × 12×12 ＝ 画像 12×12・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/icon_g_tail.png`（今のゲーム・見るだけ）
- 中身：12×12 の小さなアイコン：しぐさ：しっぽ追い。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
- Content (EN): A tiny 12x12 pixel icon of a curled fish tail with a circular arrow. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.

#### `icon_p_gold` アイコン：粒：金

- 出力：`art/incoming/codex/icon_p_gold.png`（1 コマ × 12×12 ＝ 画像 12×12・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/icon_p_gold.png`（今のゲーム・見るだけ）
- 中身：12×12 の小さなアイコン：粒：金。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
- Content (EN): A tiny 12x12 pixel icon of a gold pellet. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.

#### `icon_p_hot` アイコン：粒：熱い

- 出力：`art/incoming/codex/icon_p_hot.png`（1 コマ × 12×12 ＝ 画像 12×12・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/icon_p_hot.png`（今のゲーム・見るだけ）
- 中身：12×12 の小さなアイコン：粒：熱い。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
- Content (EN): A tiny 12x12 pixel icon of a red pellet with a flame. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.

#### `icon_p_ice` アイコン：粒：冷たい

- 出力：`art/incoming/codex/icon_p_ice.png`（1 コマ × 12×12 ＝ 画像 12×12・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/icon_p_ice.png`（今のゲーム・見るだけ）
- 中身：12×12 の小さなアイコン：粒：冷たい。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
- Content (EN): A tiny 12x12 pixel icon of a snowflake pellet. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.

#### `icon_p_poison` アイコン：粒：毒

- 出力：`art/incoming/codex/icon_p_poison.png`（1 コマ × 12×12 ＝ 画像 12×12・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/icon_p_poison.png`（今のゲーム・見るだけ）
- 中身：12×12 の小さなアイコン：粒：毒。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
- Content (EN): A tiny 12x12 pixel icon of a purple pellet with green dots. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.

#### `icon_p_seed` アイコン：粒：種

- 出力：`art/incoming/codex/icon_p_seed.png`（1 コマ × 12×12 ＝ 画像 12×12・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/icon_p_seed.png`（今のゲーム・見るだけ）
- 中身：12×12 の小さなアイコン：粒：種。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
- Content (EN): A tiny 12x12 pixel icon of a seed. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.

#### `icon_p_spark` アイコン：粒：ビリビリ

- 出力：`art/incoming/codex/icon_p_spark.png`（1 コマ × 12×12 ＝ 画像 12×12・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/icon_p_spark.png`（今のゲーム・見るだけ）
- 中身：12×12 の小さなアイコン：粒：ビリビリ。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
- Content (EN): A tiny 12x12 pixel icon of a pellet with a lightning bolt. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.

#### `icon_t_bubble` アイコン：芸：泡

- 出力：`art/incoming/codex/icon_t_bubble.png`（1 コマ × 12×12 ＝ 画像 12×12・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/icon_t_bubble.png`（今のゲーム・見るだけ）
- 中身：12×12 の小さなアイコン：芸：泡。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
- Content (EN): A tiny 12x12 pixel icon of a big bubble. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.

#### `icon_t_jump` アイコン：芸：ジャンプ

- 出力：`art/incoming/codex/icon_t_jump.png`（1 コマ × 12×12 ＝ 画像 12×12・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/icon_t_jump.png`（今のゲーム・見るだけ）
- 中身：12×12 の小さなアイコン：芸：ジャンプ。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
- Content (EN): A tiny 12x12 pixel icon of a fish jumping arc. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.

#### `icon_t_pet` アイコン：芸：撫でる

- 出力：`art/incoming/codex/icon_t_pet.png`（1 コマ × 12×12 ＝ 画像 12×12・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/icon_t_pet.png`（今のゲーム・見るだけ）
- 中身：12×12 の小さなアイコン：芸：撫でる。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
- Content (EN): A tiny 12x12 pixel icon of a petting hand. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.

#### `icon_t_puff` アイコン：芸：ふくらむ

- 出力：`art/incoming/codex/icon_t_puff.png`（1 コマ × 12×12 ＝ 画像 12×12・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/icon_t_puff.png`（今のゲーム・見るだけ）
- 中身：12×12 の小さなアイコン：芸：ふくらむ。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
- Content (EN): A tiny 12x12 pixel icon of a puffed round fish. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.

#### `icon_t_rocket` アイコン：芸：ロケット

- 出力：`art/incoming/codex/icon_t_rocket.png`（1 コマ × 12×12 ＝ 画像 12×12・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/icon_t_rocket.png`（今のゲーム・見るだけ）
- 中身：12×12 の小さなアイコン：芸：ロケット。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
- Content (EN): A tiny 12x12 pixel icon of a fish pointing up with a trail. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.

#### `icon_t_spin` アイコン：芸：回転

- 出力：`art/incoming/codex/icon_t_spin.png`（1 コマ × 12×12 ＝ 画像 12×12・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/icon_t_spin.png`（今のゲーム・見るだけ）
- 中身：12×12 の小さなアイコン：芸：回転。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
- Content (EN): A tiny 12x12 pixel icon of a circular arrow. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.

#### `icon_v_snail` アイコン：お客さん：タニシ

- 出力：`art/incoming/codex/icon_v_snail.png`（1 コマ × 12×12 ＝ 画像 12×12・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）
- 中身：12×12 の小さなアイコン：お客さん：タニシ。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
- Content (EN): A tiny 12x12 pixel icon of a pond snail. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.

#### `icon_v_crab` アイコン：お客さん：カニ

- 出力：`art/incoming/codex/icon_v_crab.png`（1 コマ × 12×12 ＝ 画像 12×12・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/icon_v_crab.png`（今のゲーム・見るだけ）
- 中身：12×12 の小さなアイコン：お客さん：カニ。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
- Content (EN): A tiny 12x12 pixel icon of a crab. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.

#### `icon_v_shrimp` アイコン：お客さん：エビ

- 出力：`art/incoming/codex/icon_v_shrimp.png`（1 コマ × 12×12 ＝ 画像 12×12・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/icon_v_shrimp.png`（今のゲーム・見るだけ）
- 中身：12×12 の小さなアイコン：お客さん：エビ。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
- Content (EN): A tiny 12x12 pixel icon of a shrimp. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.

#### `icon_v_turtle` アイコン：お客さん：カメ

- 出力：`art/incoming/codex/icon_v_turtle.png`（1 コマ × 12×12 ＝ 画像 12×12・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/icon_v_turtle.png`（今のゲーム・見るだけ）
- 中身：12×12 の小さなアイコン：お客さん：カメ。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
- Content (EN): A tiny 12x12 pixel icon of a turtle. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.

#### `icon_v_loach` アイコン：お客さん：ドジョウ

- 出力：`art/incoming/codex/icon_v_loach.png`（1 コマ × 12×12 ＝ 画像 12×12・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/icon_v_loach.png`（今のゲーム・見るだけ）
- 中身：12×12 の小さなアイコン：お客さん：ドジョウ。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
- Content (EN): A tiny 12x12 pixel icon of a loach. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.

#### `icon_v_catfish` アイコン：お客さん：ナマズ

- 出力：`art/incoming/codex/icon_v_catfish.png`（1 コマ × 12×12 ＝ 画像 12×12・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/icon_v_catfish.png`（今のゲーム・見るだけ）
- 中身：12×12 の小さなアイコン：お客さん：ナマズ。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
- Content (EN): A tiny 12x12 pixel icon of a catfish. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.

#### `icon_v_frog` アイコン：お客さん：カエル

- 出力：`art/incoming/codex/icon_v_frog.png`（1 コマ × 12×12 ＝ 画像 12×12・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/icon_v_frog.png`（今のゲーム・見るだけ）
- 中身：12×12 の小さなアイコン：お客さん：カエル。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。
- Content (EN): A tiny 12x12 pixel icon of a frog. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.

#### `instant_small` No.1 即死：図鑑の小さいカード

- 出力：`art/incoming/codex/instant_small.png`（1 コマ × 34×28 ＝ 画像 34×28・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/small_instant.png`（今のゲーム・見るだけ）、`art/ref_game/card_instant.png`（今のゲーム・見るだけ）、`art/ref_game/death_instant.png`（今のゲーム・見るだけ）
- 中身：34×28 の図鑑の小さいカード（No.1）：金魚の最後の姿だけを中央に、小さくても分かるように。
- Content (EN): A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.1': the final look of the goldfish only, centered, readable at small size.

#### `instant_cell` No.1 即死：図鑑のマス

- 出力：`art/incoming/codex/instant_cell.png`（1 コマ × 18×10 ＝ 画像 18×10・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/cell_instant.png`（今のゲーム・見るだけ）、`art/ref_game/card_instant.png`（今のゲーム・見るだけ）、`art/ref_game/death_instant.png`（今のゲーム・見るだけ）
- 中身：18×10 の図鑑のマス（No.1）：金魚の最後の姿の形。18×10 で見分けられるように。
- Content (EN): An 18x10 tiny zukan cell icon for 'No.1': the silhouette of the goldfish's final look, recognizable at 18x10.

#### `poison_small` No.2 毒入り：図鑑の小さいカード

- 出力：`art/incoming/codex/poison_small.png`（1 コマ × 34×28 ＝ 画像 34×28・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/small_poison.png`（今のゲーム・見るだけ）、`art/ref_game/card_poison.png`（今のゲーム・見るだけ）、`art/ref_game/death_poison.png`（今のゲーム・見るだけ）
- 中身：34×28 の図鑑の小さいカード（No.2）：金魚の最後の姿だけを中央に、小さくても分かるように。
- Content (EN): A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.2': the final look of the goldfish only, centered, readable at small size.

#### `poison_cell` No.2 毒入り：図鑑のマス

- 出力：`art/incoming/codex/poison_cell.png`（1 コマ × 18×10 ＝ 画像 18×10・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/cell_poison.png`（今のゲーム・見るだけ）、`art/ref_game/card_poison.png`（今のゲーム・見るだけ）、`art/ref_game/death_poison.png`（今のゲーム・見るだけ）
- 中身：18×10 の図鑑のマス（No.2）：金魚の最後の姿の形。18×10 で見分けられるように。
- Content (EN): An 18x10 tiny zukan cell icon for 'No.2': the silhouette of the goldfish's final look, recognizable at 18x10.

#### `frozen_small` No.3 冷凍魚：図鑑の小さいカード

- 出力：`art/incoming/codex/frozen_small.png`（1 コマ × 34×28 ＝ 画像 34×28・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/small_frozen.png`（今のゲーム・見るだけ）、`art/ref_game/card_frozen.png`（今のゲーム・見るだけ）、`art/ref_game/death_frozen.png`（今のゲーム・見るだけ）
- 中身：34×28 の図鑑の小さいカード（No.3）：金魚の最後の姿だけを中央に、小さくても分かるように。
- Content (EN): A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.3': the final look of the goldfish only, centered, readable at small size.

#### `frozen_cell` No.3 冷凍魚：図鑑のマス

- 出力：`art/incoming/codex/frozen_cell.png`（1 コマ × 18×10 ＝ 画像 18×10・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/cell_frozen.png`（今のゲーム・見るだけ）、`art/ref_game/card_frozen.png`（今のゲーム・見るだけ）、`art/ref_game/death_frozen.png`（今のゲーム・見るだけ）
- 中身：18×10 の図鑑のマス（No.3）：金魚の最後の姿の形。18×10 で見分けられるように。
- Content (EN): An 18x10 tiny zukan cell icon for 'No.3': the silhouette of the goldfish's final look, recognizable at 18x10.

#### `flower_small` No.4 頭に開花：図鑑の小さいカード

- 出力：`art/incoming/codex/flower_small.png`（1 コマ × 34×28 ＝ 画像 34×28・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/small_flower.png`（今のゲーム・見るだけ）、`art/ref_game/card_flower.png`（今のゲーム・見るだけ）、`art/ref_game/death_flower.png`（今のゲーム・見るだけ）
- 中身：34×28 の図鑑の小さいカード（No.4）：金魚の最後の姿だけを中央に、小さくても分かるように。
- Content (EN): A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.4': the final look of the goldfish only, centered, readable at small size.

#### `flower_cell` No.4 頭に開花：図鑑のマス

- 出力：`art/incoming/codex/flower_cell.png`（1 コマ × 18×10 ＝ 画像 18×10・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/cell_flower.png`（今のゲーム・見るだけ）、`art/ref_game/card_flower.png`（今のゲーム・見るだけ）、`art/ref_game/death_flower.png`（今のゲーム・見るだけ）
- 中身：18×10 の図鑑のマス（No.4）：金魚の最後の姿の形。18×10 で見分けられるように。
- Content (EN): An 18x10 tiny zukan cell icon for 'No.4': the silhouette of the goldfish's final look, recognizable at 18x10.

#### `burnt_small` No.5 自分もこんがり：図鑑の小さいカード

- 出力：`art/incoming/codex/burnt_small.png`（1 コマ × 34×28 ＝ 画像 34×28・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/small_burnt.png`（今のゲーム・見るだけ）、`art/ref_game/card_burnt.png`（今のゲーム・見るだけ）、`art/ref_game/death_burnt.png`（今のゲーム・見るだけ）
- 中身：34×28 の図鑑の小さいカード（No.5）：金魚の最後の姿だけを中央に、小さくても分かるように。
- Content (EN): A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.5': the final look of the goldfish only, centered, readable at small size.

#### `burnt_cell` No.5 自分もこんがり：図鑑のマス

- 出力：`art/incoming/codex/burnt_cell.png`（1 コマ × 18×10 ＝ 画像 18×10・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/cell_burnt.png`（今のゲーム・見るだけ）、`art/ref_game/card_burnt.png`（今のゲーム・見るだけ）、`art/ref_game/death_burnt.png`（今のゲーム・見るだけ）
- 中身：18×10 の図鑑のマス（No.5）：金魚の最後の姿の形。18×10 で見分けられるように。
- Content (EN): An 18x10 tiny zukan cell icon for 'No.5': the silhouette of the goldfish's final look, recognizable at 18x10.

#### `shock_small` No.6 感電：図鑑の小さいカード

- 出力：`art/incoming/codex/shock_small.png`（1 コマ × 34×28 ＝ 画像 34×28・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/small_shock.png`（今のゲーム・見るだけ）、`art/ref_game/card_shock.png`（今のゲーム・見るだけ）、`art/ref_game/death_shock.png`（今のゲーム・見るだけ）
- 中身：34×28 の図鑑の小さいカード（No.6）：金魚の最後の姿だけを中央に、小さくても分かるように。
- Content (EN): A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.6': the final look of the goldfish only, centered, readable at small size.

#### `shock_cell` No.6 感電：図鑑のマス

- 出力：`art/incoming/codex/shock_cell.png`（1 コマ × 18×10 ＝ 画像 18×10・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/cell_shock.png`（今のゲーム・見るだけ）、`art/ref_game/card_shock.png`（今のゲーム・見るだけ）、`art/ref_game/death_shock.png`（今のゲーム・見るだけ）
- 中身：18×10 の図鑑のマス（No.6）：金魚の最後の姿の形。18×10 で見分けられるように。
- Content (EN): An 18x10 tiny zukan cell icon for 'No.6': the silhouette of the goldfish's final look, recognizable at 18x10.

#### `sucked_small` No.7 吸い込まれた：図鑑の小さいカード

- 出力：`art/incoming/codex/sucked_small.png`（1 コマ × 34×28 ＝ 画像 34×28・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/small_sucked.png`（今のゲーム・見るだけ）、`art/ref_game/card_sucked.png`（今のゲーム・見るだけ）、`art/ref_game/death_sucked.png`（今のゲーム・見るだけ）
- 中身：34×28 の図鑑の小さいカード（No.7）：金魚の最後の姿だけを中央に、小さくても分かるように。
- Content (EN): A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.7': the final look of the goldfish only, centered, readable at small size.

#### `sucked_cell` No.7 吸い込まれた：図鑑のマス

- 出力：`art/incoming/codex/sucked_cell.png`（1 コマ × 18×10 ＝ 画像 18×10・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/cell_sucked.png`（今のゲーム・見るだけ）、`art/ref_game/card_sucked.png`（今のゲーム・見るだけ）、`art/ref_game/death_sucked.png`（今のゲーム・見るだけ）
- 中身：18×10 の図鑑のマス（No.7）：金魚の最後の姿の形。18×10 で見分けられるように。
- Content (EN): An 18x10 tiny zukan cell icon for 'No.7': the silhouette of the goldfish's final look, recognizable at 18x10.

#### `overpolished_small` No.8 磨きすぎ：図鑑の小さいカード

- 出力：`art/incoming/codex/overpolished_small.png`（1 コマ × 34×28 ＝ 画像 34×28・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/05_overpolished.png`（前の絵）、`art/ref_game/small_overpolished.png`（今のゲーム・見るだけ）、`art/ref_game/card_overpolished.png`（今のゲーム・見るだけ）、`art/ref_game/death_overpolished.png`（今のゲーム・見るだけ）
- 中身：34×28 の図鑑の小さいカード（No.8）：金魚の最後の姿だけを中央に、小さくても分かるように。
- Content (EN): A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.8': the final look of the goldfish only, centered, readable at small size.

#### `overpolished_cell` No.8 磨きすぎ：図鑑のマス

- 出力：`art/incoming/codex/overpolished_cell.png`（1 コマ × 18×10 ＝ 画像 18×10・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/05_overpolished.png`（前の絵）、`art/ref_game/cell_overpolished.png`（今のゲーム・見るだけ）、`art/ref_game/card_overpolished.png`（今のゲーム・見るだけ）、`art/ref_game/death_overpolished.png`（今のゲーム・見るだけ）
- 中身：18×10 の図鑑のマス（No.8）：金魚の最後の姿の形。18×10 で見分けられるように。
- Content (EN): An 18x10 tiny zukan cell icon for 'No.8': the silhouette of the goldfish's final look, recognizable at 18x10.

#### `cat_small` No.9 猫の手だった：図鑑の小さいカード

- 出力：`art/incoming/codex/cat_small.png`（1 コマ × 34×28 ＝ 画像 34×28・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/22_cat_paw.png`（前の絵）、`art/ref_game/small_cat.png`（今のゲーム・見るだけ）、`art/ref_game/card_cat.png`（今のゲーム・見るだけ）、`art/ref_game/death_cat.png`（今のゲーム・見るだけ）
- 中身：34×28 の図鑑の小さいカード（No.9）：金魚の最後の姿だけを中央に、小さくても分かるように。
- Content (EN): A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.9': the final look of the goldfish only, centered, readable at small size.

#### `cat_cell` No.9 猫の手だった：図鑑のマス

- 出力：`art/incoming/codex/cat_cell.png`（1 コマ × 18×10 ＝ 画像 18×10・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/22_cat_paw.png`（前の絵）、`art/ref_game/cell_cat.png`（今のゲーム・見るだけ）、`art/ref_game/card_cat.png`（今のゲーム・見るだけ）、`art/ref_game/death_cat.png`（今のゲーム・見るだけ）
- 中身：18×10 の図鑑のマス（No.9）：金魚の最後の姿の形。18×10 で見分けられるように。
- Content (EN): An 18x10 tiny zukan cell icon for 'No.9': the silhouette of the goldfish's final look, recognizable at 18x10.

#### `bird_small` No.10 鳥のおやつ：図鑑の小さいカード

- 出力：`art/incoming/codex/bird_small.png`（1 コマ × 34×28 ＝ 画像 34×28・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/10_bird.png`（前の絵）、`art/ref_gpt/14_bird_carry.png`（前の絵）、`art/ref_game/small_bird.png`（今のゲーム・見るだけ）、`art/ref_game/card_bird.png`（今のゲーム・見るだけ）、`art/ref_game/death_bird.png`（今のゲーム・見るだけ）
- 中身：34×28 の図鑑の小さいカード（No.10）：金魚の最後の姿だけを中央に、小さくても分かるように。
- Content (EN): A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.10': the final look of the goldfish only, centered, readable at small size.

#### `bird_cell` No.10 鳥のおやつ：図鑑のマス

- 出力：`art/incoming/codex/bird_cell.png`（1 コマ × 18×10 ＝ 画像 18×10・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/10_bird.png`（前の絵）、`art/ref_gpt/14_bird_carry.png`（前の絵）、`art/ref_game/cell_bird.png`（今のゲーム・見るだけ）、`art/ref_game/card_bird.png`（今のゲーム・見るだけ）、`art/ref_game/death_bird.png`（今のゲーム・見るだけ）
- 中身：18×10 の図鑑のマス（No.10）：金魚の最後の姿の形。18×10 で見分けられるように。
- Content (EN): An 18x10 tiny zukan cell icon for 'No.10': the silhouette of the goldfish's final look, recognizable at 18x10.

#### `dizzy_small` No.11 回りすぎ：図鑑の小さいカード

- 出力：`art/incoming/codex/dizzy_small.png`（1 コマ × 34×28 ＝ 画像 34×28・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/small_dizzy.png`（今のゲーム・見るだけ）、`art/ref_game/card_dizzy.png`（今のゲーム・見るだけ）、`art/ref_game/death_dizzy.png`（今のゲーム・見るだけ）
- 中身：34×28 の図鑑の小さいカード（No.11）：金魚の最後の姿だけを中央に、小さくても分かるように。
- Content (EN): A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.11': the final look of the goldfish only, centered, readable at small size.

#### `dizzy_cell` No.11 回りすぎ：図鑑のマス

- 出力：`art/incoming/codex/dizzy_cell.png`（1 コマ × 18×10 ＝ 画像 18×10・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/cell_dizzy.png`（今のゲーム・見るだけ）、`art/ref_game/card_dizzy.png`（今のゲーム・見るだけ）、`art/ref_game/death_dizzy.png`（今のゲーム・見るだけ）
- 中身：18×10 の図鑑のマス（No.11）：金魚の最後の姿の形。18×10 で見分けられるように。
- Content (EN): An 18x10 tiny zukan cell icon for 'No.11': the silhouette of the goldfish's final look, recognizable at 18x10.

#### `bubblegone_small` No.12 泡と消えた：図鑑の小さいカード

- 出力：`art/incoming/codex/bubblegone_small.png`（1 コマ × 34×28 ＝ 画像 34×28・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/small_bubblegone.png`（今のゲーム・見るだけ）、`art/ref_game/card_bubblegone.png`（今のゲーム・見るだけ）、`art/ref_game/death_bubblegone.png`（今のゲーム・見るだけ）
- 中身：34×28 の図鑑の小さいカード（No.12）：金魚の最後の姿だけを中央に、小さくても分かるように。
- Content (EN): A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.12': the final look of the goldfish only, centered, readable at small size.

#### `bubblegone_cell` No.12 泡と消えた：図鑑のマス

- 出力：`art/incoming/codex/bubblegone_cell.png`（1 コマ × 18×10 ＝ 画像 18×10・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/cell_bubblegone.png`（今のゲーム・見るだけ）、`art/ref_game/card_bubblegone.png`（今のゲーム・見るだけ）、`art/ref_game/death_bubblegone.png`（今のゲーム・見るだけ）
- 中身：18×10 の図鑑のマス（No.12）：金魚の最後の姿の形。18×10 で見分けられるように。
- Content (EN): An 18x10 tiny zukan cell icon for 'No.12': the silhouette of the goldfish's final look, recognizable at 18x10.

#### `floataway_small` No.13 浮いたまま：図鑑の小さいカード

- 出力：`art/incoming/codex/floataway_small.png`（1 コマ × 34×28 ＝ 画像 34×28・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/small_floataway.png`（今のゲーム・見るだけ）、`art/ref_game/card_floataway.png`（今のゲーム・見るだけ）、`art/ref_game/death_floataway.png`（今のゲーム・見るだけ）
- 中身：34×28 の図鑑の小さいカード（No.13）：金魚の最後の姿だけを中央に、小さくても分かるように。
- Content (EN): A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.13': the final look of the goldfish only, centered, readable at small size.

#### `floataway_cell` No.13 浮いたまま：図鑑のマス

- 出力：`art/incoming/codex/floataway_cell.png`（1 コマ × 18×10 ＝ 画像 18×10・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/cell_floataway.png`（今のゲーム・見るだけ）、`art/ref_game/card_floataway.png`（今のゲーム・見るだけ）、`art/ref_game/death_floataway.png`（今のゲーム・見るだけ）
- 中身：18×10 の図鑑のマス（No.13）：金魚の最後の姿の形。18×10 で見分けられるように。
- Content (EN): An 18x10 tiny zukan cell icon for 'No.13': the silhouette of the goldfish's final look, recognizable at 18x10.

#### `netted_small` No.14 すくえちゃった：図鑑の小さいカード

- 出力：`art/incoming/codex/netted_small.png`（1 コマ × 34×28 ＝ 画像 34×28・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/small_netted.png`（今のゲーム・見るだけ）、`art/ref_game/card_netted.png`（今のゲーム・見るだけ）、`art/ref_game/death_netted.png`（今のゲーム・見るだけ）
- 中身：34×28 の図鑑の小さいカード（No.14）：金魚の最後の姿だけを中央に、小さくても分かるように。
- Content (EN): A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.14': the final look of the goldfish only, centered, readable at small size.

#### `netted_cell` No.14 すくえちゃった：図鑑のマス

- 出力：`art/incoming/codex/netted_cell.png`（1 コマ × 18×10 ＝ 画像 18×10・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/cell_netted.png`（今のゲーム・見るだけ）、`art/ref_game/card_netted.png`（今のゲーム・見るだけ）、`art/ref_game/death_netted.png`（今のゲーム・見るだけ）
- 中身：18×10 の図鑑のマス（No.14）：金魚の最後の姿の形。18×10 で見分けられるように。
- Content (EN): An 18x10 tiny zukan cell icon for 'No.14': the silhouette of the goldfish's final look, recognizable at 18x10.

#### `stuck_small` No.15 ガラスに刺さった：図鑑の小さいカード

- 出力：`art/incoming/codex/stuck_small.png`（1 コマ × 34×28 ＝ 画像 34×28・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/small_stuck.png`（今のゲーム・見るだけ）、`art/ref_game/card_stuck.png`（今のゲーム・見るだけ）、`art/ref_game/death_stuck.png`（今のゲーム・見るだけ）
- 中身：34×28 の図鑑の小さいカード（No.15）：金魚の最後の姿だけを中央に、小さくても分かるように。
- Content (EN): A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.15': the final look of the goldfish only, centered, readable at small size.

#### `stuck_cell` No.15 ガラスに刺さった：図鑑のマス

- 出力：`art/incoming/codex/stuck_cell.png`（1 コマ × 18×10 ＝ 画像 18×10・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/cell_stuck.png`（今のゲーム・見るだけ）、`art/ref_game/card_stuck.png`（今のゲーム・見るだけ）、`art/ref_game/death_stuck.png`（今のゲーム・見るだけ）
- 中身：18×10 の図鑑のマス（No.15）：金魚の最後の姿の形。18×10 で見分けられるように。
- Content (EN): An 18x10 tiny zukan cell icon for 'No.15': the silhouette of the goldfish's final look, recognizable at 18x10.

#### `knotted_small` No.16 結んじゃった：図鑑の小さいカード

- 出力：`art/incoming/codex/knotted_small.png`（1 コマ × 34×28 ＝ 画像 34×28・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/small_knotted.png`（今のゲーム・見るだけ）、`art/ref_game/card_knotted.png`（今のゲーム・見るだけ）、`art/ref_game/death_knotted.png`（今のゲーム・見るだけ）
- 中身：34×28 の図鑑の小さいカード（No.16）：金魚の最後の姿だけを中央に、小さくても分かるように。
- Content (EN): A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.16': the final look of the goldfish only, centered, readable at small size.

#### `knotted_cell` No.16 結んじゃった：図鑑のマス

- 出力：`art/incoming/codex/knotted_cell.png`（1 コマ × 18×10 ＝ 画像 18×10・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/cell_knotted.png`（今のゲーム・見るだけ）、`art/ref_game/card_knotted.png`（今のゲーム・見るだけ）、`art/ref_game/death_knotted.png`（今のゲーム・見るだけ）
- 中身：18×10 の図鑑のマス（No.16）：金魚の最後の姿の形。18×10 で見分けられるように。
- Content (EN): An 18x10 tiny zukan cell icon for 'No.16': the silhouette of the goldfish's final look, recognizable at 18x10.

#### `flat_small` No.17 ぺらぺら：図鑑の小さいカード

- 出力：`art/incoming/codex/flat_small.png`（1 コマ × 34×28 ＝ 画像 34×28・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/small_flat.png`（今のゲーム・見るだけ）、`art/ref_game/card_flat.png`（今のゲーム・見るだけ）、`art/ref_game/death_flat.png`（今のゲーム・見るだけ）
- 中身：34×28 の図鑑の小さいカード（No.17）：金魚の最後の姿だけを中央に、小さくても分かるように。
- Content (EN): A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.17': the final look of the goldfish only, centered, readable at small size.

#### `flat_cell` No.17 ぺらぺら：図鑑のマス

- 出力：`art/incoming/codex/flat_cell.png`（1 コマ × 18×10 ＝ 画像 18×10・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/cell_flat.png`（今のゲーム・見るだけ）、`art/ref_game/card_flat.png`（今のゲーム・見るだけ）、`art/ref_game/death_flat.png`（今のゲーム・見るだけ）
- 中身：18×10 の図鑑のマス（No.17）：金魚の最後の姿の形。18×10 で見分けられるように。
- Content (EN): An 18x10 tiny zukan cell icon for 'No.17': the silhouette of the goldfish's final look, recognizable at 18x10.

#### `nowake_small` No.18 起きなかった：図鑑の小さいカード

- 出力：`art/incoming/codex/nowake_small.png`（1 コマ × 34×28 ＝ 画像 34×28・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/small_nowake.png`（今のゲーム・見るだけ）、`art/ref_game/card_nowake.png`（今のゲーム・見るだけ）、`art/ref_game/death_nowake.png`（今のゲーム・見るだけ）
- 中身：34×28 の図鑑の小さいカード（No.18）：金魚の最後の姿だけを中央に、小さくても分かるように。
- Content (EN): A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.18': the final look of the goldfish only, centered, readable at small size.

#### `nowake_cell` No.18 起きなかった：図鑑のマス

- 出力：`art/incoming/codex/nowake_cell.png`（1 コマ × 18×10 ＝ 画像 18×10・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/cell_nowake.png`（今のゲーム・見るだけ）、`art/ref_game/card_nowake.png`（今のゲーム・見るだけ）、`art/ref_game/death_nowake.png`（今のゲーム・見るだけ）
- 中身：18×10 の図鑑のマス（No.18）：金魚の最後の姿の形。18×10 で見分けられるように。
- Content (EN): An 18x10 tiny zukan cell icon for 'No.18': the silhouette of the goldfish's final look, recognizable at 18x10.

#### `jumpout_small` No.19 飛び出した：図鑑の小さいカード

- 出力：`art/incoming/codex/jumpout_small.png`（1 コマ × 34×28 ＝ 画像 34×28・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/small_jumpout.png`（今のゲーム・見るだけ）、`art/ref_game/card_jumpout.png`（今のゲーム・見るだけ）、`art/ref_game/death_jumpout.png`（今のゲーム・見るだけ）
- 中身：34×28 の図鑑の小さいカード（No.19）：金魚の最後の姿だけを中央に、小さくても分かるように。
- Content (EN): A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.19': the final look of the goldfish only, centered, readable at small size.

#### `jumpout_cell` No.19 飛び出した：図鑑のマス

- 出力：`art/incoming/codex/jumpout_cell.png`（1 コマ × 18×10 ＝ 画像 18×10・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/cell_jumpout.png`（今のゲーム・見るだけ）、`art/ref_game/card_jumpout.png`（今のゲーム・見るだけ）、`art/ref_game/death_jumpout.png`（今のゲーム・見るだけ）
- 中身：18×10 の図鑑のマス（No.19）：金魚の最後の姿の形。18×10 で見分けられるように。
- Content (EN): An 18x10 tiny zukan cell icon for 'No.19': the silhouette of the goldfish's final look, recognizable at 18x10.

#### `abducted_small` No.20 宇宙人にさらわれた：図鑑の小さいカード

- 出力：`art/incoming/codex/abducted_small.png`（1 コマ × 34×28 ＝ 画像 34×28・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/small_abducted.png`（今のゲーム・見るだけ）、`art/ref_game/card_abducted.png`（今のゲーム・見るだけ）、`art/ref_game/death_abducted.png`（今のゲーム・見るだけ）
- 中身：34×28 の図鑑の小さいカード（No.20）：金魚の最後の姿だけを中央に、小さくても分かるように。
- Content (EN): A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.20': the final look of the goldfish only, centered, readable at small size.

#### `abducted_cell` No.20 宇宙人にさらわれた：図鑑のマス

- 出力：`art/incoming/codex/abducted_cell.png`（1 コマ × 18×10 ＝ 画像 18×10・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/cell_abducted.png`（今のゲーム・見るだけ）、`art/ref_game/card_abducted.png`（今のゲーム・見るだけ）、`art/ref_game/death_abducted.png`（今のゲーム・見るだけ）
- 中身：18×10 の図鑑のマス（No.20）：金魚の最後の姿の形。18×10 で見分けられるように。
- Content (EN): An 18x10 tiny zukan cell icon for 'No.20': the silhouette of the goldfish's final look, recognizable at 18x10.

#### `sushi_small` No.21 寿司にされた：図鑑の小さいカード

- 出力：`art/incoming/codex/sushi_small.png`（1 コマ × 34×28 ＝ 画像 34×28・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/07_sushi.png`（前の絵）、`art/ref_game/small_sushi.png`（今のゲーム・見るだけ）、`art/ref_game/card_sushi.png`（今のゲーム・見るだけ）、`art/ref_game/death_sushi.png`（今のゲーム・見るだけ）
- 中身：34×28 の図鑑の小さいカード（No.21）：金魚の最後の姿だけを中央に、小さくても分かるように。
- Content (EN): A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.21': the final look of the goldfish only, centered, readable at small size.

#### `sushi_cell` No.21 寿司にされた：図鑑のマス

- 出力：`art/incoming/codex/sushi_cell.png`（1 コマ × 18×10 ＝ 画像 18×10・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/07_sushi.png`（前の絵）、`art/ref_game/cell_sushi.png`（今のゲーム・見るだけ）、`art/ref_game/card_sushi.png`（今のゲーム・見るだけ）、`art/ref_game/death_sushi.png`（今のゲーム・見るだけ）
- 中身：18×10 の図鑑のマス（No.21）：金魚の最後の姿の形。18×10 で見分けられるように。
- Content (EN): An 18x10 tiny zukan cell icon for 'No.21': the silhouette of the goldfish's final look, recognizable at 18x10.

#### `meteor_small` No.22 隕石直撃：図鑑の小さいカード

- 出力：`art/incoming/codex/meteor_small.png`（1 コマ × 34×28 ＝ 画像 34×28・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/small_meteor.png`（今のゲーム・見るだけ）、`art/ref_game/card_meteor.png`（今のゲーム・見るだけ）、`art/ref_game/death_meteor.png`（今のゲーム・見るだけ）
- 中身：34×28 の図鑑の小さいカード（No.22）：金魚の最後の姿だけを中央に、小さくても分かるように。
- Content (EN): A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.22': the final look of the goldfish only, centered, readable at small size.

#### `meteor_cell` No.22 隕石直撃：図鑑のマス

- 出力：`art/incoming/codex/meteor_cell.png`（1 コマ × 18×10 ＝ 画像 18×10・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/cell_meteor.png`（今のゲーム・見るだけ）、`art/ref_game/card_meteor.png`（今のゲーム・見るだけ）、`art/ref_game/death_meteor.png`（今のゲーム・見るだけ）
- 中身：18×10 の図鑑のマス（No.22）：金魚の最後の姿の形。18×10 で見分けられるように。
- Content (EN): An 18x10 tiny zukan cell icon for 'No.22': the silhouette of the goldfish's final look, recognizable at 18x10.

#### `possessed_small` No.23 おばけになった：図鑑の小さいカード

- 出力：`art/incoming/codex/possessed_small.png`（1 コマ × 34×28 ＝ 画像 34×28・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/17_possessed.png`（前の絵）、`art/ref_gpt/29_possessed_end.png`（前の絵）、`art/ref_game/small_possessed.png`（今のゲーム・見るだけ）、`art/ref_game/card_possessed.png`（今のゲーム・見るだけ）、`art/ref_game/death_possessed.png`（今のゲーム・見るだけ）
- 中身：34×28 の図鑑の小さいカード（No.23）：金魚の最後の姿だけを中央に、小さくても分かるように。
- Content (EN): A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.23': the final look of the goldfish only, centered, readable at small size.

#### `possessed_cell` No.23 おばけになった：図鑑のマス

- 出力：`art/incoming/codex/possessed_cell.png`（1 コマ × 18×10 ＝ 画像 18×10・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/17_possessed.png`（前の絵）、`art/ref_gpt/29_possessed_end.png`（前の絵）、`art/ref_game/cell_possessed.png`（今のゲーム・見るだけ）、`art/ref_game/card_possessed.png`（今のゲーム・見るだけ）、`art/ref_game/death_possessed.png`（今のゲーム・見るだけ）
- 中身：18×10 の図鑑のマス（No.23）：金魚の最後の姿の形。18×10 で見分けられるように。
- Content (EN): An 18x10 tiny zukan cell icon for 'No.23': the silhouette of the goldfish's final look, recognizable at 18x10.

#### `fished_small` No.24 釣られた：図鑑の小さいカード

- 出力：`art/incoming/codex/fished_small.png`（1 コマ × 34×28 ＝ 画像 34×28・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/small_fished.png`（今のゲーム・見るだけ）、`art/ref_game/card_fished.png`（今のゲーム・見るだけ）、`art/ref_game/death_fished.png`（今のゲーム・見るだけ）
- 中身：34×28 の図鑑の小さいカード（No.24）：金魚の最後の姿だけを中央に、小さくても分かるように。
- Content (EN): A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.24': the final look of the goldfish only, centered, readable at small size.

#### `fished_cell` No.24 釣られた：図鑑のマス

- 出力：`art/incoming/codex/fished_cell.png`（1 コマ × 18×10 ＝ 画像 18×10・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/cell_fished.png`（今のゲーム・見るだけ）、`art/ref_game/card_fished.png`（今のゲーム・見るだけ）、`art/ref_game/death_fished.png`（今のゲーム・見るだけ）
- 中身：18×10 の図鑑のマス（No.24）：金魚の最後の姿の形。18×10 で見分けられるように。
- Content (EN): An 18x10 tiny zukan cell icon for 'No.24': the silhouette of the goldfish's final look, recognizable at 18x10.

#### `boiled_small` No.25 のぼせた：図鑑の小さいカード

- 出力：`art/incoming/codex/boiled_small.png`（1 コマ × 34×28 ＝ 画像 34×28・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/small_boiled.png`（今のゲーム・見るだけ）、`art/ref_game/card_boiled.png`（今のゲーム・見るだけ）、`art/ref_game/death_boiled.png`（今のゲーム・見るだけ）
- 中身：34×28 の図鑑の小さいカード（No.25）：金魚の最後の姿だけを中央に、小さくても分かるように。
- Content (EN): A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.25': the final look of the goldfish only, centered, readable at small size.

#### `boiled_cell` No.25 のぼせた：図鑑のマス

- 出力：`art/incoming/codex/boiled_cell.png`（1 コマ × 18×10 ＝ 画像 18×10・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/cell_boiled.png`（今のゲーム・見るだけ）、`art/ref_game/card_boiled.png`（今のゲーム・見るだけ）、`art/ref_game/death_boiled.png`（今のゲーム・見るだけ）
- 中身：18×10 の図鑑のマス（No.25）：金魚の最後の姿の形。18×10 で見分けられるように。
- Content (EN): An 18x10 tiny zukan cell icon for 'No.25': the silhouette of the goldfish's final look, recognizable at 18x10.

#### `photo_small` No.26 写真になった：図鑑の小さいカード

- 出力：`art/incoming/codex/photo_small.png`（1 コマ × 34×28 ＝ 画像 34×28・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/small_photo.png`（今のゲーム・見るだけ）、`art/ref_game/card_photo.png`（今のゲーム・見るだけ）、`art/ref_game/death_photo.png`（今のゲーム・見るだけ）
- 中身：34×28 の図鑑の小さいカード（No.26）：金魚の最後の姿だけを中央に、小さくても分かるように。
- Content (EN): A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.26': the final look of the goldfish only, centered, readable at small size.

#### `photo_cell` No.26 写真になった：図鑑のマス

- 出力：`art/incoming/codex/photo_cell.png`（1 コマ × 18×10 ＝ 画像 18×10・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/cell_photo.png`（今のゲーム・見るだけ）、`art/ref_game/card_photo.png`（今のゲーム・見るだけ）、`art/ref_game/death_photo.png`（今のゲーム・見るだけ）
- 中身：18×10 の図鑑のマス（No.26）：金魚の最後の姿の形。18×10 で見分けられるように。
- Content (EN): An 18x10 tiny zukan cell icon for 'No.26': the silhouette of the goldfish's final look, recognizable at 18x10.

#### `pigeon_small` No.27 ハトにされた：図鑑の小さいカード

- 出力：`art/incoming/codex/pigeon_small.png`（1 コマ × 34×28 ＝ 画像 34×28・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/08_pigeon.png`（前の絵）、`art/ref_game/small_pigeon.png`（今のゲーム・見るだけ）、`art/ref_game/card_pigeon.png`（今のゲーム・見るだけ）、`art/ref_game/death_pigeon.png`（今のゲーム・見るだけ）
- 中身：34×28 の図鑑の小さいカード（No.27）：金魚の最後の姿だけを中央に、小さくても分かるように。
- Content (EN): A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.27': the final look of the goldfish only, centered, readable at small size.

#### `pigeon_cell` No.27 ハトにされた：図鑑のマス

- 出力：`art/incoming/codex/pigeon_cell.png`（1 コマ × 18×10 ＝ 画像 18×10・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/08_pigeon.png`（前の絵）、`art/ref_game/cell_pigeon.png`（今のゲーム・見るだけ）、`art/ref_game/card_pigeon.png`（今のゲーム・見るだけ）、`art/ref_game/death_pigeon.png`（今のゲーム・見るだけ）
- 中身：18×10 の図鑑のマス（No.27）：金魚の最後の姿の形。18×10 で見分けられるように。
- Content (EN): An 18x10 tiny zukan cell icon for 'No.27': the silhouette of the goldfish's final look, recognizable at 18x10.

#### `haircut_small` No.28 散髪されすぎ：図鑑の小さいカード

- 出力：`art/incoming/codex/haircut_small.png`（1 コマ × 34×28 ＝ 画像 34×28・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/small_haircut.png`（今のゲーム・見るだけ）、`art/ref_game/card_haircut.png`（今のゲーム・見るだけ）、`art/ref_game/death_haircut.png`（今のゲーム・見るだけ）
- 中身：34×28 の図鑑の小さいカード（No.28）：金魚の最後の姿だけを中央に、小さくても分かるように。
- Content (EN): A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.28': the final look of the goldfish only, centered, readable at small size.

#### `haircut_cell` No.28 散髪されすぎ：図鑑のマス

- 出力：`art/incoming/codex/haircut_cell.png`（1 コマ × 18×10 ＝ 画像 18×10・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/cell_haircut.png`（今のゲーム・見るだけ）、`art/ref_game/card_haircut.png`（今のゲーム・見るだけ）、`art/ref_game/death_haircut.png`（今のゲーム・見るだけ）
- 中身：18×10 の図鑑のマス（No.28）：金魚の最後の姿の形。18×10 で見分けられるように。
- Content (EN): An 18x10 tiny zukan cell icon for 'No.28': the silhouette of the goldfish's final look, recognizable at 18x10.

#### `squashed_small` No.29 カメにつぶされた：図鑑の小さいカード

- 出力：`art/incoming/codex/squashed_small.png`（1 コマ × 34×28 ＝ 画像 34×28・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/small_squashed.png`（今のゲーム・見るだけ）、`art/ref_game/card_squashed.png`（今のゲーム・見るだけ）、`art/ref_game/death_squashed.png`（今のゲーム・見るだけ）
- 中身：34×28 の図鑑の小さいカード（No.29）：金魚の最後の姿だけを中央に、小さくても分かるように。
- Content (EN): A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.29': the final look of the goldfish only, centered, readable at small size.

#### `squashed_cell` No.29 カメにつぶされた：図鑑のマス

- 出力：`art/incoming/codex/squashed_cell.png`（1 コマ × 18×10 ＝ 画像 18×10・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/cell_squashed.png`（今のゲーム・見るだけ）、`art/ref_game/card_squashed.png`（今のゲーム・見るだけ）、`art/ref_game/death_squashed.png`（今のゲーム・見るだけ）
- 中身：18×10 の図鑑のマス（No.29）：金魚の最後の姿の形。18×10 で見分けられるように。
- Content (EN): An 18x10 tiny zukan cell icon for 'No.29': the silhouette of the goldfish's final look, recognizable at 18x10.

#### `loach_small` No.30 まねして抜けなくなった：図鑑の小さいカード

- 出力：`art/incoming/codex/loach_small.png`（1 コマ × 34×28 ＝ 画像 34×28・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/23_loach.png`（前の絵）、`art/ref_game/small_loach.png`（今のゲーム・見るだけ）、`art/ref_game/card_loach.png`（今のゲーム・見るだけ）、`art/ref_game/death_loach.png`（今のゲーム・見るだけ）
- 中身：34×28 の図鑑の小さいカード（No.30）：金魚の最後の姿だけを中央に、小さくても分かるように。
- Content (EN): A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.30': the final look of the goldfish only, centered, readable at small size.

#### `loach_cell` No.30 まねして抜けなくなった：図鑑のマス

- 出力：`art/incoming/codex/loach_cell.png`（1 コマ × 18×10 ＝ 画像 18×10・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/23_loach.png`（前の絵）、`art/ref_game/cell_loach.png`（今のゲーム・見るだけ）、`art/ref_game/card_loach.png`（今のゲーム・見るだけ）、`art/ref_game/death_loach.png`（今のゲーム・見るだけ）
- 中身：18×10 の図鑑のマス（No.30）：金魚の最後の姿の形。18×10 で見分けられるように。
- Content (EN): An 18x10 tiny zukan cell icon for 'No.30': the silhouette of the goldfish's final look, recognizable at 18x10.

#### `catfish_small` No.31 ナマズにのまれた：図鑑の小さいカード

- 出力：`art/incoming/codex/catfish_small.png`（1 コマ × 34×28 ＝ 画像 34×28・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/12_catfish_open.png`（前の絵）、`art/ref_gpt/15_catfish.png`（前の絵）、`art/ref_game/small_catfish.png`（今のゲーム・見るだけ）、`art/ref_game/card_catfish.png`（今のゲーム・見るだけ）、`art/ref_game/death_catfish.png`（今のゲーム・見るだけ）
- 中身：34×28 の図鑑の小さいカード（No.31）：金魚の最後の姿だけを中央に、小さくても分かるように。
- Content (EN): A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.31': the final look of the goldfish only, centered, readable at small size.

#### `catfish_cell` No.31 ナマズにのまれた：図鑑のマス

- 出力：`art/incoming/codex/catfish_cell.png`（1 コマ × 18×10 ＝ 画像 18×10・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/12_catfish_open.png`（前の絵）、`art/ref_gpt/15_catfish.png`（前の絵）、`art/ref_game/cell_catfish.png`（今のゲーム・見るだけ）、`art/ref_game/card_catfish.png`（今のゲーム・見るだけ）、`art/ref_game/death_catfish.png`（今のゲーム・見るだけ）
- 中身：18×10 の図鑑のマス（No.31）：金魚の最後の姿の形。18×10 で見分けられるように。
- Content (EN): An 18x10 tiny zukan cell icon for 'No.31': the silhouette of the goldfish's final look, recognizable at 18x10.

#### `kicked_small` No.32 エビにけられた：図鑑の小さいカード

- 出力：`art/incoming/codex/kicked_small.png`（1 コマ × 34×28 ＝ 画像 34×28・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/small_kicked.png`（今のゲーム・見るだけ）、`art/ref_game/card_kicked.png`（今のゲーム・見るだけ）、`art/ref_game/death_kicked.png`（今のゲーム・見るだけ）
- 中身：34×28 の図鑑の小さいカード（No.32）：金魚の最後の姿だけを中央に、小さくても分かるように。
- Content (EN): A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.32': the final look of the goldfish only, centered, readable at small size.

#### `kicked_cell` No.32 エビにけられた：図鑑のマス

- 出力：`art/incoming/codex/kicked_cell.png`（1 コマ × 18×10 ＝ 画像 18×10・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/cell_kicked.png`（今のゲーム・見るだけ）、`art/ref_game/card_kicked.png`（今のゲーム・見るだけ）、`art/ref_game/death_kicked.png`（今のゲーム・見るだけ）
- 中身：18×10 の図鑑のマス（No.32）：金魚の最後の姿の形。18×10 で見分けられるように。
- Content (EN): An 18x10 tiny zukan cell icon for 'No.32': the silhouette of the goldfish's final look, recognizable at 18x10.

#### `bug_small` No.33 バグった：図鑑の小さいカード

- 出力：`art/incoming/codex/bug_small.png`（1 コマ × 34×28 ＝ 画像 34×28・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/small_bug.png`（今のゲーム・見るだけ）、`art/ref_game/card_bug.png`（今のゲーム・見るだけ）、`art/ref_game/death_bug.png`（今のゲーム・見るだけ）
- 中身：34×28 の図鑑の小さいカード（No.33）：金魚の最後の姿だけを中央に、小さくても分かるように。
- Content (EN): A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.33': the final look of the goldfish only, centered, readable at small size.

#### `bug_cell` No.33 バグった：図鑑のマス

- 出力：`art/incoming/codex/bug_cell.png`（1 コマ × 18×10 ＝ 画像 18×10・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/cell_bug.png`（今のゲーム・見るだけ）、`art/ref_game/card_bug.png`（今のゲーム・見るだけ）、`art/ref_game/death_bug.png`（今のゲーム・見るだけ）
- 中身：18×10 の図鑑のマス（No.33）：金魚の最後の姿の形。18×10 で見分けられるように。
- Content (EN): An 18x10 tiny zukan cell icon for 'No.33': the silhouette of the goldfish's final look, recognizable at 18x10.

#### `duck_small` No.34 アヒルに交代：図鑑の小さいカード

- 出力：`art/incoming/codex/duck_small.png`（1 コマ × 34×28 ＝ 画像 34×28・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/small_duck.png`（今のゲーム・見るだけ）、`art/ref_game/card_duck.png`（今のゲーム・見るだけ）、`art/ref_game/death_duck.png`（今のゲーム・見るだけ）
- 中身：34×28 の図鑑の小さいカード（No.34）：金魚の最後の姿だけを中央に、小さくても分かるように。
- Content (EN): A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.34': the final look of the goldfish only, centered, readable at small size.

#### `duck_cell` No.34 アヒルに交代：図鑑のマス

- 出力：`art/incoming/codex/duck_cell.png`（1 コマ × 18×10 ＝ 画像 18×10・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/cell_duck.png`（今のゲーム・見るだけ）、`art/ref_game/card_duck.png`（今のゲーム・見るだけ）、`art/ref_game/death_duck.png`（今のゲーム・見るだけ）
- 中身：18×10 の図鑑のマス（No.34）：金魚の最後の姿の形。18×10 で見分けられるように。
- Content (EN): An 18x10 tiny zukan cell icon for 'No.34': the silhouette of the goldfish's final look, recognizable at 18x10.

#### `moss_small` No.35 コケまみれ：図鑑の小さいカード

- 出力：`art/incoming/codex/moss_small.png`（1 コマ × 34×28 ＝ 画像 34×28・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_moss.png`（今のゲーム・見るだけ）
- 中身：34×28 の図鑑の小さいカード（No.35）：金魚の最後の姿だけを中央に、小さくても分かるように。
- Content (EN): A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.35': the final look of the goldfish only, centered, readable at small size.

#### `moss_cell` No.35 コケまみれ：図鑑のマス

- 出力：`art/incoming/codex/moss_cell.png`（1 コマ × 18×10 ＝ 画像 18×10・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_moss.png`（今のゲーム・見るだけ）
- 中身：18×10 の図鑑のマス（No.35）：金魚の最後の姿の形。18×10 で見分けられるように。
- Content (EN): An 18x10 tiny zukan cell icon for 'No.35': the silhouette of the goldfish's final look, recognizable at 18x10.

#### `stone_small` No.36 緊張で石化：図鑑の小さいカード

- 出力：`art/incoming/codex/stone_small.png`（1 コマ × 34×28 ＝ 画像 34×28・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/06_stone.png`（前の絵）、`art/ref_game/death_stone.png`（今のゲーム・見るだけ）
- 中身：34×28 の図鑑の小さいカード（No.36）：金魚の最後の姿だけを中央に、小さくても分かるように。
- Content (EN): A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.36': the final look of the goldfish only, centered, readable at small size.

#### `stone_cell` No.36 緊張で石化：図鑑のマス

- 出力：`art/incoming/codex/stone_cell.png`（1 コマ × 18×10 ＝ 画像 18×10・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/06_stone.png`（前の絵）、`art/ref_game/death_stone.png`（今のゲーム・見るだけ）
- 中身：18×10 の図鑑のマス（No.36）：金魚の最後の姿の形。18×10 で見分けられるように。
- Content (EN): An 18x10 tiny zukan cell icon for 'No.36': the silhouette of the goldfish's final look, recognizable at 18x10.

#### `split_small` No.37 分裂失敗：図鑑の小さいカード

- 出力：`art/incoming/codex/split_small.png`（1 コマ × 34×28 ＝ 画像 34×28・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/21_split.png`（前の絵）、`art/ref_gpt/25_split_end.png`（前の絵）、`art/ref_game/death_split.png`（今のゲーム・見るだけ）
- 中身：34×28 の図鑑の小さいカード（No.37）：金魚の最後の姿だけを中央に、小さくても分かるように。
- Content (EN): A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.37': the final look of the goldfish only, centered, readable at small size.

#### `split_cell` No.37 分裂失敗：図鑑のマス

- 出力：`art/incoming/codex/split_cell.png`（1 コマ × 18×10 ＝ 画像 18×10・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/21_split.png`（前の絵）、`art/ref_gpt/25_split_end.png`（前の絵）、`art/ref_game/death_split.png`（今のゲーム・見るだけ）
- 中身：18×10 の図鑑のマス（No.37）：金魚の最後の姿の形。18×10 で見分けられるように。
- Content (EN): An 18x10 tiny zukan cell icon for 'No.37': the silhouette of the goldfish's final look, recognizable at 18x10.

#### `skeleton_small` No.38 空腹でスケルトン：図鑑の小さいカード

- 出力：`art/incoming/codex/skeleton_small.png`（1 コマ × 34×28 ＝ 画像 34×28・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/28_skeleton.png`（前の絵）、`art/ref_game/death_skeleton.png`（今のゲーム・見るだけ）
- 中身：34×28 の図鑑の小さいカード（No.38）：金魚の最後の姿だけを中央に、小さくても分かるように。
- Content (EN): A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.38': the final look of the goldfish only, centered, readable at small size.

#### `skeleton_cell` No.38 空腹でスケルトン：図鑑のマス

- 出力：`art/incoming/codex/skeleton_cell.png`（1 コマ × 18×10 ＝ 画像 18×10・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/28_skeleton.png`（前の絵）、`art/ref_game/death_skeleton.png`（今のゲーム・見るだけ）
- 中身：18×10 の図鑑のマス（No.38）：金魚の最後の姿の形。18×10 で見分けられるように。
- Content (EN): An 18x10 tiny zukan cell icon for 'No.38': the silhouette of the goldfish's final look, recognizable at 18x10.

#### `overeat_small` No.39 食べすぎ：図鑑の小さいカード

- 出力：`art/incoming/codex/overeat_small.png`（1 コマ × 34×28 ＝ 画像 34×28・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/20_overeat.png`（前の絵）、`art/ref_gpt/16_overeat_puff.png`（前の絵）、`art/ref_gpt/24_overeat_end.png`（前の絵）、`art/ref_game/death_overeat.png`（今のゲーム・見るだけ）
- 中身：34×28 の図鑑の小さいカード（No.39）：金魚の最後の姿だけを中央に、小さくても分かるように。
- Content (EN): A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.39': the final look of the goldfish only, centered, readable at small size.

#### `overeat_cell` No.39 食べすぎ：図鑑のマス

- 出力：`art/incoming/codex/overeat_cell.png`（1 コマ × 18×10 ＝ 画像 18×10・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/20_overeat.png`（前の絵）、`art/ref_gpt/16_overeat_puff.png`（前の絵）、`art/ref_gpt/24_overeat_end.png`（前の絵）、`art/ref_game/death_overeat.png`（今のゲーム・見るだけ）
- 中身：18×10 の図鑑のマス（No.39）：金魚の最後の姿の形。18×10 で見分けられるように。
- Content (EN): An 18x10 tiny zukan cell icon for 'No.39': the silhouette of the goldfish's final look, recognizable at 18x10.

#### `fishman_small` No.40 魚人なのに溺死：図鑑の小さいカード

- 出力：`art/incoming/codex/fishman_small.png`（1 コマ × 34×28 ＝ 画像 34×28・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/18_fishman.png`（前の絵）、`art/ref_gpt/27_fishman_end.png`（前の絵）、`art/ref_game/death_fishman.png`（今のゲーム・見るだけ）
- 中身：34×28 の図鑑の小さいカード（No.40）：金魚の最後の姿だけを中央に、小さくても分かるように。
- Content (EN): A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.40': the final look of the goldfish only, centered, readable at small size.

#### `fishman_cell` No.40 魚人なのに溺死：図鑑のマス

- 出力：`art/incoming/codex/fishman_cell.png`（1 コマ × 18×10 ＝ 画像 18×10・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/18_fishman.png`（前の絵）、`art/ref_gpt/27_fishman_end.png`（前の絵）、`art/ref_game/death_fishman.png`（今のゲーム・見るだけ）
- 中身：18×10 の図鑑のマス（No.40）：金魚の最後の姿の形。18×10 で見分けられるように。
- Content (EN): An 18x10 tiny zukan cell icon for 'No.40': the silhouette of the goldfish's final look, recognizable at 18x10.

#### `oldage_small` No.41 大往生：図鑑の小さいカード

- 出力：`art/incoming/codex/oldage_small.png`（1 コマ × 34×28 ＝ 画像 34×28・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/09_oldage.png`（前の絵）、`art/ref_game/death_oldage.png`（今のゲーム・見るだけ）
- 中身：34×28 の図鑑の小さいカード（No.41）：金魚の最後の姿だけを中央に、小さくても分かるように。
- Content (EN): A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.41': the final look of the goldfish only, centered, readable at small size.

#### `oldage_cell` No.41 大往生：図鑑のマス

- 出力：`art/incoming/codex/oldage_cell.png`（1 コマ × 18×10 ＝ 画像 18×10・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/09_oldage.png`（前の絵）、`art/ref_game/death_oldage.png`（今のゲーム・見るだけ）
- 中身：18×10 の図鑑のマス（No.41）：金魚の最後の姿の形。18×10 で見分けられるように。
- Content (EN): An 18x10 tiny zukan cell icon for 'No.41': the silhouette of the goldfish's final look, recognizable at 18x10.

#### `dragon_small` No.42 竜になった：図鑑の小さいカード

- 出力：`art/incoming/codex/dragon_small.png`（1 コマ × 34×28 ＝ 画像 34×28・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/19_dragon.png`（前の絵）、`art/ref_gpt/26_dragon_end.png`（前の絵）、`art/ref_game/death_dragon.png`（今のゲーム・見るだけ）
- 中身：34×28 の図鑑の小さいカード（No.42）：金魚の最後の姿だけを中央に、小さくても分かるように。
- Content (EN): A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.42': the final look of the goldfish only, centered, readable at small size.

#### `dragon_cell` No.42 竜になった：図鑑のマス

- 出力：`art/incoming/codex/dragon_cell.png`（1 コマ × 18×10 ＝ 画像 18×10・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_gpt/19_dragon.png`（前の絵）、`art/ref_gpt/26_dragon_end.png`（前の絵）、`art/ref_game/death_dragon.png`（今のゲーム・見るだけ）
- 中身：18×10 の図鑑のマス（No.42）：金魚の最後の姿の形。18×10 で見分けられるように。
- Content (EN): An 18x10 tiny zukan cell icon for 'No.42': the silhouette of the goldfish's final look, recognizable at 18x10.

#### `golden_small` No.43 純金になった：図鑑の小さいカード

- 出力：`art/incoming/codex/golden_small.png`（1 コマ × 34×28 ＝ 画像 34×28・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_golden.png`（今のゲーム・見るだけ）
- 中身：34×28 の図鑑の小さいカード（No.43）：金魚の最後の姿だけを中央に、小さくても分かるように。
- Content (EN): A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.43': the final look of the goldfish only, centered, readable at small size.

#### `golden_cell` No.43 純金になった：図鑑のマス

- 出力：`art/incoming/codex/golden_cell.png`（1 コマ × 18×10 ＝ 画像 18×10・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_golden.png`（今のゲーム・見るだけ）
- 中身：18×10 の図鑑のマス（No.43）：金魚の最後の姿の形。18×10 で見分けられるように。
- Content (EN): An 18x10 tiny zukan cell icon for 'No.43': the silhouette of the goldfish's final look, recognizable at 18x10.

#### `hermit_small` No.44 人間不信：図鑑の小さいカード

- 出力：`art/incoming/codex/hermit_small.png`（1 コマ × 34×28 ＝ 画像 34×28・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_hermit.png`（今のゲーム・見るだけ）
- 中身：34×28 の図鑑の小さいカード（No.44）：金魚の最後の姿だけを中央に、小さくても分かるように。
- Content (EN): A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.44': the final look of the goldfish only, centered, readable at small size.

#### `hermit_cell` No.44 人間不信：図鑑のマス

- 出力：`art/incoming/codex/hermit_cell.png`（1 コマ × 18×10 ＝ 画像 18×10・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_hermit.png`（今のゲーム・見るだけ）
- 中身：18×10 の図鑑のマス（No.44）：金魚の最後の姿の形。18×10 で見分けられるように。
- Content (EN): An 18x10 tiny zukan cell icon for 'No.44': the silhouette of the goldfish's final look, recognizable at 18x10.

#### `giant_small` No.45 巨大化：図鑑の小さいカード

- 出力：`art/incoming/codex/giant_small.png`（1 コマ × 34×28 ＝ 画像 34×28・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_giant.png`（今のゲーム・見るだけ）
- 中身：34×28 の図鑑の小さいカード（No.45）：金魚の最後の姿だけを中央に、小さくても分かるように。
- Content (EN): A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.45': the final look of the goldfish only, centered, readable at small size.

#### `giant_cell` No.45 巨大化：図鑑のマス

- 出力：`art/incoming/codex/giant_cell.png`（1 コマ × 18×10 ＝ 画像 18×10・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_giant.png`（今のゲーム・見るだけ）
- 中身：18×10 の図鑑のマス（No.45）：金魚の最後の姿の形。18×10 で見分けられるように。
- Content (EN): An 18x10 tiny zukan cell icon for 'No.45': the silhouette of the goldfish's final look, recognizable at 18x10.

#### `babies_small` No.46 子だくさん：図鑑の小さいカード

- 出力：`art/incoming/codex/babies_small.png`（1 コマ × 34×28 ＝ 画像 34×28・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_babies.png`（今のゲーム・見るだけ）
- 中身：34×28 の図鑑の小さいカード（No.46）：金魚の最後の姿だけを中央に、小さくても分かるように。
- Content (EN): A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.46': the final look of the goldfish only, centered, readable at small size.

#### `babies_cell` No.46 子だくさん：図鑑のマス

- 出力：`art/incoming/codex/babies_cell.png`（1 コマ × 18×10 ＝ 画像 18×10・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/death_babies.png`（今のゲーム・見るだけ）
- 中身：18×10 の図鑑のマス（No.46）：金魚の最後の姿の形。18×10 で見分けられるように。
- Content (EN): An 18x10 tiny zukan cell icon for 'No.46': the silhouette of the goldfish's final look, recognizable at 18x10.

#### `frog_small` No.47 カエルにぱくっ：図鑑の小さいカード

- 出力：`art/incoming/codex/frog_small.png`（1 コマ × 34×28 ＝ 画像 34×28・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/small_frog.png`（今のゲーム・見るだけ）、`art/ref_game/card_frog.png`（今のゲーム・見るだけ）、`art/ref_game/death_frog.png`（今のゲーム・見るだけ）
- 中身：34×28 の図鑑の小さいカード（No.47）：金魚の最後の姿だけを中央に、小さくても分かるように。
- Content (EN): A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.47': the final look of the goldfish only, centered, readable at small size.

#### `frog_cell` No.47 カエルにぱくっ：図鑑のマス

- 出力：`art/incoming/codex/frog_cell.png`（1 コマ × 18×10 ＝ 画像 18×10・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/cell_frog.png`（今のゲーム・見るだけ）、`art/ref_game/card_frog.png`（今のゲーム・見るだけ）、`art/ref_game/death_frog.png`（今のゲーム・見るだけ）
- 中身：18×10 の図鑑のマス（No.47）：金魚の最後の姿の形。18×10 で見分けられるように。
- Content (EN): An 18x10 tiny zukan cell icon for 'No.47': the silhouette of the goldfish's final look, recognizable at 18x10.

#### `logo` タイトルロゴ

- 出力：`art/incoming/codex/logo.png`（2 コマ × 140×50 ＝ 画像 280×50・背景透明）
- 参考：`art/ref_gpt/style_ref_goldfish.png`（画風）、`art/ref_game/logo.png`（今のゲーム・見るだけ）
- 中身：日本語のドット文字のタイトルロゴ、楽しい感じ、小さな金魚つき。2 コマ目は光が横切る。
- Content (EN): The game title logo in Japanese pixel lettering, playful, with a small goldfish; frame 2 adds a shine sweep.
