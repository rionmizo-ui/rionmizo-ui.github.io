# AGENTS.md — Codex への決まり（このリポジトリ）

このリポジトリでは、クラウドの Claude・PC の Claude・PC の Codex の 3 者が、GitHub のブランチ
`claude/lucid-babbage-kg3v6a` を通してやり取りする。詳しくは `kingyo/firmware/BRIDGE.md`。

## Codex の担当

- 指示は `kingyo/firmware/TODO_FOR_CODEX.md` に書かれる（`## [X#1] 未 …`）。**ここに「未」があるものだけ**やる
- 例外：ユーザーが `kingyo/firmware/art_prompts/CODEX_ART_TASK.md`（絵の指示書）を渡したときは、TODO になくても、その指示書の「やり方」に従って絵を描いてよい
- 結果は `kingyo/firmware/CODEX_LOG.md` の一番上に `## [K#1] 日時 X#1 の結果：…` で書く
- やり終えたら TODO_FOR_CODEX.md のその見出しの「未」を「済」にし、CODEX_LOG.md と一緒に commit・push する
  - commit の件名は `codex: K#1 …` で始める
  - **PC の Claude から `codex exec` で呼ばれたとき**（`.git` に書けない設定）は commit・push しない。ファイルを書き終えたら止まる。commit・push は PC の Claude がする
- 始める前に必ず `git pull`。push が断られたら `git pull --no-rebase` してから push し直す（force push しない）

## してはいけないこと

- ESP32 への書き込み（upload）・シリアル操作はしない（PC の Claude の担当）
- `TODO_FROM_CLOUD.md`・`LOCAL_LOG.md` は書きかえない（Claude どうしのやり取り）
- 指示にないファイルを大きく書きかえない。迷ったら CODEX_LOG.md に質問を書いて止まる
- PR を作らない。ほかのブランチに push しない
- ユーザーの実名・学籍番号・メールアドレス・パソコンのユーザー名（`C:\Users\名前` のパス）をファイルや commit に入れない（このリポジトリは公開）
- 既存のゲームやキャラクターの絵・名前をまねしない（オリジナルにする）

## 書き方

- 返事・記録は日本語。結論を先に、表を使い、不確かな所には「確信度：高／中／低」を付ける
- ゲームの描画を変えたら、できる範囲で `kingyo/firmware` のテスト（native のシーン比較）を回し、結果を書く
