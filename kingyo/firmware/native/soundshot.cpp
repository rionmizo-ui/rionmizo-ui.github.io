// soundshot.cpp — 効果音と曲を 1 つずつ、本体と同じ計算で WAV に書き出す（パソコン用）
// g++ -std=gnu++20 -O1 -DCANVAS_RGB888 -Isrc native/soundshot.cpp $(ls src/*.cpp | grep -v main.cpp) -o /tmp/soundshot
// 使い方: ./soundshot outdir s:eat s:plop b:main ...（s=効果音、b=曲）
#include "../src/audio.h"
#include <stdio.h>
#include <string>
#include <vector>
using namespace kingyo;
int main(int argc, char** argv) {
  for (int i = 2; i < argc; i++) {
    std::string a = argv[i]; bool bgm = a[0] == 'b'; std::string n = a.substr(2);
    Audio* au = new Audio(); au->init();
    int16_t buf[256]; std::vector<int16_t> pcm;
    auto go = [&](double sec, bool keep) { for (int k = 0; k < sec * Audio::SR / 256; k++) { if (k % 4 == 0) au->schedule(); au->render(buf, 256, 32000); if (keep) pcm.insert(pcm.end(), buf, buf + 256); } };
    if (bgm) { au->setSong(n.c_str()); go(20, true); } else { go(0.1, false); au->play(n.c_str()); go(2.4, true); }
    std::string fn = std::string(argv[1]) + "/" + (bgm ? "b_" : "s_") + n + ".wav";
    FILE* f = fopen(fn.c_str(), "wb"); uint32_t d = pcm.size() * 2, v;
    auto u32 = [&](uint32_t x) { v = x; fwrite(&v, 4, 1, f); }; auto u16 = [&](uint16_t x) { fwrite(&x, 2, 1, f); };
    fwrite("RIFF", 4, 1, f); u32(36 + d); fwrite("WAVEfmt ", 8, 1, f); u32(16); u16(1); u16(1); u32(Audio::SR); u32(Audio::SR * 2); u16(2); u16(16); fwrite("data", 4, 1, f); u32(d);
    fwrite(pcm.data(), 2, pcm.size(), f); fclose(f);
    int pk = 0; for (int16_t x : pcm) pk = std::max(pk, abs(x)); printf("%s %d\n", a.c_str(), pk);
    delete au;
  }
}
