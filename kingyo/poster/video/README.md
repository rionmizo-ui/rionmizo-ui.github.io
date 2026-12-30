# PR 動画（67.5 秒・1920×1080・30fps）

学科の決まりの「正片」の部分。前後の Student ID・Intro・WARNING・Outro は学科の画面をあとでつなぐ。動画そのものはリポジトリに入れない。

1. `clip.cpp`：ゲームを動かして、場面ごとの画面と音を書き出す（ゲームの中身は変えない）
2. `make_pv.py`：それを組んで mp4 にする。文字・順番・長さはここで直す

```bash
cd kingyo/poster/video; S=/tmp/pv; mkdir -p $S
g++ -std=c++20 -O2 -DCANVAS_RGB888 -I../../firmware/src clip.cpp $(ls ../../firmware/src/*.cpp | grep -v main.cpp) -o $S/clip
python3 -c "import re;exec(re.search(r'^CLIPS = .*', open('make_pv.py').read(), re.M)[0]);[print(k, v) for k, v in CLIPS.items()]" | xargs -L1 sh -c "$S/clip \$0 \$1 $S/\$0 2>$S/\$0.log"
python3 make_pv.py $S $S/byebye_PV.mp4                 # 書き出し（約 30 秒）
python3 make_pv.py $S $S/check.png 200,400,1300        # 指定したコマだけ見る
```
