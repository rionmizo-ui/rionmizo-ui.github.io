# bridge_watch.ps1 — クラウドからの新しい指示（TODO_FROM_CLOUD.md）を1分ごとに見張って、来たら音と表示で知らせる
# 使い方：リポジトリのフォルダで  powershell -ExecutionPolicy Bypass -File kingyo\tools\bridge_watch.ps1
$branch = "claude/lucid-babbage-kg3v6a"
$file = "kingyo/firmware/TODO_FROM_CLOUD.md"
$last = ""
Write-Host "クラウドからの指示を見張っています（Ctrl+C で終了）"
while ($true) {
  git fetch -q origin $branch 2>$null
  $hash = git rev-parse "origin/${branch}:$file" 2>$null
  if ($hash -and $hash -ne $last) {
    if ($last -ne "") {
      [console]::beep(880, 300); [console]::beep(1320, 300)
      Write-Host ""
      Write-Host ("[{0}] クラウドから新しい指示が来ました：" -f (Get-Date -Format "HH:mm"))
      git show "origin/${branch}:$file" | Select-String -Pattern '^## \[C#' | Select-Object -First 3 | ForEach-Object { Write-Host ("  " + $_.Line) }
      Write-Host "  → PC の Claude に「BRIDGE.md の決まりで新しい指示をやって」と頼んでください"
    }
    $last = $hash
  }
  Start-Sleep -Seconds 60
}
