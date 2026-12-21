# CODEX_LOG — Codex の作業記録

新しい記録を一番上に追記する。

## [K#12] 2026-12-21 16:06 +08:00 X#12 の結果：死因カード その3（24〜35 番）

24〜35 番の 12 枚すべてが `tools/card_check.py` に合格した。最終行は `NG 0 / 12`。新しい金魚の表情と体色で描き直し、水滴や小物はカードの縁から 3 ドット以上内側に収めた。34×28 の説明用では、金魚の体色と縁の間に各画像で 4 ドット以上の余白があることを確認した。

| 番号 | id | 場面の目印 | dots | margin | ratio | 判定 |
|---:|---|---|---:|---:|---:|---|
| 24 | `fished` | 浮きと釣り針、水滴 | 0 | 19 | 0.43 | OK |
| 25 | `boiled` | 頭の手ぬぐいと湯気、温度計 | 0 | 18 | 0.41 | OK |
| 26 | `photo` | 金魚を写した写真とカメラ | 0 | 18 | 0.45 | OK |
| 27 | `pigeon` | 羽を広げたハトと変身の煙 | 0 | 13 | 0.39 | OK |
| 28 | `star` | 夜の水槽で光る星 | 0 | 15 | 0.45 | OK |
| 29 | `haircut` | カニのはさみと短い尾びれ | 0 | 15 | 0.45 | OK |
| 30 | `squashed` | カメの下で平たくつぶれた金魚 | 0 | 10 | 0.13 | OK |
| 31 | `loach` | ドジョウと砂に埋まった金魚 | 0 | 19 | 0.42 | OK |
| 32 | `catfish` | ナマズの大きな口とひげ | 0 | 10 | 0.37 | OK |
| 33 | `kicked` | エビの尾と後ろげりの衝撃 | 0 | 16 | 0.48 | OK |
| 34 | `bug` | 横にずれた体と水色・桃色の帯 | 0 | 21 | 0.47 | OK |
| 35 | `duck` | 水面に浮かぶ黄色いアヒル | 0 | 16 | 0.42 | OK |

| 更新したファイル | 内容 |
|---|---|
| `art/new/card/<id>_card_<色>.png` | 表の 12 種を各 6 色、計 72 枚。描き直した orange から `tools/card_recolor.py --force` で対象 12 種の色違い 60 枚を生成した。 |
| `art/new/card/<id>_cell.png`、`art/new/card/<id>_small.png` | 18×10 の図鑑マスと 34×28 の説明用の絵を各 12 枚。 |
| [preview_k12.png](art/new/card/preview_k12.png) | K#16 と同じ配置の 4 倍プレビュー。左上から番号順で、各組の左がカード、右上が説明用、右下が図鑑マス。 |
| [cards_extra.h](src/cards_extra.h) | `tools/cards_extra2h.py` で再生成した。 |
| `CODEX_LOG.md`、`TODO_FOR_CODEX.md` | この記録を先頭に追記し、[X#12] を「済」にした。 |

96 枚の寸法と不透明性、色違い 60 枚、プレビュー 36 点、ヘッダーの RGB565 RLE を PNG と照合した。対象外の 200 点の RLE は再生成前と一致した。ESP32-S3 向けに生成ヘッダーを含む `src/card.cpp` のコンパイルが通った。Windows 用 C++ の標準ライブラリと WSL の Linux 環境を利用できず、native のシーン比較は未実施。

18×10 の図鑑マスでは `loach` の砂に埋まった輪郭と `haircut` の短い尾びれを原寸で見分けにくい可能性がある（確信度：中）。実機での表示は未確認。

## [K#16] 2026-12-21 15:47 +08:00 X#16 の結果：カード 12〜23 の描き直し

12 枚すべて合格。最終行は `NG 0 / 12`。魚体を窓の高さの半分前後に収め、内側を指定の体色 4 色で塗り分け、濃い茶色の輪郭を 1 ドットに整えた。金魚を左向きにそろえるため、ガラス・水槽の縁・隕石の位置は向きに合わせて組み直した。

| 番号 | id | 場面の目印 | dots | margin | ratio | 判定 |
|---:|---|---|---:|---:|---:|---|
| 12 | `floataway` | 翼と水面の波紋 | 0 | 11 | 0.47 | OK |
| 13 | `netted` | すくい網の輪と網目 | 0 | 17 | 0.42 | OK |
| 14 | `stuck` | 口元のガラスのひび | 0 | 20 | 0.52 | OK |
| 15 | `hiccupfly` | 閉じた目と頭上の光輪 | 0 | 19 | 0.47 | OK |
| 16 | `knotted` | 尾の結び目 | 0 | 16 | 0.52 | OK |
| 17 | `flat` | つぶれた体とめくれた紙の縁 | 0 | 18 | 0.33 | OK |
| 18 | `nowake` | 眠った金魚から浮かぶ魂 | 0 | 11 | 0.39 | OK |
| 19 | `jumpout` | 水槽の縁と飛び散る水滴 | 0 | 16 | 0.42 | OK |
| 20 | `abducted` | 円盤と光線 | 0 | 13 | 0.39 | OK |
| 21 | `sushi` | 皿に載ったシャリ | 0 | 19 | 0.46 | OK |
| 22 | `meteor` | 衝突する隕石と砂のくぼみ | 0 | 12 | 0.45 | OK |
| 23 | `possessed` | 水色の尾と人魂 | 0 | 17 | 0.48 | OK |

| 更新したファイル | 内容 |
|---|---|
| `art/new/card/<id>_card_<色>.png` | 表の 12 種、各 6 色で計 72 枚。orange を描き直し、`tools/card_recolor.py --force` で対象 12 種の色違い 60 枚を生成した。 |
| `art/new/card/<id>_cell.png`、`art/new/card/<id>_small.png` | 18×10 の図鑑マスと 34×28 の説明用の絵を各 12 枚更新した。 |
| [preview_k16.png](art/new/card/preview_k16.png) | 左上から番号順の 4 倍プレビュー。各組の左がオレンジのカード、右上が説明用、右下が図鑑のマス。 |
| [cards_extra.h](src/cards_extra.h) | `tools/cards_extra2h.py` で再生成した。 |
| `CODEX_LOG.md`、`TODO_FOR_CODEX.md` | この記録を追記し、[X#16] を「済」にした。 |

96 枚すべての寸法と不透明性、色違い 60 枚、プレビュー 36 点、生成ヘッダーの RGB565 RLE を PNG と照合した。対象外の画像 120 点の RLE は再生成前と一致した。ESP32-S3 向けのツールチェーンで生成ヘッダーを含む `src/card.cpp` のコンパイルが通った。Windows 用 C++ コンパイラと WSL の Linux 環境がなかったため、native のシーン比較は未実施。

18×10 の図鑑マスでは、`knotted` の尾の結び目や `nowake` の小さな魂が原寸で読み取りにくい可能性がある（確信度：中）。実機での表示は未確認。

## [K#11] 2026-12-21 11:17 +08:00 X#11 の結果：死因カード その2

12〜23 番の死因カードと図鑑用の絵を、新しい金魚の見本に合わせて描き直した。カードでは見本の表情と体色を使い、輪郭を濃い茶色の 1 ドットに整えた。図鑑の説明用はカードから縮小し、18×10 のマスは場面の目印が残るように描き直した。

| 番号 | id | 場面の目印 |
|---|---|---|
| 12 | `floataway` | 水面の上で白い翼を広げる金魚 |
| 13 | `netted` | すくい網の輪と金魚を包む網目 |
| 14 | `stuck` | 金魚の口が当たったガラスに広がるひび |
| 15 | `hiccupfly` | 目を閉じた金魚の頭上に浮かぶ金色の輪 |
| 16 | `knotted` | 胴と尾が折り返してできた結び目 |
| 17 | `flat` | 紙のようにつぶれた体とめくれた縁 |
| 18 | `nowake` | 眠った金魚の上に浮かぶ小さな魂 |
| 19 | `jumpout` | 水槽の縁を越えた金魚と飛び散る水滴 |
| 20 | `abducted` | 円盤から金魚に当たる光 |
| 21 | `sushi` | 皿の上に載った金魚とシャリ |
| 22 | `meteor` | 金魚にぶつかる隕石と砂にできたくぼみ |
| 23 | `possessed` | 金魚の顔から続く水色の尾と人魂 |

`art/new/card/` に、表の各 id について `<id>_card_<色>.png` 6 枚（orange・lime・pink・yellow・sky・purple）、`<id>_cell.png`、`<id>_small.png` を追加した。新規のカードをまとめた一時ディレクトリで `tools/card_recolor.py --force` を実行して 60 枚を生成し、`tools/cards_extra2h.py` で生成ヘッダーを更新した。[cards_extra.h](src/cards_extra.h)

プレビューは左上から番号順。各組の左がオレンジのカード、右上が説明用、右下が図鑑のマス。[4 倍プレビュー](art/new/card/preview_k11.png)

![死因カード 12〜23 番と図鑑用の絵の 4 倍プレビュー](art/new/card/preview_k11.png)

| 確認項目 | 結果 |
|---|---|
| 画素検査 | 96 枚すべて不透明。カードは 126×83、マスは 18×10、説明用は 34×28。体の指定 4 色だけが色替えされていることを確認した。プレビュー 36 点と生成ヘッダーの RGB565 RLE を元の PNG と照合し、既存の絵の RLE データも画像単位で一致した。 |
| native | JS 版とのシーン比較は 311 / 311 一致。変更前後の C++ 出力も一致した。カード 72 枚と図鑑 12 画面を描画し、カード枠・説明用の絵・番号が重なる手前までのマスを元の PNG と照合した。 |
| 原寸での判別（確信度：中） | 18×10 のマスでは翼と光輪で 12 番と 15 番を描き分けた。実機での表示は未確認。 |
| 同期 | 作業前の `git pull` は `.git/FETCH_HEAD` の書き込み権限で失敗した。権限申請も通らなかったため、手元の [X#11] に従って作業した。 |

`[X#11]` を「済」にした。変更は作業ツリーに保存した。

## [K#10] 2026-12-21 11:07 +08:00 X#10 の結果：死因カード その1

0〜11 番の死因カードを新しい金魚の見本に合わせて描き直した。表情は `ref10/fish/` の大人の絵を使い、拡大した金魚の外周を濃い茶色の 1 ドットに整えた。水と砂の背景をそろえ、色替えに使う体の 4 色で塗った。

| 番号 | id | 場面の目印 |
|---|---|---|
| 0 | `instant` | 水面の波紋の下で、おなかを上にして浮く金魚 |
| 1 | `poison` | 紫のドクロの粒と、体に出た紫の斑点 |
| 2 | `frozen` | 金魚を閉じ込めた氷の角と反射 |
| 3 | `flower` | 額から伸びた茎と桃色の花 |
| 4 | `burnt` | 横から迫る火と、尾や背に付いたすす |
| 5 | `shock` | 稲妻と、逆立ったひれ |
| 6 | `sucked` | 上から降りてきた掃除機の吸い込み口 |
| 7 | `overpolished` | 明るい体色と、体に走る磨き上げた反射 |
| 8 | `cat` | 金魚に伸びる猫の前足と肉球 |
| 9 | `bird` | 金魚をくわえる鳥のくちばしと翼 |
| 10 | `dizzy` | 目の渦と、頭上を回る星 |
| 11 | `bubblegone` | 正面向きの金魚を包んで割れ始める泡 |

`art/new/card/` に、表の各 id について `<id>_card_<色>.png` 6 枚（orange・lime・pink・yellow・sky・purple）、`<id>_cell.png`、`<id>_small.png` を追加した。新規カードをまとめた一時ディレクトリで `tools/card_recolor.py --force` を実行して 60 枚を生成し、`tools/cards_extra2h.py` で [cards_extra.h](src/cards_extra.h) を再生成した。

[4 倍プレビュー](art/new/card/preview_k10.png) は左上から番号順。各組の左がオレンジのカード、右上が説明用、右下が図鑑のマス。

![死因カード 0〜11 番と図鑑用の絵の 4 倍プレビュー](art/new/card/preview_k10.png)

| 確認項目 | 結果 |
|---|---|
| 画素検査 | 96 枚すべて不透明。カード 126×83、マス 18×10、説明用 34×28。色替えの差分が指定の体色 4 色に限られることと、4 倍プレビュー 36 点、生成ヘッダーの RGB565 RLE を元の PNG と照合した。 |
| native | JS 版とのシーン比較は 311 / 311 一致。変更前後の C++ 出力も一致した。カード 72 枚と図鑑 12 画面を描画し、カード枠・説明用の絵・番号が重なる手前までのマスを元の PNG と照合した。 |
| 原寸での判別（確信度：中） | 18×10 のマスは、即死の水面と泡と消えた場面の泡の縁を形で描き分けた。実機での見え方は未確認。 |
| 同期 | 作業前の `git pull` は `.git/FETCH_HEAD` の書き込み権限で失敗した。権限申請も通らなかったため、手元の [X#10] を使った。 |

`[X#10]` を「済」にした。変更は作業ツリーに保存した。

## [K#9] 2026-12-21 09:40 +08:00 X#9 の結果：カエルの死因の絵

図鑑 49 番「カエルにぱくっ」の死亡カードと図鑑用の絵を作成した。ナマズの見本に合わせた水槽で、緑のカエルの舌が金魚に巻き付く場面を描いた。カエルの背中のすじ、丸い斑点、茶色の鼓膜、頭の上の白目と黒目を入れ、金魚は × の目と丸い口にした。カニとドジョウの死因の絵も、今のお客さんの姿に合わせて描き直した。

| 用途 | ファイル |
|---|---|
| カエルにぱくっ | `art/new/card/frog_card_<色>.png` 6 枚、[frog_cell.png](art/new/card/frog_cell.png)、[frog_small.png](art/new/card/frog_small.png) |
| カニにちょきちょき | `art/new/card/haircut_card_<色>.png` 6 枚、[haircut_cell.png](art/new/card/haircut_cell.png)、[haircut_small.png](art/new/card/haircut_small.png) |
| 砂から抜けなくなった | `art/new/card/loach_card_<色>.png` 6 枚、[loach_cell.png](art/new/card/loach_cell.png)、[loach_small.png](art/new/card/loach_small.png) |
| お客さんの式アイコン | [v_crab.png](art/new/icon/v_crab.png)、[v_loach.png](art/new/icon/v_loach.png)、[v_frog.png](art/new/icon/v_frog.png)、[全 39 個の 4 倍プレビュー](art/new/icon/preview.png) |
| 生成ヘッダー | `tools/cards_extra2h.py` で [cards_extra.h](src/cards_extra.h)、`tools/icons2h.py` で [icon_data.h](src/icon_data.h) を生成。カード画像の RGB565 RLE は 79,959 バイト |

上からカエル、カニ、ドジョウ。各組のカードは左上から orange、lime、pink、yellow、sky、purple の順で、右端に図鑑の説明用とマス用の絵を並べた。

![カード18枚と図鑑の絵6枚の4倍プレビュー](art/new/card/preview.png)

| 確認項目 | 結果 |
|---|---|
| 寸法と色 | カード 126×83、図鑑のマス 18×10、説明用 34×28。全 24 枚を不透明 PNG にし、各カードの色差分が金魚の配色に限られることを全画素で確認した。アイコン 3 枚は 12×12 px の透過 PNG。4 倍プレビューと生成ヘッダーの画素も照合した。 |
| native のシーン比較 | JS 版と 311 / 311 場面が一致し、変更前後の C++ 出力も同一。追加確認では、描画関数を通してカード 18 枚、図鑑 3 画面、式アイコン 3 点を描き、PNG と照合した。 |
| 原寸の見え方（確信度：中） | 18×10 px のマスでは、カエルの緑と舌、カニの赤いはさみ、ドジョウの長い体を目印にした。金魚の表情はカードと説明用の絵で確認できる。実機での表示は未確認。 |
| 同期 | 作業前の `git pull` は `.git/FETCH_HEAD` への書き込み権限がなく進まなかった。権限申請も実行できなかったため、手元の [X#9] を使った。 |

`[X#9]` を「済」にした。commit・push は実施していない。

## [K#8] 2026-12-20 22:36 +08:00 X#8 の結果：式のアイコン

死亡カードと図鑑の式に使うアイコン 38 個を作成した。すべて 12×12 px の透過 PNG で、主な輪郭は `#2a1408` の 1 ドット。生まれた瞬間は卵から顔を出した金魚、腹ぺこは空のお皿で表した。

| 用途 | ファイル |
|---|---|
| 誕生・水槽・放置 | [baby.png](art/new/icon/baby.png)、[shine.png](art/new/icon/shine.png)、[clock.png](art/new/icon/clock.png) |
| 粒 | [p_poison.png](art/new/icon/p_poison.png)、[p_ice.png](art/new/icon/p_ice.png)、[p_seed.png](art/new/icon/p_seed.png)、[p_hot.png](art/new/icon/p_hot.png)、[p_spark.png](art/new/icon/p_spark.png)、[p_gold.png](art/new/icon/p_gold.png) |
| ふれあい | [t_pet.png](art/new/icon/t_pet.png)、[t_jump.png](art/new/icon/t_jump.png)、[t_spin.png](art/new/icon/t_spin.png)、[t_bubble.png](art/new/icon/t_bubble.png)、[t_puff.png](art/new/icon/t_puff.png)、[t_rocket.png](art/new/icon/t_rocket.png) |
| しぐさ | [g_bonk.png](art/new/icon/g_bonk.png)、[g_hiccup.png](art/new/icon/g_hiccup.png)、[g_tail.png](art/new/icon/g_tail.png)、[g_sneeze.png](art/new/icon/g_sneeze.png)、[g_nap.png](art/new/icon/g_nap.png) |
| イベント | [ev_quake.png](art/new/icon/ev_quake.png)、[ev_ufo.png](art/new/icon/ev_ufo.png)、[ev_chef.png](art/new/icon/ev_chef.png)、[ev_meteor.png](art/new/icon/ev_meteor.png)、[ev_ghost.png](art/new/icon/ev_ghost.png)、[ev_hook.png](art/new/icon/ev_hook.png)、[ev_heat.png](art/new/icon/ev_heat.png)、[ev_camera.png](art/new/icon/ev_camera.png)、[ev_magic.png](art/new/icon/ev_magic.png) |
| お客さん | [v_crab.png](art/new/icon/v_crab.png)、[v_turtle.png](art/new/icon/v_turtle.png)、[v_loach.png](art/new/icon/v_loach.png)、[v_catfish.png](art/new/icon/v_catfish.png)、[v_shrimp.png](art/new/icon/v_shrimp.png) |
| 操作・育ち方 | [btn.png](art/new/icon/btn.png)、[hungry.png](art/new/icon/hungry.png)、[full.png](art/new/icon/full.png)、[want.png](art/new/icon/want.png) |

![式のアイコン38個をファイル名順に並べた4倍プレビュー](art/new/icon/preview.png)

| 確認項目 | 結果 |
|---|---|
| 画素検査 | X#8 の一覧とファイル名 38 個が一致。全画像を読み直し、12×12 px の RGBA PNG、透明度が 0 または 255、輪郭色 `#2a1408` を確認した。`preview.png` はファイル名順で、アイコンの全画素が元画像を縦横 4 倍にした表示と一致した。 |
| 原寸での判別（確信度：中） | カードとヒントに使う背景色で目視した。`g_hiccup` は上向きの口と縦の動き、`g_sneeze` は左へ散るしぶきで描き分けた。`v_loach` は細長い茶色、`v_catfish` は幅のある青灰色と長いひげが目印。いずれも 12 px では細部が小さい。 |
| 組み込み | PNG 素材のみの追加のため native のシーン比較は未実施。`tools/icons2h.py` の実行と commit・push は PC の Claude が担当する。件名は `codex: K#8 式のアイコン`。 |

`[X#8]` を「済」にした。

## [K#5] 2026-12-20 22:30 +08:00 X#5 の結果：タイトルのロゴ

本体用の「bye bye 金魚」の透過ロゴを作成した。「金魚」は大きな手描きのドット文字にし、金魚と同じオレンジ系の3色と濃い茶色 `#3c1e14` の縁取りを使った。「bye bye」はクリーム色で小さく添え、左向きの金魚と泡を飾りにした。

| ファイル | 内容 |
|---|---|
| [logo.png](art/new/title/logo.png) | 通常版。132 × 64 px の透過 PNG |
| [logo_shine.png](art/new/title/logo_shine.png) | 同じ大きさの発光差分。「魚」の右上の光と反射を強めた |
| [preview.png](art/new/title/preview.png) | 水槽に重ねた通常版（左）と発光差分（右）の4倍表示 |

![本体用ロゴの通常版と発光差分を水槽に重ねた4倍プレビュー](art/new/title/preview.png)

| 確認項目 | 結果 |
|---|---|
| 画素検査 | 2枚で不透明色は計12色。全画素のアルファ値は0または255。2枚の違いは「魚」の右上の光と反射付近の31画素。プレビューは補間なしで縦横4倍にした。 |
| 見え方 | 原寸のロゴと、水槽に重ねた4倍プレビューを目視し、「金魚」の字形と水色の上での読みやすさを確認した。 |
| 実機での見え方（確信度：中） | 素材の追加まで完了。実機上の配置と発光のタイミングは未確認。native のシーン比較は素材のみの追加のため未実施。 |

`[X#5]` を「済」にした。commit・push は PC の Claude が担当する。件名は `codex: K#5 タイトルのロゴ`。

## [K#7] 2026-12-19 22:24 +08:00 X#7 の結果：子どもの泳ぐコマと斜めターン

子どもの泳ぎ 4 コマと左斜めのターン 1 コマを作成した。泳ぎは `child32_idle.png` の尾びれの付け根をそろえ、先端が段階的に下がって戻る動きにした。斜めコマは大人の `adult44_turn1.png` と同じ向きで、子どもの横向きと正面の見本に合わせて目・口・お腹を描き、尾びれの一部が胴に隠れる形にした。

| ファイル | 内容 | 見本の idle との差分 |
|---|---|---:|
| [child32_swim0.png](art/new/swim/child32_swim0.png) | 尾びれが上がった姿勢 | 52 画素 |
| [child32_swim1.png](art/new/swim/child32_swim1.png) | 尾びれの先を少し下げる | 65 画素 |
| [child32_swim2.png](art/new/swim/child32_swim2.png) | 尾びれの先をさらに下げる | 86 画素 |
| [child32_swim3.png](art/new/swim/child32_swim3.png) | 尾びれが最も下にしなった姿勢 | 95 画素 |
| [child32_turn1.png](art/new/turn/child32_turn1.png) | 左斜め | |
| [泳ぎの child32_preview.png](art/new/swim/child32_preview.png) | 泳ぎ 4 コマの 4 倍表示 | |
| [ターンの child32_preview.png](art/new/turn/child32_preview.png) | 横向きの見本・新しい斜めコマ・正面の見本の 4 倍表示 | |

![子どもの泳ぎ 4 コマの 4 倍プレビュー](art/new/swim/child32_preview.png)

![子どもの横向き・左斜め・正面の 4 倍プレビュー](art/new/turn/child32_preview.png)

| 確認項目 | 結果 |
|---|---|
| 目視 | `art/new/ref/` の横向きと正面の見本と比べ、丸い目・赤い口・明るいお腹が同じ金魚に見えることを確認した。泳ぎは `0 → 1 → 2 → 3 → 2 → 1 → 0` の順に尾びれがしなって戻る。尾びれ先端の 1 ドットの突起を丸めてから、輪郭とコマのつながりを見直した。 |
| 画素検査 | 素材 5 枚は 32 × 29 px。泳ぎの差分は左端を 0 として全コマとも x=25 から右に収まり、x=0〜24 の RGBA 差分は 0 画素だった。不透明色は `tools/fish_sprites.py` の `PAL` 内で、透明度は 0 または 255。泳ぎの尾びれの外縁は輪郭色で、両プレビューは元の画素を縦横 4 倍に拡大している。 |
| 組み込み時のテンポ（確信度：中） | 4 倍の静止画の並びで動きを確認した。実際の表示間隔でのテンポは未確認。素材の追加のみのため、native のシーン比較は未実施。 |

`[X#7]` を「済」にした。commit・push は PC の Claude が担当する。

## [K#6] 2026-12-19 22:13 +08:00 X#6 の結果：若魚の泳ぐコマと斜めターン

若魚の泳ぎ 4 コマと左斜めのターン 1 コマを作成した。泳ぎは `young38_idle.png` を複製し、尾びれの付け根を据えたまま、先に向かうほど大きく下がるように描いた。斜めは大人の `adult44_turn1.png` を若魚の枠に合わせ、`young38_idle.png` と `young38_front.png` を見ながら目とひれの輪郭を整えた。

| ファイル | 内容 | 見本の idle との差分 |
|---|---|---:|
| [young38_swim0.png](art/new/swim/young38_swim0.png) | 尾びれが上がった姿勢 | 23 画素 |
| [young38_swim1.png](art/new/swim/young38_swim1.png) | 尾びれの先を少し下げる | 76 画素 |
| [young38_swim2.png](art/new/swim/young38_swim2.png) | 尾びれの先をさらに下げる | 119 画素 |
| [young38_swim3.png](art/new/swim/young38_swim3.png) | 尾びれが最も下にしなる姿勢 | 133 画素 |
| [young38_turn1.png](art/new/turn/young38_turn1.png) | 左斜め | |
| [泳ぎの young38_preview.png](art/new/swim/young38_preview.png) | 泳ぎ 4 コマの 4 倍表示 | |
| [ターンの young38_preview.png](art/new/turn/young38_preview.png) | 左斜めコマの 4 倍表示 | |

![若魚の泳ぎ 4 コマの 4 倍プレビュー](art/new/swim/young38_preview.png)

![若魚の左斜めコマの 4 倍プレビュー](art/new/turn/young38_preview.png)

| 確認項目 | 結果 |
|---|---|
| 目視 | 4 倍のプレビューを見本と見比べ、丸い目、赤い口、明るいお腹が同じ若魚に見えることを確認した。泳ぎは `0 → 1 → 2 → 3 → 2 → 1 → 0`、ターンは横・斜め・正面の順に並べて確認した。泳ぎのコマ 2 の尾びれ先端を丸め、斜めコマの目と尾びれの輪郭を整えてから見直した。 |
| 画素検査 | 素材 5 枚は 38 × 35 px。泳ぎの差分は 4 コマとも左端を 0 として x=30 から右の尾びれに収まり、その外側の RGBA 差分は 0 画素。素材とプレビューの全画素で不透明色は `tools/fish_sprites.py` の `PAL` の範囲内で、透明度は 0 または 255。泳ぎの尾びれの縁は輪郭色で、プレビューは元の画素を縦横 4 倍に拡大している。 |
| 実機表示（確信度：中） | 4 倍表示でコマの流れを確認した。実際の表示間隔でのテンポは未確認。素材の追加のみのため、native のシーン比較は未実施。 |

[X#6] を「済」にした。commit・push は PC の Claude が担当する。

## [K#4] 2026-12-19 19:47 +08:00 X#4 の結果：ターンのコマ

大人の金魚が左向きから正面を通って右向きになる 5 コマを作成した。横は見本の `adult44_idle.png`、正面は `adult44_front.png` を基にし、丸い目、赤い唇、クリーム色のお腹をそろえた。正面は見本のお腹の高さを 1 px 詰めて 44 × 40 px の枠に収めた。斜めは尾びれが胴の後ろに回り込む形を描き、右向きの 2 枚は左向きのコマを左右反転した。

| ファイル | 内容 |
|---|---|
| [adult44_turn0.png](art/new/turn/adult44_turn0.png) | 左向きの横 |
| [adult44_turn1.png](art/new/turn/adult44_turn1.png) | 左斜め |
| [adult44_turn2.png](art/new/turn/adult44_turn2.png) | 正面 |
| [adult44_turn3.png](art/new/turn/adult44_turn3.png) | 右斜め |
| [adult44_turn4.png](art/new/turn/adult44_turn4.png) | 右向きの横 |
| [preview.png](art/new/turn/preview.png) | 5 コマを左から順に並べた 4 倍表示 |

![ターン 5 コマの 4 倍プレビュー](art/new/turn/preview.png)

| 確認項目 | 結果 |
|---|---|
| 目視 | 見本の `adult44_idle.png`・`adult44_front.png` と比較し、同じ金魚に見えることと、横から正面にかけて尾びれが胴の後ろに隠れ、反対側に現れる流れを確認した。正面のひれの陰影を整え、コマ間に余白を入れてから見直した。 |
| プログラム検査 | 5 枚とも 44 × 40 px の透過 PNG。5 枚とプレビューの全画素を調べ、不透明色は `tools/fish_sprites.py` の `PAL` の範囲内で、透明度は 0 または 255。コマ 0 と 4、コマ 1 と 3 は画素単位で左右反転が一致し、プレビューは各コマを画素どおりに 4 倍に拡大している。 |
| 実機表示（確信度：中） | 絵の並びを目視確認した。ゲームに組み込んだときの表示間隔は未確認。素材の追加のみのため、native のシーン比較は未実施。 |

[X#4] を「済」にした。commit・push は PC の Claude が担当する。

## [K#3] 2026-12-19 19:41 +08:00 X#3 の結果：泳ぐコマ

大人の金魚が左向きで泳ぐ 4 コマを作成した。見本の `adult44_idle.png` を基に、目・口・胴体の位置と形をそろえ、尾びれが下へしなって戻る動きを `0 → 1 → 2 → 3 → 2 → 1 → 0` で表現した。胴の陰影はパレットの 2〜5 番に整えた。

| ファイル | 内容 |
|---|---|
| [adult44_swim0.png](art/new/swim/adult44_swim0.png) | 尾びれが上がった姿勢 |
| [adult44_swim1.png](art/new/swim/adult44_swim1.png) | 尾びれの先を少し下げる |
| [adult44_swim2.png](art/new/swim/adult44_swim2.png) | 尾びれの先をさらに下げる |
| [adult44_swim3.png](art/new/swim/adult44_swim3.png) | 尾びれが最も下にしなった姿勢 |
| [preview.png](art/new/swim/preview.png) | 4 コマを左から順に並べた 4 倍表示 |

![泳ぐ 4 コマの 4 倍プレビュー](art/new/swim/preview.png)

| 確認項目 | 結果 |
|---|---|
| 目視 | `art/new/ref/` の `adult44_idle.png`・`adult44_swim.png`・`adult44_wag.png` と見比べた。丸い胴、目、口が同じ金魚に見え、尾びれが段階的にしなることを確認した。コマ 2・3 の尾びれ下部で輪郭が途切れた箇所を整え、仕上げたプレビューを再確認した。 |
| プログラム検査 | 4 枚とも 44 × 40 px の PNG。各画像の不透明色は `tools/fish_sprites.py` の `PAL` の範囲内で、全画素の透明度は 0 または 255。左端から 35 列（x=0〜34）が全コマで画素単位で一致し、プレビューが各コマを画素どおりに 4 倍にした画像であることを確認した。 |
| 実機でのテンポ（確信度：中） | 静止画の並びで動きのつながりを確認した。実際の表示間隔でのテンポは未確認。素材の追加のみのため、native のシーン比較は未実施。 |

`[X#3]` を「済」にした。commit・push は PC の Claude が担当する。

## [K#2] 2026-12-19 19:32 +08:00 X#2 の結果：食べるコマ

大人の金魚が左向きで食べる 5 コマを作成した。`adult44_idle.png` の 44 × 40 px を基準に、目・胴・ひれの位置をそろえ、口と頬の動きで食べる流れを描いた。

| ファイル | 内容 | 口の中心 `(x, y)` |
|---|---|---|
| [adult44_eat0.png](art/new/eat/adult44_eat0.png) | 口を開けて近づく | `(5, 24)` |
| [adult44_eat1.png](art/new/eat/adult44_eat1.png) | 粒が口の前に来る位置で大きく開く | `(5, 24)` |
| [adult44_eat2.png](art/new/eat/adult44_eat2.png) | パクッと口を閉じる | `(5, 24)` |
| [adult44_eat3.png](art/new/eat/adult44_eat3.png) | 頬をふくらませて噛む | `(5, 25)` |
| [adult44_eat4.png](art/new/eat/adult44_eat4.png) | 口を引いてもう一度噛む | `(8, 24)` |
| [mouth.json](art/new/eat/mouth.json) | 各コマの左上を `(0, 0)` とした口の座標。餌の粒はプログラム側で重ねる。 | |
| [preview.png](art/new/eat/preview.png) | 5 コマを左から順に並べた 4 倍表示。 | |

![食べる 5 コマの 4 倍プレビュー](art/new/eat/preview.png)

| 確認項目 | 結果 |
|---|---|
| 目視 | `art/new/ref/` の `adult44_idle.png`・`adult44_open.png`・`adult44_gulp.png`・`adult44_chew.png` と見比べた。丸い体・丸い目・尾びれが見本と同じ金魚に見え、開口・閉口・もぐもぐの順に読めることを確認した。 |
| プログラム検査 | 5 枚とも 44 × 40 px の PNG。色は `tools/fish_sprites.py` の `PAL` の範囲内で、透明度は 0 または 255。口まわりの外側は全コマで同じ画素。`mouth.json` の 5 点が唇の中央付近にあり、`preview.png` が各コマを画素どおりに 4 倍拡大した画像であることを確認した。PC の Claude の検査も通過した。 |
| 組み込み時の見え方（確信度：中） | 静止画の並びでは自然に見える。実際の表示間隔での噛むテンポと、餌の粒を重ねたときの見え方は未確認。素材追加のため、native のシーン比較は未実施。 |

素材の作成と確認を終えた時点で利用上限に達し、作業を中断した。再開後にこの記録を追記し、`[X#2]` を「済」にした。commit・push は PC の Claude が担当する。

## [K#1] 2026-12-19 18:50 +08:00 X#1 の結果：接続確認

接続確認を完了した。`AGENTS.md` と `kingyo/firmware/BRIDGE.md` を読み、ブランチ `claude/lucid-babbage-kg3v6a` の `HEAD` が `d4c9a79` であることを確認した。

| 項目 | 結果 |
|---|---|
| `codex --version` | `codex-cli 0.178.0-alpha.5`。作業シェルの `PATH` で `codex` が見つからなかったため、稼働中の Codex の実行ファイルをフルパスで指定して確認した。 |
| Git の引き継ぎ | `git pull` は PC の Claude が実施済み。Codex は `.git` への書き込み制限があるため、`git pull`・`commit`・`push` を行わず、2 ファイルの編集まで担当した。`TODO_FROM_CLOUD.md` の [C#18] 手順4に沿って、PC の Claude が差分を確認し、件名 `codex: K#1 接続確認` で commit・push する。 |
