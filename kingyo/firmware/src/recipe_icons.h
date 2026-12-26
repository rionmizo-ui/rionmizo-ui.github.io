// recipe_icons.h — 死に方・結末の「おしかた」と「ヒント」を、文字ではなくアイコンと数字の式で書いた表（その27）
// 書き方（ui.cpp の drawFormula）：空白で区切る
//   @名前   アイコン（ui.cpp の iconGrid にあるもの、なければ art/new/icon/名前.png。どちらもなければ「？」の仮の枠）
//   @名前!  そのアイコンに × を重ねる（「押さない」「ならない」）
//   それ以外 ドット絵の数字と記号：0-9  /（分の）  s（秒）  ^（以上。上向きの三角）  _（以下。下向きの三角）  x（かける）  v（✓）  ?
// おしかた：その死に方を見たあとにだけ出す（正確）。ヒント：まだ見ていないものに出す（アイコンだけ。後ろに ? が付く）
#pragma once
namespace kingyo {
struct RecipeIcons { const char* recipe; const char* hint; };
static const RecipeIcons RECIPE_ICONS[] = {
  {"@baby 1/50", "@baby"},                         // 0  入ってきた瞬間
  {"@p_poison 1/250", "@p_poison"},                // 1  毒の粒
  {"@p_ice 1/250", "@p_ice"},                      // 2  冷たい粒
  {"@p_seed 1/250", "@p_seed"},                    // 3  種
  {"@p_hot 1/250", "@p_hot"},                      // 4  熱い粒
  {"@p_spark 1/250", "@p_spark"},                  // 5  ビリビリの粒
  {"@dirty @clean 1/8", "@dirty"},                 // 6  よごれた時のそうじ
  {"@clean 9^", "@shine"},                         // 7  そうじ 9 回以上（2026-12-24 から結末）
  {"@t_pet 1/29", "@t_pet"},                       // 8  ふれあい「撫でる」
  {"", ""},                                        // 9 消した死に方（番号だけ残す）
  {"@t_spin 1/13", "@t_spin"},                     // 10 ふれあい「回転」
  {"@t_bubble 1/11", "@t_bubble"},                 // 11 ふれあい「泡」
  {"@t_puff 1/10", "@t_puff"},                     // 12 ふれあい「ふくらむ」
  {"@net 1/17", "@net"},                           // 13 網
  {"@clock @g_bonk 1/3", "@g_bonk"},               // 14 放置→ごつん
  {"", ""},                                        // 15 消した死に方（番号だけ残す）
  {"", ""},                                        // 16 消した死に方（番号だけ残す）
  {"@clock @g_nap 1/3", "@g_nap"},                 // 17 放置→うたた寝
  {"@t_rocket 1/15", "@t_rocket"},                 // 18 ふれあい「ロケット」ではしゃぎすぎ（2026-12-21 まで地震）
  {"@ev_ufo @net!", "@ev_ufo"},                    // 19 UFO で網を押さない
  {"@ev_chef @clean!", "@ev_chef"},                // 20 板前の手でそうじを押さない
  {"", ""},                                        // 21 消した死に方（番号だけ残す）
  {"@ev_ghost @food!", "@ev_ghost"},               // 22 おばけでごはんを押さない
  {"@ev_hook @food!", "@ev_hook"},                 // 23 釣り針でごはんを押さない
  {"@ev_heat @clean!", "@ev_heat"},                // 24 猛暑でそうじを押さない
  {"@ev_camera @touch!", "@ev_camera"},            // 25 カメラでふれあいを押さない
  {"", ""},                                        // 26 消した死に方（番号だけ残す）
  {"@v_crab @touch", "@v_crab"},                      // 27 お客さん カニ
  {"@v_turtle @touch", "@v_turtle"},                  // 28 お客さん カメ
  {"@v_loach @touch", "@v_loach"},                    // 29 お客さん ドジョウ
  {"@v_catfish @touch", "@v_catfish"},                // 30 お客さん ナマズ
  {"@v_shrimp @touch", "@v_shrimp"},                  // 31 お客さん エビ
  {"@btn 4/1s x3", "@btn"},                        // 32 同じボタンを 1 秒に 4 回、を 3 度
  {"", ""},                                        // 33 消した死に方（番号だけ残す）
  {"@clock 8^ @food 2^ @clean 0", "@clock @dirty"},   // 34 放置 8 以上・ごはん 2 以上・そうじ 0
  {"@clean 6 @clock 6 @food 3", "@clean @clock"},  // 35 そうじと放置が半々（お手本の回数）
  {"@clock 8^ @food 2^ @clean 1^", "@clock @clean"},   // 36 放置 8 以上・ごはん 2 以上・そうじ 1 以上
  {"@clock 8^ @food 1_", "@hungry"},               // 37 放置 8 以上・ごはん 1 以下
  {"@food 9^", "@food"},                           // 38 ごはん 9 回以上
  {"@touch 9^", "@touch"},                         // 39 ふれあい 9 回以上
  {"@full", "@full"},                              // 40 ふつうに育てる（いつでも出る）
  {"@food 5 @touch 5 @clean 5", "@shine @food @touch @clean"},   // 41 ぴったり 5 回ずつ（よごれ 0 も要る）
  {"@want 5^ @p_gold", "@want"},                   // 42 ほしい物に 5 回こたえる → 金の粒を食べる
  {"", ""},                                        // 43 消した死に方（番号だけ残す）
  {"@food 7 @touch 7 @clean 1", "@food @touch"},   // 44 ごはんとふれあいだけ（お手本の回数）
  {"@food 6 @touch 6 @clean 3", "@food @touch @clean"},   // 45 そうじ 2〜3 回（お手本の回数）
  {"@v_frog @touch", "@v_frog"},                   // 46 お客さん カエル（合図の外でふれあい）
};
}  // namespace kingyo
