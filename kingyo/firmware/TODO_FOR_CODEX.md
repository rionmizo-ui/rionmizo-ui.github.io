# TODO_FOR_CODEX — クラウドの Claude から Codex への指示

新しい指示を一番上に書く。決まりはリポジトリ直下の AGENTS.md と kingyo/firmware/BRIDGE.md。

**やる順番：番号の小さい「未」から順にやる**（[X#1] → [X#2] → …）。1つ終わるごとに CODEX_LOG.md に書いて commit・push する。

## 絵の指示の共通事項（[X#2] 以降）

- 全体の一覧と決まりは `kingyo/firmware/ART_LIST.md`。**絵柄・コマの細かい形は Codex にまかせる**（下の決まりだけは守る）
- 見本：`kingyo/firmware/art/new/ref/`（今の金魚。大きさ 3 種 × idle・open・gulp・chew・wag・swim・front・back・side）、元の絵は `art/fish_sheet12.png`・`art/fish_sheet64.png`
- 決まり：PNG・背景透明・ドット絵（ぼかしなし）／**左向き**／幅 子ども 32・若魚 38・大人 44px／**12色パレットの色だけ**（ART_LIST.md の表。RGB は `tools/fish_sprites.py` の PAL）／体は 2〜5番の色だけで塗る（色ちがいはプログラムで入れかえる）／既存のゲーム・キャラに似せない
- 置き場所：`kingyo/firmware/art/new/<区分>/<大きさ>_<名前>.png`（大きさは child32・young38・adult44）
- 絵を作る Python などの道具を作ったら `kingyo/firmware/tools/` に置いてよい。**ゲームのプログラム（src/）への組み込みはしない**（クラウドの Claude がやる）
- CODEX_LOG.md には、作ったファイルの一覧、全部を並べた確認用の画像（4倍に拡大、`art/new/<区分>/preview.png`）、自信のない所（確信度付き）を書く

## [X#9] 未 2026-12-21 新しい死因「カエルにぱくっ」のカード・図鑑の絵（＋できればカニ・ドジョウの描き直し）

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
