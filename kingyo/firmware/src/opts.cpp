// opts.cpp — opts.h の中身（自動生成の名前表と parse / over）
#include "opts.h"
#include <stdio.h>

namespace kingyo {

const char* const F_NAMES[F_COUNT] = { "_bob", "_cheeks", "_dk", "_eye", "_mouth", "_roll", "_rollA", "_rsy", "_squint", "alpha", "angry", "ax", "ay", "balloon", "bald", "belly", "bird", "blink", "blinkF", "blush", "boiled", "bolt", "bones", "brows", "bubble", "bubblegone", "bubbly", "bug", "bulge", "bulgeCol", "burnt", "butterfly", "c", "cat", "catfish", "cheeks", "chew", "chewF", "color", "dig", "dir", "dizzy", "dragon", "drip", "drown", "duck", "eatF", "eyes", "fish", "fishman", "flash", "flat", "flee", "flip", "floataway", "flower", "flowerStage", "fly", "frame", "front", "frozen", "fumes", "fx", "ghost", "giant", "glitch", "gone", "haircut", "halo", "handle", "happy", "hermit", "hiccupfly", "hide", "icon", "instant", "jump", "jumpout", "knife", "knot", "knotted", "legLen", "legs", "len", "lightning", "loach", "look", "mark", "meteor", "mirror", "mom", "moss", "mouth", "netted", "nowake", "offx", "offy", "open", "overeat", "overhere", "overpolished", "palette", "phase", "photo", "photoEyes", "photoMouth", "pigeon", "pinch", "poison", "possessed", "props", "puff", "rec", "rollF", "rot", "round", "sag", "scale", "shine", "shock", "skeleton", "smoke", "soul", "spark", "sparkle", "spiky", "split", "splitBody", "squashed", "stage", "star", "stars", "steam", "still", "stone", "stuck", "suck", "sucked", "surpF", "surprised", "sushi", "sweat", "swimF", "swimF8", "sx", "sy", "t", "tilt", "top", "trim", "turn", "turnF", "variant", "wag", "wand", "wet", "white", "wings", "worm", "wrinkles", "zen", "_fp", "_pal", "_gm", "_shrink", "die", "wave", "tint" };

F fieldByName(const char* name) {
  for (int i = 0; i < F_COUNT; i++) if (!strcmp(F_NAMES[i], name)) return (F)i;
  return F_COUNT;
}

const char* intern(const char* s, int len) {
  struct Node { Node* next; char str[1]; };
  static Node* head = nullptr;
  if (len < 0) len = (int)strlen(s);
  for (Node* n = head; n; n = n->next) if ((int)strlen(n->str) == len && !strncmp(n->str, s, len)) return n->str;
  Node* n = (Node*)malloc(sizeof(Node) + len);
  memcpy(n->str, s, len); n->str[len] = 0; n->next = head; head = n;
  return n->str;
}

Opts& Opts::parse(const char* spec) {
  const char* p = spec;
  while (*p) {
    while (*p == ' ') p++;
    if (!*p) break;
    const char* k = p; while (*p && *p != '=' && *p != ' ') p++;
    char key[32]; int kl = (int)(p - k); if (kl > 31) kl = 31; memcpy(key, k, kl); key[kl] = 0;
    const char* val = "true"; int vl = 4;
    if (*p == '=') { p++; val = p; while (*p && *p != ' ') p++; vl = (int)(p - val); }
    F f = fieldByName(key);
    if (f == F_COUNT) { fprintf(stderr, "opts: unknown field %s\n", key); continue; }
    char vb[64]; if (vl > 63) vl = 63; memcpy(vb, val, vl); vb[vl] = 0;
    if (!strcmp(vb, "true")) setb(f, true);
    else if (!strcmp(vb, "false")) setb(f, false);
    else if (!strcmp(vb, "null")) setNull(f);
    else if (vb[0] == '\'') set(f, intern(vb + 1, vl - 2));
    else { char* e; double d = strtod(vb, &e); if (*e || e == vb) set(f, intern(vb, vl)); else set(f, d); }
  }
  return *this;
}

Opts& Opts::over(const Opts& b) {
  for (int i = 0; i < F_COUNT; i++) if (b.v[i].t != V_UNDEF) v[i] = b.v[i];
  if (b.v[F__fp].t != V_UNDEF) fp = b.fp;
  if (b.v[F__pal].t != V_UNDEF) pal = b.pal;
  if (b.v[F__gm].t != V_UNDEF) gm = b.gm;
  if (b.v[F__shrink].t != V_UNDEF) { shrink[0] = b.shrink[0]; shrink[1] = b.shrink[1]; }
  if (b.v[F_die].t != V_UNDEF) { dieK = b.dieK; dieF = b.dieF; }
  if (b.v[F_wave].t != V_UNDEF) { waveAmp = b.waveAmp; waveLen = b.waveLen; waveT = b.waveT; waveSpeed = b.waveSpeed; }
  if (b.v[F_tint].t != V_UNDEF) { tintCol = b.tintCol; tintK = b.tintK; }
  return *this;
}

}  // namespace kingyo
