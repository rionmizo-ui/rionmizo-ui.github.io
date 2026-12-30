// alldeath_test.cpp — 死因を 1 つずつ起こして、演出 → 網 → カード → 図鑑 → 次の金魚 まで止まらずに進むか。メモリが増え続けないか
//   g++ -std=gnu++20 -O1 -DCANVAS_RGB888 -Isrc native/alldeath_test.cpp $(ls src/*.cpp | grep -v main.cpp) -o /tmp/alldeath_test && /tmp/alldeath_test
#define private public
#include "game.h"
#undef private
#include <malloc.h>
#include <stdio.h>
#include <set>
using namespace kingyo;
static pix_t fb[160 * 240];
int main() {
  int ng = 0, n = 0; std::set<int> seen; size_t mem[12] = {0}; Canvas c; c.attach(fb); double longest = 0; int lk = 0;
  Game* g = new Game(); seedRandom(5);   // 1 台で 40 種 × 12 周。本体と同じく、つづけて遊ぶ
  auto step = [&](int i) { g->frame(1 / 24.0); if (i % 4 == 0) g->render(c); };
  auto toPlay = [&] { for (int i = 0; i < 24 * 90; i++) { if (g->mode == M_PLAY && !g->busy && !g->ev && !g->hasVis) return true; if (i % 24 == 0) { if (g->mode == M_DEAD) { if (g->netReady) g->press(B_NET); } else if (g->mode != M_PLAY && g->mode != M_ENDING) g->press(B_FEED); } step(i); } return false; };
  for (int r = 0; r < 12; r++) {
    for (int k = 0; k < C_COUNT; k++) {
      if (causeRetired((CauseId)k)) continue;
      bool ok = false; int got = -1;
      for (int t = 0; t < (k == C_NETTED ? 80 : 5) && !ok; t++) {   // 起こす前に、くじで別の死に方をした時はやり直す
        if (!toPlay()) { printf("NG 遊べる所まで進まない（%s の前）mode %d\n", CAUSES[k].id, g->mode); ng++; break; }
        g->evAt = 1e9; g->visitAt = 1e9; g->rollPending = 0;
        if (k == C_NETTED) { g->press(B_NET); for (int j = 0; j < 24; j++) step(j); }   // 網は少し待ってから動く（同時押しの待ち）
        else if (CAUSES[k].kind == ENDING) g->debugEnding((CauseId)k); else g->debugDeath((CauseId)k);
        double t0 = g->T; int i = 0; for (; i < 24 * 70 && g->mode != M_CARD; i++) { if (g->mode == M_DEAD && g->netReady && i % 12 == 0) g->press(B_NET); step(i); }
        got = g->causeId; if (g->mode == M_CARD && got == k) { ok = true; if (g->T - t0 > longest) { longest = g->T - t0; lk = k; } }
      }
      n++; if (!ok) { printf("NG %s：mode %d 出た死因 %d\n", CAUSES[k].id, g->mode, got); ng++; continue; }
      if (!g->g->inZukan((CauseId)k)) { printf("NG %s：図鑑に入っていない\n", CAUSES[k].id); ng++; } seen.insert(k);
    }
    malloc_trim(0); mem[r] = mallinfo2().uordblks + mallinfo2().hblkhd;
  }
  printf("死因 %d 種・図鑑 %d 種・いちばん長い %s %.0f 秒・メモリ(KB)", (int)seen.size(), g->g->zukanCount(), CAUSES[lk].id, longest); size_t a = 0, b = 0;
  for (int r = 0; r < 12; r++) { printf(" %zu", mem[r] / 1024); if (r < 6) a = std::max(a, mem[r]); else b = std::max(b, mem[r]); }
  puts(""); bool leak = b > a * 1.1; if (leak) puts("NG 後半のほうがメモリを使っている");   // 絵の使い回しで上下するので、前半と後半の最大でくらべる
  puts(ng || leak || seen.size() != 40 ? "NG" : "ALL OK"); return 0;
}
