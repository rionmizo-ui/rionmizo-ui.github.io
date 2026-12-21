// fishref.cpp — Codex に渡す見本を書き出す（パソコン用）
//   ./fishref outdir
//   outdir/fish_<表情>_<色>.ppm … 新しい金魚（泳ぎの絵）を 1 倍で。背景はマゼンタ（透明にする色）
//   outdir/oldcard_<番号>.ppm   … いまのカードの絵の窓（126×83、オレンジ）。番号は古い番号（2026-12-21 より前の 49 種の並び）
//   outdir/oldstate_<名前>.ppm   … 形が変わる金魚の、いまの（古い描き方の）絵。2 倍（Codex に描き直してもらう見本）
#include "game.h"
#include "sprites.h"
#include "logic.h"
#include <cstdio>
#include <string>
using namespace kingyo;
static pix_t fb[160 * 240];
static void save(const std::string& fn, int x0, int y0, int w, int h) {
  FILE* f = fopen(fn.c_str(), "wb"); fprintf(f, "P6\n%d %d\n255\n", w, h);
  for (int y = y0; y < y0 + h; y++) for (int x = x0; x < x0 + w; x++) { uint32_t p = fb[y * 160 + x]; uint8_t d[3] = {(uint8_t)(p >> 16), (uint8_t)(p >> 8), (uint8_t)p}; fwrite(d, 1, 3, f); }
  fclose(f);
}
int main(int, char** argv) {
  std::string out = argv[1];
  Canvas c; c.attach(fb);
  static const char* COLS[6] = {"orange", "lime", "pink", "yellow", "sky", "purple"};
  struct E { const char* name; const char* opts; } EX[] = {
    {"idle", ""}, {"x", "eyes=x"}, {"closed", "eyes=closed"}, {"happy", "eyes=happy mouth=smile"},
    {"wide", "eyes=wide"}, {"o", "eyes=surprised mouth=o"}, {"dizzy", "eyes=dizzy"}, {"teary", "eyes=teary"},
    {"half", "eyes=sleepy"}, {"annoyed", "eyes=annoyed"}, {"open", "mouth=o"}, {"front", "front=true"}};
  for (auto& e : EX) for (int k = 0; k < 6; k++) for (int st = 1; st <= 3; st++) {
    c.setFill(0xff00ff); c.fillRect(0, 0, 160, 240);
    Opts o; o.parse(e.opts); o.set(F_color, COLS[k]); o.set(F_stage, st); o.set(F_t, 0); o.set(F_dir, 1);
    drawFish(c, 80, 120, o);
    save(out + "/fish_" + e.name + "_" + COLS[k] + "_s" + std::to_string(st) + ".ppm", 40, 80, 80, 80);
  }
  struct St { const char* name; const char* opts; } STS[] = {
    {"knot", "knot=true eyes=x"}, {"flat", "flat=true eyes=x"}, {"skeleton", "skeleton=true"}, {"bones", "bones=true"},
    {"trim", "trim=true eyes=teary"}, {"split", "split=true"}, {"sushi", "sushi=true eyes=x"}, {"ghost", "ghost=true"},
    {"bald", "bald=true"}, {"round", "round=true"}};
  useSpriteFish = false;
  for (auto& e : STS) {
    c.setFill(0xff00ff); c.fillRect(0, 0, 160, 240);
    Opts o; o.parse(e.opts); o.set(F_stage, 3); o.set(F_t, 0); o.set(F_dir, 1); o.set(F_scale, 2);
    drawFish(c, 80, 120, o);
    save(out + "/oldstate_" + e.name + ".ppm", 0, 40, 160, 160);
  }
  useSpriteFish = true;
  for (int id = 0; id < C_COUNT; id++) {
    c.setFill(0x5ecfb4); c.fillRect(0, 0, 160, 240);
    drawCard(c, id, false, id + 1, C_COUNT, "orange");
    char fn[64]; snprintf(fn, sizeof fn, "/oldcard_%02d.ppm", legacyIndex(id));   // 番号は古い番号（49 種の並び。TODO_FOR_CODEX の ref10/oldcard_NN と同じ） save(out + fn, 17, 65, 126, 83);
  }
  return 0;
}
