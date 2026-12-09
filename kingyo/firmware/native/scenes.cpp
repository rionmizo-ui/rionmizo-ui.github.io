// scenes.cpp — scenes.txt の場面を C++ 版で描いて RGB を書き出す（パソコン用）
// g++ -DCANVAS_RGB888 ... ; ./scenes scenes.txt out.bin
#include <stdio.h>
#include <string.h>
#include <string>
#include <vector>
#include "../src/sprites.h"
using namespace kingyo;
int main(int argc, char** argv) {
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
    static uint8_t buf[160 * 240 * 3];
    for (int i = 0; i < 160 * 240; i++) { buf[i * 3] = fb[i] >> 16; buf[i * 3 + 1] = (fb[i] >> 8) & 255; buf[i * 3 + 2] = fb[i] & 255; }
    fwrite(buf, 1, sizeof buf, out); n++;
  }
  fclose(out);
  printf("%d scenes\n", n);
}
