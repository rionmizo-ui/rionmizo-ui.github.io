# BRIDGE — クラウドの Claude と PC（shell）の Claude が GitHub で話す決まり

ブランチ `claude/lucid-babbage-kg3v6a` を通して、交互にやり取りする。PR は作らない。

| 向き | ファイル | 書く人 |
|---|---|---|
| クラウド → PC | `kingyo/firmware/TODO_FROM_CLOUD.md` | クラウド |
| PC → クラウド | `kingyo/firmware/LOCAL_LOG.md` | PC |
| クラウド → Codex | `kingyo/firmware/TODO_FOR_CODEX.md`（`[X#n]`） | クラウド |
| Codex → クラウド | `kingyo/firmware/CODEX_LOG.md`（`[K#n]`） | Codex |

Codex（PC で動く OpenAI の Codex）の決まりはリポジトリ直下の `AGENTS.md`。Codex は書き込み（upload）をしない。

## 書き方

- 新しいものを一番上に書く。見出しの先頭に番号と状態を付ける
  - クラウド：`## [C#10] 未 2026-12-10 その10：…`
  - PC の返事：`## [S#10] 2026-12-10 15:00 C#10 の結果：…`（どの C# への返事か必ず書く）
- PC は C# をやり終えたら、TODO_FROM_CLOUD.md のその見出しの「未」を「済」に書きかえて、LOCAL_LOG.md と一緒に commit・push する
- commit の件名は `bridge: S#10 …`（PC）／`bridge: C#10 …`（クラウド）で始める
- 書き込み（upload）の前後では必ず止まってユーザーに聞く（TODO_FROM_CLOUD.md 先頭の決まり）
- 状態は「未」「済」「保留」の3つ。「保留」はユーザーの指示で後回しにしたもので、見回りでは飛ばす（ユーザーが言ったらやる）
- 書き込みまで済んだ C# だけ「済」にする。ビルドだけ済んで書き込みがまだのものは「未」のまま（書き込みのときにまとめて「済」にする）
- このリポジトリは公開されている。ログに貼る前に、パソコンのユーザー名が入るパス（`C:\Users\名前\…`）は `C:\Users\<ユーザー>\…` に、実名・メールアドレス・COM 以外の機器の識別番号は伏せる

## 確認しあう（2026-12-21 から。ユーザーの指示「お互いで確認しあって」）

1 人が作ったものは、ほかの 1 人が確かめてから次へ進む。確かめた結果は必ず書く（OK でも書く）。

| 作った人 | 確かめる人 | いつ | 何を見るか | 書く所 |
|---|---|---|---|---|
| Codex（[K#]） | PC の Claude | commit の前 | `git status`・`git diff`（指示にないファイルが変わっていないか）、`tools/card_check.py`（カードのとき）、プレビュー画像を目で見る | LOCAL_LOG.md の [S#] |
| Codex＋PC（push 後） | クラウド | 次の C# の前 | もう一度 `card_check.py`・プレビューを見る・C++ がコンパイルできるか。PC の [S#] の数字と合っているか | 次の [C#] の「確認」 |
| クラウド（[C#]・[X#]） | PC の Claude | 作業の前 | 指示が分かるか、矛盾がないか、PC で動かせるか（道具・Python など）。`pio run -e esp32s3` が通るか | [S#] の「クラウドへの指摘」 |

- 確かめる人が NG を見つけたら、先へ進まずに書いて止まる（直すのは作った人）
- 数字は両方で出して、合わなければそれも書く
- 確かめていないことは「未確認」と書く（確かめたふりをしない）

## PC 側の待ち受け

PC の Claude Code で次を一度打つと、2分ごとに新しい指示を見に行く。Codex への指示（[X#]）も、PC の Claude が `codex exec` で Codex を呼んで片づける（2026-12-20 から。S#21・S#22 で動いたやり方）：

```
/loop 2m kingyo/firmware/BRIDGE.md の決まりで、ブランチ claude/lucid-babbage-kg3v6a を git pull する。
1. kingyo/firmware/TODO_FOR_CODEX.md に「未」の [X#] があれば、一番古いもの1つを、リポジトリのフォルダで次を実行して Codex に任せ、終わるまで待つ：
   codex exec --sandbox workspace-write "AGENTS.md の決まりで kingyo/firmware/TODO_FOR_CODEX.md の「未」の [X#] のうち一番古いものを1つだけやり、CODEX_LOG.md に [K#] を書き、その見出しを「済」にして。git の commit・push はしない（PC の Claude がする）。"
   終わったら、Codex の変更が AGENTS.md の決まりを守っているか（書き込み・シリアル操作をしていない、指示にないファイルを大きく変えていない）を git status と git diff で確かめ、自分で検査してから `codex: K#n …` の件名で commit・push する。おかしければ commit せず LOCAL_LOG.md に書いて止まる。
2. TODO_FROM_CLOUD.md に「未」の [C#] があれば、一番古いものからやる（「保留」は飛ばす。書き込みの前後はユーザーに聞いて止まる）。終わったら LOCAL_LOG.md に [S#] を書いて push する。
3. どちらもなければ何もしない。
```

- `codex exec` に `--full-auto` は無い（codex-cli 0.179.0）。`--sandbox workspace-write` では Codex は `.git` に書けないので、commit・push は PC の Claude がする
- Codex と PC の Claude が同時に push しないよう、Codex が終わってから Claude の作業をする（`codex exec` は終わるまで戻らない）
- 初めて使う前に一度、自分で `codex` を起動してログインだけ済ませておく
- 最初の1回は、Claude が「codex を実行していい？」と聞くので許可する

Claude を使わずに知らせだけ欲しいときは、PowerShell で `powershell -ExecutionPolicy Bypass -File kingyo\tools\bridge_watch.ps1` を動かしておく（新しい指示が来たら音と表示で知らせる）。

## クラウド側の待ち受け

クラウドは PC の push で自動では起きないので、予約で見に行く（2026-12-17 から）：
- **1 分ごと**：本体の書き込みなど、やり取りが続いている間（2026-12-23 のユーザーの指示「shellと常にコンタクトして」）。1 回の見張りは最大 2 時間
- **1 時間ごと**：見張りが切れた時の予備。24 時間 PC から何も来なければ止める

PC は、終わってからまとめてではなく、**区切りごと**（ビルドの結果・書き込みの前・書き込みの後・エラー）に LOCAL_LOG.md へ短く書いて push する。

急ぐときは、ユーザーがクラウドに「push した」と送れば、すぐ読む。

## Codex 側の待ち受け

PC の Claude が呼ばずに、自分で Codex を動かすときだけ使う。PC で Codex を起動し（リポジトリのフォルダで `codex`）、次を貼る。終わったら、新しい指示が来たときにもう一度同じ文を貼る：

```
AGENTS.md の決まりで、git pull して kingyo/firmware/TODO_FOR_CODEX.md に「未」の [X#] があれば一番古いものからやり、CODEX_LOG.md に [K#] を書いて push して。
```
