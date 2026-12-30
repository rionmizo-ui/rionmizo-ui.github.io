// roll_test.cpp — エンドロールの試験（隠しコマンド・とばす・30/40 種目・記録を変えない）
//   g++ -std=gnu++20 -O1 -DCANVAS_RGB888 -Isrc native/roll_test.cpp $(ls src/*.cpp | grep -v main.cpp) -o /tmp/roll_test && /tmp/roll_test
#define private public
#include "game.h"
#undef private
#include <stdio.h>
#include <string>
using namespace kingyo;
static int ng=0; static void ck(bool b,const char*s){ printf("%s %s\n",b?"OK":"NG",s); ng+=!b; }
static pix_t fb[160*240];
static void run(Game*g,double t){ Canvas c; c.attach(fb); for(int i=0;i<t*30;i++){ g->frame(1/30.0); if(i%3==0) g->render(c);} }
static Game* title(int s){ seedRandom(s); Game*g=new Game(); run(g,1); return g; }
static Game* play(int s,int n){ Game*g=title(s); for(int p=0;p<n;p++) g->g->record(zukanAt(p)); for(int i=0;i<1500&&!(g->mode==M_PLAY&&!g->busy);i++){ if(g->mode==M_TITLE&&i%10==0) g->press(B_FEED); g->update(1/30.0);} return g; }
static int saves=0;
int main(){
 { Game*g=title(1); uint64_t z=g->g->zukan; g->onSave=[](const Logic&){saves++;}; for(int i=0;i<5;i++){ g->press(B_NET); run(g,.3);} ck(g->mode==M_TITLE&&g->titlePage==1,"緑 5 回ではメニューが開いているだけ"); g->press(B_NET); ck(g->mode==M_ROLL&&g->rollFull&&g->rollIds.size()==40,"6 回目で全部の版"); printf("  全部の版 %.0f 秒\n",(double)g->rollEnd()); run(g,g->rollEnd()+60); ck(g->mode==M_ROLL,"終わっても、またねのまま"); g->press(B_CLEAN); ck(g->mode==M_TITLE&&g->titlePage==0,"1 回押すとスタート画面"); ck(g->g->zukan==z&&g->g->fishNo==0&&!saves,"図鑑・匹数を変えない・セーブしない"); g->press(B_FEED); run(g,.5); ck(g->mode!=M_ROLL&&g->mode==M_TITLE&&g->titlePage==2,"そのあと、ふつうに始められる"); }
 { Game*g=title(2); for(int i=0;i<8;i++){ g->press(B_NET); run(g,1.5);} ck(g->mode==M_TITLE,"ゆっくり押しても出ない"); for(int i=0;i<4;i++) g->press(B_NET); g->press(B_CLEAN); ck(g->mode==M_TITLE,"途中でちがうボタン"); }
 { Game*g=title(3); for(int i=0;i<6;i++) g->press(B_NET); run(g,3); g->press(B_NET); run(g,3); g->press(B_FEED); run(g,.5); g->press(B_CLEAN); ck(g->mode==M_ROLL,"2 回ではとばさない"); run(g,3); g->press(B_FEED); run(g,.5); g->press(B_FEED); ck(g->mode==M_ROLL,"間があくと数え直し"); run(g,.5); g->press(B_NET); double r=g->T-g->rollT, l=g->rollEnd()-r; ck(g->mode==M_ROLL&&l>13&&l<14.5,"3 回でとばすと、ありがとうの場面へ");
   for(int i=0;i<8;i++) { g->press(B_FEED); run(g,.2); } ck(g->mode==M_ROLL,"押しすぎても、ありがとうは飛ばない"); run(g,1.5);
   run(g,120); ck(g->mode==M_ROLL,"さわらなければ 2 分たっても、またねのまま"); g->press(B_TOUCH); ck(g->mode==M_TITLE,"1 回押すとスタート画面");
   for(int i=0;i<6;i++) g->press(B_NET); run(g,2); for(int i=0;i<3;i++) g->press(B_NET); run(g,15); ck(g->mode==M_ROLL,"とばしたあとも、押すまでそのまま"); g->press(B_FEED); ck(g->mode==M_TITLE,"餌でもスタート画面");
   g->startRoll(false); run(g,2); for(int i=0;i<3;i++) g->press(B_NET); ck(g->mode==M_TITLE,"短い版は、とばすとスタート画面"); }
 for(int n:{28,29,30,38,39}){ Game*g=play(10+n,n); CauseId id=zukanAt(n); g->debugCard(id); run(g,5); bool want=n==29||n==39; g->press(B_NET); run(g,.5); ck(g->mode==M_ZUKAN,"カードから図鑑"); g->press(B_NET); run(g,.5); g->press(B_FEED); run(g,.2); ck((g->mode==M_ROLL)==want&&(!want||g->rollFull==(n==39)),(std::to_string(n+1)+" 種目のあと").c_str()); if(want){ printf("  %.0f 秒\n",(double)g->rollEnd()); if(n==29) ck(g->rollIds.size()==10,"短い版は 10 種"); run(g,g->rollEnd()+.5); if(n==39){ ck(g->mode==M_ROLL,"またねのまま"); g->press(B_NET); } ck(g->mode==M_TITLE,"スタート画面へ"); int no=g->g->fishNo; for(int i=0;i<900&&g->mode!=M_PLAY;i++){ if(g->mode==M_TITLE&&i%10==0) g->press(B_FEED); g->update(1/30.0);} ck(g->g->fishNo==no+1,"つぎの金魚で続けられる"); } }
 { Game*g=play(77,29); g->debugDeath(zukanAt(29)); for(int i=0;i<1200&&!g->netReady;i++) g->frame(1/30.0); g->press(B_CLEAN); g->press(B_NET); run(g,.2); ck(g->mode==M_MENU,"死んだあとのメニュー"); g->press(B_TOUCH); ck(g->mode==M_ROLL,"30 種目でタイトルにもどる → 先にエンドロール"); }
 puts(ng?"NG":"ALL OK"); return ng; }
