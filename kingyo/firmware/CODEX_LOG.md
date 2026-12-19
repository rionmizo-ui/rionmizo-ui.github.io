# CODEX_LOG — Codex の作業記録

新しい記録を一番上に追記する。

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
