// scenes.cpp — scenes.txt の場面を C++ 版で描いて RGB を書き出す（パソコン用）
// g++ -DCANVAS_RGB888 ... ; ./scenes scenes.txt out.bin
#include <stdio.h>
#include <string.h>
#include <string>
#include <vector>
#include <stdlib.h>
#include "../src/sprites.h"
using namespace kingyo;
// call 関数名 引数...
static void callFn(Canvas& ctx, char* s) {
  char name[64]; int used = 0; sscanf(s, "%63s %n", name, &used); s += used;
  double a[8] = {0}; std::string str[8]; int n = 0;
  char tok[128];
  while (n < 8 && sscanf(s, "%127s %n", tok, &used) == 1) {
    s += used;
    if (tok[0] == '\'') { str[n] = std::string(tok + 1, strlen(tok) - 2); }
    else if (!strcmp(tok, "true")) a[n] = 1; else if (!strcmp(tok, "false")) a[n] = 0; else a[n] = atof(tok);
    n++;
  }
  std::string nm = name;
  if (nm == "drawTank") drawTank(ctx, a[0], (int)a[1]);
  else if (nm == "drawGauge") drawGauge(ctx, a[0], a[1]);
  else if (nm == "drawBubble") drawBubble(ctx, a[0], a[1], a[2]);
  else if (nm == "drawPellet") drawPellet(ctx, a[0], a[1], str[2].empty() ? nullptr : str[2].c_str(), a[3]);
  else if (nm == "drawPoop") drawPoop(ctx, a[0], a[1]);
  else if (nm == "drawSmoke") drawSmoke(ctx, a[0], a[1], a[2]);
  else if (nm == "drawFumes") drawFumes(ctx, a[0], a[1], a[2]);
  else if (nm == "drawStars") drawStars(ctx, a[0], a[1], a[2]);
  else if (nm == "drawLightning") drawLightning(ctx, a[0], a[1], a[2]);
  else if (nm == "drawSparkles") drawSparkles(ctx, a[0], a[1], a[2], a[3]);
  else if (nm == "drawDrop") drawDrop(ctx, a[0], a[1]);
  else if (nm == "drawSuctionLines") drawSuctionLines(ctx, a[0], a[1], a[2]);
  else if (nm == "drawSplash") drawSplash(ctx, a[0], a[1], a[2]);
  else if (nm == "drawFlame") drawFlame(ctx, a[0], a[1], (int)a[2], a[3]);
  else if (nm == "drawPop") drawPop(ctx, a[0], a[1], a[2], a[3]);
  else if (nm == "drawMeteor") drawMeteor(ctx, a[0], a[1], a[2], a[3]);
  else if (nm == "drawCrater") drawCrater(ctx, a[0], a[1], a[2]);
  else if (nm == "drawThought") drawThought(ctx, a[0], a[1], str[2].c_str(), a[3]);
  else if (nm == "drawIconSlot") drawIconSlot(ctx, str[0].empty() ? nullptr : str[0].c_str());
  else if (nm == "drawIcon") drawIcon(ctx, a[0], a[1], str[2].c_str());
  else if (nm == "drawBadge") drawBadge(ctx, a[0], a[1], str[2].c_str());
  else if (nm == "drawBrush") drawBrush(ctx, a[0], a[1], a[2]);
  else if (nm == "drawNetBack" || nm == "drawNetFront") {   // call drawNetBack x y t sag tilt wet drip
    NetOpt o; o.t = a[2]; o.sag = a[3]; o.tilt = a[4]; o.wet = a[5] != 0; o.drip = a[6] != 0;
    (nm == "drawNetBack" ? drawNetBack : drawNetFront)(ctx, a[0], a[1], o);
  }
  else if (nm == "drawNet") {   // Back と Front を重ねる
    NetOpt o; o.t = a[2]; o.sag = a[3]; o.tilt = a[4]; o.wet = a[5] != 0; o.drip = a[6] != 0;
    drawNetBack(ctx, a[0], a[1], o); drawNetFront(ctx, a[0], a[1], o);
  }
  else fprintf(stderr, "unknown fn %s\n", name);
}
int main(int argc, char** argv) {
  useSpriteFish = false;   // JS（前の絵）と同じか比べるので
  gSoftOutline = getenv("KINGYO_SOFT") != nullptr;   // 2026-12-21 の やわらかい輪郭も JS にはないので切る（KINGYO_SOFT=1 で入れて見られる）。カニも作り直したので crab の場面はずれる
  FILE* f = fopen(argv[1], "r");
  FILE* out = fopen(argv[2], "wb");
  static uint32_t fb[160 * 240];
  Canvas ctx; ctx.attach(fb);
  char line[1024]; int n = 0;
  while (fgets(line, sizeof line, f)) {
    char* s = line; while (*s == ' ') s++;
    if (!*s || *s == '#' || *s == '\n') continue;
    s[strcspn(s, "\r\n")] = 0;
    char cmd[32]; double x = 0, y = 0; int used = 0;
    sscanf(s, "%31s %lf %lf %n", cmd, &x, &y, &used);
    ctx.resetTransform(); ctx.globalAlpha = 1;
    ctx.setFill(0x5fcfb8); ctx.fillRect(0, 0, 160, 240);
    spritesFrameStart();
    if (!strcmp(cmd, "fish")) { Opts o; o.parse(s + used); drawFish(ctx, x, y, o); }
    else if (!strcmp(cmd, "call")) callFn(ctx, s + 5);
    else if (!strcmp(cmd, "die")) {   // die x y 死に方 コマ 項目=値...
      char k[32]; int f = 0, u2 = 0; sscanf(s + used, "%31s %d %n", k, &f, &u2);
      Opts o; o.parse(s + used + u2); o.dieK = dieSeqIndex(k); o.dieF = f; o.v[F_die].t = V_NUM; drawFish(ctx, x, y, o);
    }
    static uint8_t buf[160 * 240 * 3];
    for (int i = 0; i < 160 * 240; i++) { buf[i * 3] = fb[i] >> 16; buf[i * 3 + 1] = (fb[i] >> 8) & 255; buf[i * 3 + 2] = fb[i] & 255; }
    fwrite(buf, 1, sizeof buf, out); n++;
  }
  fclose(out);
  printf("%d scenes\n", n);
}
