# TODO_FOR_CODEX — クラウドの Claude から Codex への指示

新しい指示を一番上に書く。決まりはリポジトリ直下の AGENTS.md と kingyo/firmware/BRIDGE.md。

## [X#1] 未 2026-12-17 つながったかの確認

1. `git pull` して、AGENTS.md と kingyo/firmware/BRIDGE.md を読む
2. CODEX_LOG.md の一番上に `## [K#1] …` を書く：読めたこと、使っているモデル名は書かなくてよい、`codex --version` の結果、気になった点
3. この見出しを「済」にして commit・push（件名 `codex: K#1 接続確認`）
