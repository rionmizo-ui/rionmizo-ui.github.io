// opts.h — JS の opts（自由な項目のオブジェクト）を C++ でまねる。項目は sprites.js で使う名前すべて（自動生成）
// 値は「なし(undefined) / null / 真偽 / 数 / 文字列」。merge は JS の merge(a, b) と同じ（b の undefined 以外で上書き）
#pragma once
#include "real.h"
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "grid.h"

namespace kingyo {

enum F : uint16_t {
  F__bob,
  F__cheeks,
  F__dk,
  F__eye,
  F__mouth,
  F__roll,
  F__rollA,
  F__rsy,
  F__squint,
  F_alpha,
  F_angry,
  F_ax,
  F_ay,
  F_balloon,
  F_bald,
  F_belly,
  F_bird,
  F_blink,
  F_blinkF,
  F_blush,
  F_boiled,
  F_bolt,
  F_bones,
  F_brows,
  F_bubble,
  F_bubblegone,
  F_bubbly,
  F_bug,
  F_bulge,
  F_bulgeCol,
  F_burnt,
  F_butterfly,
  F_c,
  F_cat,
  F_catfish,
  F_cheeks,
  F_chew,
  F_chewF,
  F_color,
  F_dig,
  F_dir,
  F_dizzy,
  F_dragon,
  F_drip,
  F_drown,
  F_duck,
  F_eatF,
  F_eyes,
  F_fish,
  F_fishman,
  F_flash,
  F_flat,
  F_flee,
  F_flip,
  F_floataway,
  F_flower,
  F_flowerStage,
  F_fly,
  F_frame,
  F_front,
  F_frozen,
  F_fumes,
  F_fx,
  F_ghost,
  F_giant,
  F_glitch,
  F_gone,
  F_haircut,
  F_halo,
  F_handle,
  F_happy,
  F_hermit,
  F_hiccupfly,
  F_hide,
  F_icon,
  F_instant,
  F_jump,
  F_jumpout,
  F_knife,
  F_knot,
  F_knotted,
  F_legLen,
  F_legs,
  F_len,
  F_lightning,
  F_loach,
  F_look,
  F_mark,
  F_meteor,
  F_mirror,
  F_mom,
  F_moss,
  F_mouth,
  F_netted,
  F_nowake,
  F_offx,
  F_offy,
  F_open,
  F_overeat,
  F_overhere,
  F_overpolished,
  F_palette,
  F_phase,
  F_photo,
  F_photoEyes,
  F_photoMouth,
  F_pigeon,
  F_pinch,
  F_poison,
  F_possessed,
  F_props,
  F_puff,
  F_rec,
  F_rollF,
  F_rot,
  F_round,
  F_sag,
  F_scale,
  F_shine,
  F_shock,
  F_skeleton,
  F_smoke,
  F_soul,
  F_spark,
  F_sparkle,
  F_spiky,
  F_split,
  F_splitBody,
  F_squashed,
  F_stage,
  F_star,
  F_stars,
  F_steam,
  F_still,
  F_stone,
  F_stuck,
  F_suck,
  F_sucked,
  F_surpF,
  F_surprised,
  F_sushi,
  F_sweat,
  F_swimF,
  F_swimF8,
  F_sx,
  F_sy,
  F_t,
  F_tilt,
  F_top,
  F_trim,
  F_turn,
  F_turnF,
  F_variant,
  F_wag,
  F_wand,
  F_wet,
  F_white,
  F_wings,
  F_worm,
  F_wrinkles,
  F_zen,
  F__fp,
  F__pal,
  F__gm,
  F__shrink,
  F_die,
  F_wave,
  F_tint,
  F_COUNT
};
extern const char* const F_NAMES[F_COUNT];
F fieldByName(const char* name);   // 見つからなければ F_COUNT

enum VT : uint8_t { V_UNDEF = 0, V_NULL, V_BOOL, V_NUM, V_STR };
struct V { real n; const char* s; uint8_t t; };

// 金魚のパレット（B 体 D 影 L 明るい P お腹 F ひれ W 白目 K 輪郭 M ML MS くちびる VF 足びれ）。0 = なし
struct Pal { Col B, D, L, P, F, W, K, M, ML, MS, VF; };
// ひれのポーズ（keyframes の _fp）。has は tl が指定されたか
struct FP { real bend, ts, tr, tl, ty, dl, dh, pa, ps, fw, sway, dy; bool hasTl; };
struct Grid;
struct Opts;
struct Stage;
typedef Grid* (*GmFn)(Grid* g, const Opts& o, const Stage& S, int frame, int tframe, bool isFront);

struct Opts {
  V v[F_COUNT];
  // 特別な項目（v[F_x].t で「あり」を表す）
  FP fp;                  // _fp
  const Pal* pal = nullptr;   // _pal
  GmFn gm = nullptr;      // _gm
  real shrink[2] = {1, 1};  // _shrink
  int dieK = -1, dieF = 0;    // die: {k, f}
  real waveAmp = 2, waveLen = 0.25, waveT = 0, waveSpeed = 8;   // wave
  Col tintCol = 0; real tintK = 0;   // tint

  Opts() { memset(v, 0, sizeof(v)); memset(&fp, 0, sizeof(fp)); }
  // 読む
  inline VT type(F f) const { return (VT)v[f].t; }
  inline bool undef(F f) const { return v[f].t == V_UNDEF; }
  inline bool isNull(F f) const { return v[f].t <= V_NULL; }       // == null（undefined か null）
  inline bool has(F f) const { return v[f].t >= V_BOOL; }          // != null
  inline bool b(F f) const {
    const V& x = v[f];
    switch (x.t) { case V_BOOL: return x.n != 0; case V_NUM: return x.n != 0 && x.n == x.n; case V_STR: return x.s && x.s[0]; default: return false; }
  }
  inline real num(F f) const {   // +o.x
    const V& x = v[f];
    switch (x.t) { case V_UNDEF: return NAN; case V_NULL: return 0; case V_BOOL: case V_NUM: return x.n;
      default: { if (!x.s || !x.s[0]) return 0; char* e; real d = strtod(x.s, &e); return *e ? NAN : d; } }
  }
  inline real nor(F f, real d) const { real x = num(f); return (x != 0 && x == x) ? x : d; }   // +o.x || d
  inline const char* str(F f) const { return v[f].t == V_STR ? v[f].s : nullptr; }
  inline bool is(F f, const char* lit) const { return v[f].t == V_STR && v[f].s && !strcmp(v[f].s, lit); }
  inline bool isTrue(F f) const { return v[f].t == V_BOOL && v[f].n != 0; }
  inline bool isFalse(F f) const { return v[f].t == V_BOOL && v[f].n == 0; }
  // 書く
  inline Opts& set(F f, real n) { v[f].t = V_NUM; v[f].n = n; v[f].s = nullptr; return *this; }
  inline Opts& set(F f, int n) { return set(f, (real)n); }
#ifdef KINGYO_FLOAT
  inline Opts& set(F f, double n) { return set(f, (real)n); }
#endif
  inline Opts& setb(F f, bool b) { v[f].t = V_BOOL; v[f].n = b ? 1 : 0; v[f].s = nullptr; return *this; }
  inline Opts& set(F f, const char* s) { if (!s) { v[f].t = V_NULL; v[f].s = nullptr; } else { v[f].t = V_STR; v[f].s = s; } v[f].n = 0; return *this; }
  inline Opts& setNull(F f) { v[f].t = V_NULL; v[f].s = nullptr; v[f].n = 0; return *this; }
  inline Opts& unset(F f) { v[f].t = V_UNDEF; v[f].s = nullptr; v[f].n = 0; return *this; }
  inline Opts& copyField(const Opts& o, F f) { v[f] = o.v[f]; return *this; }
  // 文字列で項目を書く（"eyes=x flip=1 sx=1.35 mouth=tongue ..."）。データ表・テスト用
  Opts& parse(const char* spec);
  // ほかの Opts を上書き（JS の merge(this, b) と同じ）
  Opts& over(const Opts& b);
};
inline Opts merge(const Opts& a, const Opts& b) { Opts r = a; r.over(b); return r; }
// 文字列を固定の置き場にしまう（parse で使う）
const char* intern(const char* s, int len = -1);

}  // namespace kingyo
