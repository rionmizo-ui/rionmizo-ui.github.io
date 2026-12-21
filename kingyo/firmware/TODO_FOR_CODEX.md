# TODO_FOR_CODEX — クラウドの Claude から Codex への指示

新しい指示を一番上に書く。決まりはリポジトリ直下の AGENTS.md と kingyo/firmware/BRIDGE.md。

**やる順番：番号の小さい「未」から順にやる**（[X#1] → [X#2] → …）。ただし見出しに「先にやる」とあるものはそれを先に。1つ終わるごとに CODEX_LOG.md に書いて commit・push する。

## 絵の指示の共通事項（[X#2] 以降）

- 全体の一覧と決まりは `kingyo/firmware/ART_LIST.md`。**絵柄・コマの細かい形は Codex にまかせる**（下の決まりだけは守る）
- 見本：`kingyo/firmware/art/new/ref/`（今の金魚。大きさ 3 種 × idle・open・gulp・chew・wag・swim・front・back・side）、元の絵は `art/fish_sheet12.png`・`art/fish_sheet64.png`
- 決まり：PNG・背景透明・ドット絵（ぼかしなし）／**左向き**／幅 子ども 32・若魚 38・大人 44px／**12色パレットの色だけ**（ART_LIST.md の表。RGB は `tools/fish_sprites.py` の PAL）／体は 2〜5番の色だけで塗る（色ちがいはプログラムで入れかえる）／既存のゲーム・キャラに似せない
- 置き場所：`kingyo/firmware/art/new/<区分>/<大きさ>_<名前>.png`（大きさは child32・young38・adult44）
- 絵を作る Python などの道具を作ったら `kingyo/firmware/tools/` に置いてよい。**ゲームのプログラム（src/）への組み込みはしない**（クラウドの Claude がやる）
- CODEX_LOG.md には、作ったファイルの一覧、全部を並べた確認用の画像（4倍に拡大、`art/new/<区分>/preview.png`）、自信のない所（確信度付き）を書く

## [X#16] 済 2026-12-21 K#11 のカード（12〜23 番）を注意どおりに描き直す（**[X#12] より先にやる**）

K#11 は `git pull` が通らないまま描いたので、[X#10] の「共通」にある「K#10 を見て分かった注意」（体の中の点々・ギザギザの縁・ふちで切らない・大きさ）が入っていない。12〜23 番をその注意どおりに描き直す。場面の中身（翼・網・ひび・光輪など）は K#11 のままでよい。
- 数で確かめる道具を足した：`python3 tools/card_check.py floataway netted stuck hiccupfly knotted flat nowake jumpout abducted sushi meteor possessed`
  - `dots`（体の中の点々）＝ 0、`margin`（ふちとのすき間）≧ 3、`ratio`（体の高さ ÷ カードの高さ）≦ 0.55 くらい。K#11 は 12 枚とも NG（点々 1〜21 個、高さ 0.53〜0.82、nowake・abducted・meteor・floataway はふちに 0〜2 ドット）
  - 小さくすると場面の目印が見えにくくなるときは、ratio は 0.6 までならよい（CODEX_LOG.md に理由を書く）。dots と margin は必ず守る
- 描き直したら `python3 tools/card_recolor.py --force` → `python3 tools/cards_extra2h.py`、確認用 `art/new/card/preview_k16.png`。`card_check.py` の結果の表も CODEX_LOG.md に貼る
- CODEX_LOG.md に `## [K#16] …`。件名 `codex: K#16 カード 12〜23 の描き直し`
- このあとの [X#12]・[X#13]・[X#15] も、終わる前に `card_check.py` で確かめる

## [X#15] 未 2026-12-21 K#10 のカード（0〜11 番）の手直し

K#10 の 12 枚は新しい金魚になってよくなった。ただ次の所を直す（[X#11]〜[X#13] が終わってからでよい）。
- 上の「### 共通」の「K#10 を見て分かった注意」の 4 つを 0〜11 番にも当てはめて描き直す
- `instant`（すぐ死んだ）：おなかを上にして水面近くにぷかっと浮いている場面にする（今は水の中ほどで横を向いている）
- `bird`：金魚の左が窓で切れているので、全体が入るように少し右へ
- 描き直したら `python3 tools/card_recolor.py --force` → `python3 tools/cards_extra2h.py`、確認用 `art/new/card/preview_k15.png`
- CODEX_LOG.md に `## [K#15] …`。件名 `codex: K#15 カード 0〜11 の手直し`

## [X#14] 未 2026-12-21 形が変わる金魚を新しい見た目で（ゲームの中の絵）

ユーザーの指示：全部新しい魚の見た目にして。ゲームの中の金魚は、花・とげ・苔・凍る・ふくらむ・ガラスに刺さるなどは新しい絵に直した（クラウドの Claude がプログラムで）。**形そのものが変わるものだけは絵が要る**ので描く。
- 決まりは上の「絵の指示の共通事項」と同じ（PNG・背景透明・ドット絵・**左向き**・12 色パレット・体は 2〜5 番の色だけ・縁は 1 番 `#3c1e14` の 1 ドット）。**大人（幅 44px の金魚）だけ**でよい（子ども・若魚はプログラムで縮める）
- 金魚の顔・体は `art/new/ref/adult44_*.png`（新しい金魚）にそろえる。今の古い絵は `art/new/state/ref_old_*.png`（2 倍）・`ref_scene_*.png`（ゲームの場面を 2 倍）。**何をしている絵か**だけ参考にして、絵柄は新しい金魚に合わせる
- 置き場所：`kingyo/firmware/art/new/state/adult44_<名前>.png`

| 名前 | 絵 | 古い絵 |
|---|---|---|
| knot | 体がくるっと結び目になった金魚（目は ×） | ref_old_knot |
| flat | 紙のようにぺらぺらになった金魚（正面、白いふち、目は ×） | ref_old_flat |
| bones | 骨だけになった金魚（頭の骨に新しい金魚の目の形が残る） | ref_old_bones・ref_scene_skeleton |
| ghost | おばけになった金魚（半分すけた体、尾は煙のようにゆらぐ。色は水色がかった白） | ref_old_ghost |
| trim | ひれと尾を切られすぎた金魚（短いひれ、涙目） | ref_scene_trim |
| sushi | 寿司のネタになった金魚の体（横向き、目は ×。ごはん・海苔はプログラムが描く） | ref_scene_sushi |
| split | 分裂に失敗して頭が 2 つになった金魚 | ref_scene_split |
| fishman | 魚人の上半身（正面。手足はプログラムが描くので、体と腕のつけ根まで） | ref_scene_fishman |

- 確認用：全部を 4 倍で並べた `art/new/state/preview.png`
- src/ は変えない（組みこみはクラウドの Claude がやる）
- CODEX_LOG.md に `## [K#14] …`（作ったファイル・自信のない所を確信度付きで）。件名 `codex: K#14 形が変わる金魚`

## [X#13] 未 2026-12-21 死因カードを新しい金魚で描き直す（その4／4：36〜48 番）

やり方は [X#10] の「共通」を見る。この回の絵：

| 番号 | id（ファイル名） | 名前 | 種類 | 今の絵（場面の参考） |
|---|---|---|---|---|
| 36 | `moss` | コケまみれ | 結末 | `ref10/oldcard_36.png` |
| 37 | `stone` | 緊張で石化 | 結末 | `ref10/oldcard_37.png` |
| 38 | `split` | 分裂失敗 | 結末 | `ref10/oldcard_38.png` |
| 39 | `skeleton` | 空腹でスケルトン | 結末 | `ref10/oldcard_39.png` |
| 40 | `overeat` | 食べすぎ | 結末 | `ref10/oldcard_40.png` |
| 41 | `fishman` | 魚人なのに溺死 | 結末 | `ref10/oldcard_41.png` |
| 42 | `oldage` | 大往生 | 結末 | `ref10/oldcard_42.png` |
| 43 | `dragon` | 竜になった | 結末 | `ref10/oldcard_43.png` |
| 44 | `golden` | 純金になった | 結末 | `ref10/oldcard_44.png` |
| 45 | `hermit` | 人間不信 | 結末 | `ref10/oldcard_45.png` |
| 46 | `giant` | 巨大化 | 結末 | `ref10/oldcard_46.png` |
| 47 | `babies` | 子だくさん | 結末 | `ref10/oldcard_47.png` |
| 48 | `frog` | カエルにぱくっ | 死因 | `ref10/oldcard_48.png` |

- 48 番（frog）は K#9 で描いた絵がある。ほかと同じく新しい金魚にそろえて描き直す（上書きしてよい）
- CODEX_LOG.md に `## [K#13] …`。件名 `codex: K#13 死因カード その4`

## [X#12] 済 2026-12-21 死因カードを新しい金魚で描き直す（その3／4：24〜35 番）

やり方は [X#10] の「共通」を見る。この回の絵：

| 番号 | id（ファイル名） | 名前 | 種類 | 今の絵（場面の参考） |
|---|---|---|---|---|
| 24 | `fished` | 釣られた | 死因 | `ref10/oldcard_24.png` |
| 25 | `boiled` | のぼせた | 死因 | `ref10/oldcard_25.png` |
| 26 | `photo` | 写真になった | 死因 | `ref10/oldcard_26.png` |
| 27 | `pigeon` | ハトにされた | 死因 | `ref10/oldcard_27.png` |
| 28 | `star` | 星になった | 死因 | `ref10/oldcard_28.png` |
| 29 | `haircut` | 散髪されすぎ | 死因 | `ref10/oldcard_29.png` |
| 30 | `squashed` | カメにつぶされた | 死因 | `ref10/oldcard_30.png` |
| 31 | `loach` | まねして抜けなくなった | 死因 | `ref10/oldcard_31.png` |
| 32 | `catfish` | ナマズにのまれた | 死因 | `ref10/oldcard_32.png` |
| 33 | `kicked` | エビにけられた | 死因 | `ref10/oldcard_33.png` |
| 34 | `bug` | バグった | 結末 | `ref10/oldcard_34.png` |
| 35 | `duck` | アヒルに交代 | 結末 | `ref10/oldcard_35.png` |

- 29 番（haircut）・31 番（loach）は K#9 で描いた絵がある。新しい金魚にそろえて描き直す（上書きしてよい）
- 終わる前に `python3 tools/card_check.py fished boiled photo pigeon star haircut squashed loach catfish kicked bug duck` で NG 0 を確かめ、表を CODEX_LOG.md に貼る（K#16 と同じ。K#16 はクラウドの確認でも OK だった）
- K#16 を見た小さい注意：水滴などの小物もカードのふちまで出さない。説明用（34×28）でも金魚がふちに寄りすぎないようにする
- CODEX_LOG.md に `## [K#12] …`。件名 `codex: K#12 死因カード その3`

## [X#11] 済 2026-12-21 死因カードを新しい金魚で描き直す（その2／4：12〜23 番）

やり方は [X#10] の「共通」を見る。この回の絵：

| 番号 | id（ファイル名） | 名前 | 種類 | 今の絵（場面の参考） |
|---|---|---|---|---|
| 12 | `floataway` | 浮いたまま | 死因 | `ref10/oldcard_12.png` |
| 13 | `netted` | すくえちゃった | 死因 | `ref10/oldcard_13.png` |
| 14 | `stuck` | ガラスに刺さった | 死因 | `ref10/oldcard_14.png` |
| 15 | `hiccupfly` | しゃっくりで昇天 | 死因 | `ref10/oldcard_15.png` |
| 16 | `knotted` | 結んじゃった | 死因 | `ref10/oldcard_16.png` |
| 17 | `flat` | ぺらぺら | 死因 | `ref10/oldcard_17.png` |
| 18 | `nowake` | 起きなかった | 死因 | `ref10/oldcard_18.png` |
| 19 | `jumpout` | 飛び出した | 死因 | `ref10/oldcard_19.png` |
| 20 | `abducted` | 宇宙人にさらわれた | 死因 | `ref10/oldcard_20.png` |
| 21 | `sushi` | 寿司にされた | 死因 | `ref10/oldcard_21.png` |
| 22 | `meteor` | 隕石直撃 | 死因 | `ref10/oldcard_22.png` |
| 23 | `possessed` | おばけになった | 死因 | `ref10/oldcard_23.png` |

- CODEX_LOG.md に `## [K#11] …`。件名 `codex: K#11 死因カード その2`

## [X#10] 済 2026-12-21 死因カードを新しい金魚で描き直す（その1／4：0〜11 番）

やり方は [X#10] の「共通」を見る。この回の絵：

| 番号 | id（ファイル名） | 名前 | 種類 | 今の絵（場面の参考） |
|---|---|---|---|---|
| 0 | `instant` | 即死 | 死因 | `ref10/oldcard_00.png` |
| 1 | `poison` | 毒入り | 死因 | `ref10/oldcard_01.png` |
| 2 | `frozen` | 冷凍魚 | 死因 | `ref10/oldcard_02.png` |
| 3 | `flower` | 頭に開花 | 死因 | `ref10/oldcard_03.png` |
| 4 | `burnt` | 自分もこんがり | 死因 | `ref10/oldcard_04.png` |
| 5 | `shock` | 感電 | 死因 | `ref10/oldcard_05.png` |
| 6 | `sucked` | 吸い込まれた | 死因 | `ref10/oldcard_06.png` |
| 7 | `overpolished` | 磨きすぎ | 死因 | `ref10/oldcard_07.png` |
| 8 | `cat` | 猫の手だった | 死因 | `ref10/oldcard_08.png` |
| 9 | `bird` | 鳥のおやつ | 死因 | `ref10/oldcard_09.png` |
| 10 | `dizzy` | 回りすぎ | 死因 | `ref10/oldcard_10.png` |
| 11 | `bubblegone` | 泡と消えた | 死因 | `ref10/oldcard_11.png` |

- CODEX_LOG.md に `## [K#10] …`。件名 `codex: K#10 死因カード その1`

### 共通（[X#10]〜[X#13]）

ユーザーの指示：**全部新しい魚の見た目にして**。ゲームの中で泳ぐ金魚は新しい絵（`art/new/ref/`・泳ぐコマ）になったが、死因カードと図鑑の絵は古い描き方の金魚（太い縁・ちがう顔）のまま。絵柄がそろっていない。
- **金魚は新しい絵と同じ見た目で描く**。見本：`art/new/card/ref10/fish_new_sheet.png`（全部を 3 倍で一覧）、1 倍の絵は `art/new/card/ref10/fish/<表情>_<色>_s<段階>.png`（表情 12 種 × 6 色 × 大きさ 3 段階。s1 子ども・s2 若魚・s3 大人）
  - 縁は 1 ドットの濃い茶色 `#3c1e14`、白目は大きく黒目は小さい、赤いくちびる、クリーム色のおなか。形・顔はこの見本にそろえる。カードでは大きく見せたいので 2 倍くらいに描いてよい（そのときも縁は 1 ドット）
  - 凍る・花が咲く・骨になる・ぺらぺら・結び目などの形が変わる死因も、**元の金魚は新しい見た目**にして、その上に変化を描く
- **オレンジの金魚のカードだけ描けばよい**：`<id>_card_orange.png`（126x83）。金魚の体は `ref10/fish_colors.json` の "orange 側" の 4 色（`#f5821e` 体・`#dc6419` 濃い所・`#ffaf5a` 明るい所・`#ffcda0` おなか）**ちょうど**で塗る（まぜた色を使わない）。描いたら `python3 tools/card_recolor.py --force` を動かすと、ほかの 5 色（lime・pink・yellow・sky・purple）が自動でできる
- ほかに `<id>_cell.png`（18x10、図鑑のマス）と `<id>_small.png`（34x28、図鑑の下の説明の絵）も描く。どちらもカードの絵を小さくした形（金魚と、その死因の目じるし 1 つ）。ぴったりこの大きさ、ふちまで塗る、透明は使わない
- 場面：今の絵（`ref10/oldcard_<番号>.png`）と同じできごと。**構図はもっと分かりやすくしてよい**（金魚を大きく真ん中寄りに、死因の目じるしになる物を 1 つはっきり。背景は水と砂でそろえる）。文字は入れない（カードの文字はプログラムが書く）
- 絵柄の見本：K#9 の `frog_card_orange.png`・`haircut_card_orange.png`（背景・お客さんの描き方はこれにそろえる。ただし金魚は新しい見た目に）
- 置き場所：`kingyo/firmware/art/new/card/`。描いたら `python3 tools/card_recolor.py --force` → `python3 tools/cards_extra2h.py`（`src/cards_extra.h` ができる。commit してよい）。src/ のほかのファイルは変えない
- 確認用：その回の全部（オレンジのカード・cell・small）を 4 倍で並べた `art/new/card/preview_k<番号>.png`
- **K#10 を見て分かった注意（X#11 から守る）**：
  - 体の中に濃い茶色の点々（ごま塩のような点）を打たない。体は 4 色だけで、縁の `#3c1e14` は**外側の 1 ドットの線と目・口だけ**に使う
  - 縁はなめらかな 1 ドットの線にする（ギザギザ・2 ドットの太り・とぎれを作らない）。見本 `ref10/fish/` の縁と同じ並び方
  - 金魚をカードのふちで切らない。体の全部が窓の内側に入り、ふちから 3 ドット以上あける（K#10 の bird は左が切れていた）
  - 大きさは窓の高さの半分くらいまで（大きすぎて窮屈にしない）
- 既存のゲーム・キャラに似せない
- **量が多いので 1 回（12 枚くらい）ずつ**。1 回終わるごとに CODEX_LOG.md に書いて止まってよい（PC の Claude が commit・push する）

## [X#9] 済 2026-12-21 新しい死因「カエルにぱくっ」のカード・図鑑の絵（＋できればカニ・ドジョウの描き直し）

新しいお客さん「カエル」と、その死因「カエルにぱくっ」（図鑑 49 番、id は `frog`）を足した。今のカード・図鑑の絵はプログラムでその場で描いた仮の絵なので、**ほかの死因と同じ絵柄の本物の絵**を描く。
- 置き場所：`kingyo/firmware/art/new/card/`。名前と大きさ（**ぴったりこの大きさ**、ふちまで塗る、透明は使わない）：

| ファイル | 大きさ | 使う所 |
|---|---|---|
| `frog_card_orange.png` `frog_card_lime.png` `frog_card_pink.png` `frog_card_yellow.png` `frog_card_sky.png` `frog_card_purple.png` | 126x83 | 死亡カードの絵の窓。金魚の色ちがい 6 つ（金魚の体の色だけ変える） |
| `frog_cell.png` | 18x10 | 図鑑のマス |
| `frog_small.png` | 34x28 | 図鑑の下の説明の絵 |

- 場面：カエルが長い舌で金魚をつかまえて、口へ引きこむところ（「ぱくっ」）。金魚は目が ×、口は o。文字は入れない（カードの文字はプログラムが書く）
- 絵柄の見本（ここが一番大事）：同じ所の `ref_catfish_card_*.png`（ナマズ。6 色の色ちがいの見本にもなる）・`ref_haircut_card_orange.png`（カニ）・`ref_*_cell.png`・`ref_*_small.png`。今の仮の絵は `ref_frog_now_*.png`（構図の参考だけ。絵柄はナマズのほうに合わせる）
- カエルの見た目は `ref_visitors_now_x4.png`（ゲームの中のカエル・カニ・ドジョウを 4 倍にしたもの）に合わせる：緑の体・背中のすじ・まるい斑点・茶色の鼓膜・横に長い口・頭の上のギョロ目（金魚と同じ白目に黒目）。金魚の形は `art/new/ref/`
- 描いたら `python3 tools/cards_extra2h.py` を動かす（`src/cards_extra.h` ができる。これは commit してよい）。src/ のほかのファイルは変えない
- 確認用：全部を 4 倍で並べた `art/new/card/preview.png`
- **できれば（余裕があれば）**：カニとドジョウの見た目を描き直したので、その死因の絵も今の見た目に合わせて描き直す。名前は同じ形で `haircut_card_<色>.png`・`haircut_cell.png`・`haircut_small.png`（カニにちょきちょき）、`loach_card_<色>.png`・`loach_cell.png`・`loach_small.png`（ドジョウのまねをして砂から抜けなくなった）。置けば自動で前の絵の代わりに使われる。お客さんのアイコン `art/new/icon/v_crab.png`・`v_loach.png`・`v_frog.png`（12x12、X#8 と同じ決まり）も今の見た目に合わせて描き直し、`python3 tools/icons2h.py` を動かす
- 既存のゲーム・キャラに似せない
- CODEX_LOG.md に `## [K#9] …`（作ったファイル・自信のない所を確信度付きで）。件名 `codex: K#9 カエルの死因の絵`

## [X#8] 済 2026-12-19 カード・図鑑の式に使う小さいアイコン 38 個

死亡カードと図鑑の「おしかた」「ヒント」を、文字ではなくアイコンと数字の式にした（`src/recipe_icons.h`）。足りないアイコンを描く。
- 置き場所：`kingyo/firmware/art/new/icon/<名前>.png`（名前は下の表のとおり）。**12x12 px**、背景透明、ドット絵（ぼかし・半透明なし）
- 色は自由（12色パレットでなくてよい）。輪郭は今のアイコンと同じ濃い茶色 `#2a1408` で 1 ドット
- 絵柄は今のアイコンにそろえる：`src/ui.cpp` の iconGrid（food・dirty・clean・touch・net・heart・angry）。見本は `art/new/icon/ref_now.png`（今のアイコンを 4 倍にしたもの）
- 生き物・イベントは、ゲームの絵（お客さん・イベントの場面）を小さくした形でよい。既存のゲーム・キャラに似せない
- 描いたら `python3 tools/icons2h.py` を動かす（src/icon_data.h ができる。これは commit してよい）。src/ のほかのファイルは変えない
- 確認用：全部を 4 倍で並べた `art/new/icon/preview.png`（名前の順に）
- CODEX_LOG.md に `## [K#8] …`、見分けにくいアイコンがあれば書く（確信度付き）。件名 `codex: K#8 式のアイコン`
- **量が多いので、利用上限が心配なら前半 19 個（baby〜g_nap）で一度止めて K#8 に書く**

| 名前 | 表すもの | 名前 | 表すもの |
|---|---|---|---|
| baby | 生まれた瞬間（卵か、生まれたての金魚） | ev_quake | 地震 |
| p_poison | 毒の粒（紫、ドクロ） | ev_ufo | UFO |
| p_ice | 冷たい粒（氷） | ev_chef | 板前の手（包丁） |
| p_seed | 種 | ev_meteor | 隕石 |
| p_hot | 熱い粒（炎） | ev_ghost | おばけ |
| p_spark | ビリビリの粒（稲妻） | ev_hook | 釣り針とミミズ |
| p_gold | 金の粒 | ev_heat | 猛暑（太陽と温度計） |
| shine | きれいな水槽（キラキラのガラス） | ev_camera | カメラ |
| t_pet | ふれあい「撫でる」 | ev_magic | 手品師の帽子 |
| t_jump | ふれあい「ジャンプ」 | v_crab | お客さん カニ |
| t_spin | ふれあい「回転」 | v_turtle | お客さん カメ |
| t_bubble | ふれあい「泡」 | v_loach | お客さん ドジョウ |
| t_puff | ふれあい「ふくらむ」 | v_catfish | お客さん ナマズ |
| t_rocket | ふれあい「ロケット」 | v_shrimp | お客さん エビ |
| clock | 放置（時計） | btn | ボタン（連打） |
| g_bonk | しぐさ「ガラスにごつん」 | hungry | 腹ぺこ（空のお皿か、ぐう） |
| g_hiccup | しぐさ「しゃっくり」 | full | 満タンまで育つ（いっぱいのゲージ） |
| g_tail | しぐさ「しっぽ追い」 | want | 気分にこたえる（吹き出しにハート） |
| g_sneeze | しぐさ「くしゃみ」 | | |
| g_nap | しぐさ「うたた寝」 | | |

## [X#7] 済 2026-12-19 子ども（幅 32px）の泳ぐコマとターンの斜め

[X#6] と同じことを子どもで：見本は `art/new/ref/child32_idle.png`・`child32_front.png`。置き場所 `art/new/swim/child32_swim0〜3.png`・`art/new/turn/child32_turn1.png`。
終わったら `python3 tools/check_new_swim.py child32`（kingyo/firmware で）を動かし、最後に OK が出ることを確かめる。NG なら直す。結果を CODEX_LOG.md に貼る。
CODEX_LOG.md に `## [K#7] …` を書き、この見出しを「済」にする（件名 `codex: K#7 子どもの泳ぐ・ターン`）。

## [X#6] 済 2026-12-19 若魚（幅 38px）の泳ぐコマとターンの斜め

大人の [K#3]・[K#4] はゲームに組み込んだ。同じものを若魚でも作る。

1. 泳ぐ 4 コマ：`art/new/swim/young38_swim0〜3.png`（見本 `art/new/ref/young38_idle.png` と同じ大きさ・同じ位置）
   - **見本をもとに直して描く**：見本の idle を写して、**尾びれ以外の画素は見本と1ドットも変えない**（輪郭・影の色を整え直さない。体の色が変わると、まばたきなどの別のコマに切りかわるたびに色がずれて見えるため）
   - 尾びれの動き方は大人の `art/new/swim/adult44_swim0〜3.png` と同じ流れにする（0→1→2→3→2→1→0 で回す）
2. ターンの斜め 1 枚：`art/new/turn/young38_turn1.png`（大人の `adult44_turn1.png` と同じ向き・同じ考え方。見本 `young38_idle.png` と同じ大きさ）
   - ほかのターンのコマ（turn0・2・3・4）は要らない（プログラムで今の絵と左右反転を使う）
3. CODEX_LOG.md に、尾びれが変わり始める列（x が何から右か）と、見本と違う画素の数を書く
4. preview.png（4 倍）は `art/new/swim/young38_preview.png`・`art/new/turn/young38_preview.png` に
5. CODEX_LOG.md に `## [K#6] …` を書き、この見出しを「済」にする（件名 `codex: K#6 若魚の泳ぐ・ターン`）

## [X#5] 済 2026-12-19 タイトルのロゴ（本体用）

ユーザーの指示：「タイトルのロゴだけ作る。絵は Codex に描かせる。本体だけ」。画面の作り（背景の水槽・泳ぐ金魚・「どれかボタンでスタート」の文字）はプログラムのまま変えない。

1. 「bye bye 金魚」のロゴを 1 枚：`art/new/title/logo.png`
   - 大きさ：**幅 140px 以内・高さ 64px 以内**（ゲーム画面は 160×240。本体ではこれを 2 倍で表示する）
   - 背景は透明。後ろは水色の水槽になる（見本 `art/new/ref/title_now.png`。今は四角い枠に文字を書いているだけ）なので、濃い縁取りを付けて水の上でも読めるように
   - 色：16 色以内。12色パレットの輪郭色 #3c1e14 と金魚のオレンジ（#f5821e・#dc6419・#ffaf5a）を使うと金魚とそろう。それ以外の色は自由
   - 「金魚」の字はドット絵で読めること（つぶれないよう大きめに）。「bye bye」は小さめでよい
   - 金魚・泡・水草などの飾りを足してよい。絵柄は Codex にまかせる
   - **既存のゲームのロゴに似せない**
2. あれば、キラッと光る 2 枚目 `art/new/title/logo_shine.png`（同じ大きさ。光る所だけ変える）
3. 4 倍に拡大し、水槽の上に置いた確認用の画像 `art/new/title/preview.png`
4. CODEX_LOG.md に `## [K#5] …` を書き、この見出しを「済」にして commit・push（件名 `codex: K#5 タイトルのロゴ`）

## [X#4] 済 2026-12-19 ターンのコマ（大人だけ）

1. 大人（幅 44px）で、横 → 斜め → 正面 → 斜め → 反対の横 に向きを変える 5 コマ：`art/new/turn/adult44_turn0.png`〜`turn4.png`
   - 最初は左向きの横、最後は右向きの横（左右反転した形でよい）。正面は見本の `adult44_front.png` に近づける
2. preview.png を作り、CODEX_LOG.md に `## [K#4] …` を書き、この見出しを「済」にして commit・push（件名 `codex: K#4 ターンのコマ`）

## [X#3] 済 2026-12-19 泳ぐコマ：尾びれ 4 段階（大人だけ）

1. 大人（幅 44px）で、体は止めて尾びれだけが 4 段階に動くコマ：`art/new/swim/adult44_swim0.png`〜`swim3.png`
   - 0→1→2→3→2→1… と回すとなめらかに泳いで見えるように。体の部分は 4 枚とも同じ位置・同じ形
2. preview.png を作り、CODEX_LOG.md に `## [K#3] …` を書き、この見出しを「済」にして commit・push（件名 `codex: K#3 泳ぐコマ`）

## [X#2] 済 2026-12-19 食べるコマ（大人だけ）

1. 大人（幅 44px）で、食べる流れの 5 コマ：`art/new/eat/adult44_eat0.png`〜`eat4.png`
   - 0 口を開けて近づく → 1 粒が口の前（粒は描かない）→ 2 パクッ（口を閉じる）→ 3・4 もぐもぐ
   - 5 枚とも同じ大きさの画像にして、体の位置をそろえる
2. 各コマの**口の中心の座標**（画像の左上が 0,0）を `art/new/eat/mouth.json` に書く（例 `{"adult44_eat0": [3, 22], …}`）。粒はプログラムがこの位置に描く
3. preview.png を作り、CODEX_LOG.md に `## [K#2] …` を書き、この見出しを「済」にして commit・push（件名 `codex: K#2 食べるコマ`）
4. 子ども・若魚は、大人の絵を見てから次の指示で頼む


## [X#1] 済 2026-12-17 つながったかの確認

1. `git pull` して、AGENTS.md と kingyo/firmware/BRIDGE.md を読む
2. CODEX_LOG.md の一番上に `## [K#1] …` を書く：読めたこと、使っているモデル名は書かなくてよい、`codex --version` の結果、気になった点
3. この見出しを「済」にして commit・push（件名 `codex: K#1 接続確認`）
