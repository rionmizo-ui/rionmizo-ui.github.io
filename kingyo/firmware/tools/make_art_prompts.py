# make_art_prompts.py — ART_SPEC.md の中身から、絵を作るプロンプトを 1 つずつ作る
#   出力：art_prompts/IMAGE_*.md（画像生成 AI 用）・art_prompts/CODEX_*.md（Codex 用）。区分ごとにファイルを分ける
#   どちらも「英語のプロンプト」と「日本語訳」を別のコードブロックで出す。省略なしでそのままコピペできる
#   使い方：python3 tools/make_art_prompts.py（kingyo/firmware で）
import os
import json

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)

# ---------------- 共通 ----------------
STYLE_EN = (
    "Pixel art sprite for a cute, goofy goldfish-keeping handheld game (screen 160x240). "
    "Match the attached style reference goldfish exactly: a chubby, almost round orange goldfish seen from the side with its head on the LEFT, "
    "TWO big round googly eyes side by side on the face (white with a small black dot pupil), thick red oval lips with a dark line for the mouth, "
    "a curved line on the cheek, a light peach belly, a small dorsal fin and a fan-shaped tail with thin line marks, "
    "and two tiny stubby orange feet under the body. "
    "Colors: body #fe8b1a, body shade #f37017, belly #ffd8b8, lips #f04a2a, eye white #ffffff, pupils and outline near-black brown #1e0a05. "
    "Thick dark outline around every shape, bold chunky pixels, flat colors (one shade per color), simple and readable. "
    "Hard pixel edges: no anti-aliasing, no blur, no soft shadows, no gradients, no glow, no semi-transparent pixels. "
    "Every pixel is a clean square on one grid, and the pixel size is the same in every frame. "
    "No text, no numbers, no frame borders, no watermark."
)
STYLE_JA = (
    "かわいくてとぼけた金魚育成ゲーム（画面 160×240）のドット絵。"
    "添付した画風の参考の金魚とまったく同じ絵柄にする：ほぼまんまるのオレンジの金魚を横から見て、頭は左。"
    "顔には大きなまるいぎょろ目が 2 つ並ぶ（白目に小さな黒い点の黒目）、厚い赤いだ円のくちびるに口の線、"
    "ほっぺに曲線、明るいピーチ色のおなか、細い線の入った小さな背びれと扇形の尾、"
    "体の下に小さなずんぐりしたオレンジの足が 2 つ。"
    "色：体 #fe8b1a、体のかげ #f37017、おなか #ffd8b8、くちびる #f04a2a、白目 #ffffff、黒目と輪郭は黒に近いこげ茶 #1e0a05。"
    "どの形にも太い暗い輪郭、大きめのドット、べた塗り（1 色につきかげ 1）、かんたんで見やすく。"
    "ふちはくっきり：ぼかし・なめらか処理・やわらかい影・グラデーション・光のにじみ・半透明の画素は使わない。"
    "どの画素も 1 つのマス目にのった正方形で、どのコマでもドットの大きさは同じ。"
    "文字・数字・枠・すかしは入れない。"
)
COLOR_EN = (
    "Color rule: the game recolors only orange pixels (hue 14-48 degrees) into the fish's 6 colors, "
    "so use orange only for the goldfish body. Props and other creatures must avoid that orange range "
    "(use red under 14 degrees, lemon yellow over 50 degrees, browns that are dark, greens, blues, greys)."
)
COLOR_JA = (
    "色の決まり：ゲームはオレンジ（色相 14〜48°）の画素だけを金魚の 6 色にぬりかえる。"
    "だからオレンジは金魚の体だけに使う。道具やほかの生き物はその範囲をさける"
    "（赤は 14° より下、黄色は 50° より上のレモン寄り、茶色は暗く、緑・青・灰色は自由）。"
)
REF_NOTE_JA = "添付する画風の参考：`style_ref_goldfish.png`（食べる金魚 12 コマ）。その項目に前に描いた絵（下の「前の絵」）があれば、それも 2 枚目に添付する"

# 前に GPT で描いた参考画像（ref_overview.png の番号）。ある項目は、その絵も添付して描き直す
PRIOR = {
    "overpolished": [5], "stone": [6], "sushi": [7], "pigeon": [8], "oldage": [9], "bird": [10, 14],
    "possessed": [17, 29], "fishman": [18, 27], "dragon": [19, 26], "overeat": [20, 16, 24], "split": [21, 25],
    "skeleton": [28], "loach": [23], "catfish": [12, 15], "cat": [22],
    "turtle": [11], "house_cat": [13], "cat_paw": [22], "pigeon_fly": [8], "chef_hand": [7], "magic": [8],
    "frog_sit": [2], "frog_swim": [1], "frog_hop": [3], "frog_croak": [2], "frog_tongue": [4], "frog_full": [2], "frog_friend": [2],
    "adult44_swim": [31], "young38_swim": [31], "child32_swim": [31], "adult44_turn": [31], "young38_turn": [31], "child32_turn": [31],
    "adult44_eat": [30], "young38_eat": [30], "child32_eat": [30], "adult44_faces": [31], "adult44_mouths": [30],
    "g_yawn": [31], "g_tail": [31], "g_sneeze": [31], "g_nap": [31], "t_spin": [31], "t_jump": [31], "t_rocket": [31],
    "t_pet": [32], "g_show": [32],
}


def prior(it):
    k = it["key"]
    for suf in ("_seq", "_card", "_small", "_cell"):
        if k.endswith(suf):
            k = k[: -len(suf)]
    return PRIOR.get(k, [])


REF_FILES = {1:"frog_swim",2:"frog_croak",3:"frog_hop",4:"frog_tongue",5:"overpolished",6:"stone",7:"sushi",8:"pigeon",9:"oldage",10:"bird",
             11:"turtle",12:"catfish_open",13:"house_cat",14:"bird_carry",15:"catfish",16:"overeat_puff",17:"possessed",18:"fishman",19:"dragon",
             20:"overeat",21:"split",22:"cat_paw",23:"loach",24:"overeat_end",25:"split_end",26:"dragon_end",27:"fishman_end",28:"skeleton",
             29:"possessed_end",30:"eat",31:"basic_moves",32:"gestures"}


def prior_paths(it):
    return ", ".join(f"`kingyo/firmware/art/ref_gpt/{n:02d}_{REF_FILES[n]}.png`" for n in prior(it))


# ゲームの今の画面・絵（art/ref_game/）。場面・大きさ・動きの流れの参考。絵柄は古い（目 1 つ）のでまねしない
GAME_DIR = os.path.join(ROOT, "art", "ref_game")
PROP_GAME = {"house_cat": "event_cat", "cat_paw": "event_cat", "bulb": "event_blackout", "mystery": "event_mystery", "ufo": "event_ufo",
             "chef_hand": "event_sushi", "meteor": "event_meteor", "ghost": "event_ghost", "hook": "event_hook", "heat": "event_heat",
             "camera": "event_photo", "magic": "event_magic", "pigeon_fly": "event_magic", "vacuum": "death_sucked", "bird": "death_bird",
             "balloon_string": "death_floataway", "duck_toy": "death_duck", "net": "death_netted", "brush": "death_overpolished"}


def game_refs(it):
    k, g = it["key"], it["group"]
    c = []
    if g == "3. 死因 47 種":
        base = k.rsplit("_", 1)[0]
        c = [f"death_{base}"] + ([f"card_{base}"] if k.endswith("_card") else [])
    elif g == "4. お客さん":
        c = ["visitor_" + ("frog" if k.startswith("frog") else k)]
    elif g == "5. イベントの道具":
        c = [PROP_GAME[k]] if k in PROP_GAME else []
    elif g == "2. 金魚の基本":
        sz = k.split("_")[0]
        c = [f"fish_{sz}_swim", f"fish_{sz}_turn", f"fish_{sz}_eat"] if sz in ("adult44", "young38", "child32") else ["fish_adult44_swim"]
    else:
        if k.startswith("icon_"): c = ["icon_" + k[5:]]
        elif k.endswith("_small"): c = ["small_" + k[:-6], "card_" + k[:-6], "death_" + k[:-6]]
        elif k.endswith("_cell"): c = ["cell_" + k[:-5], "card_" + k[:-5], "death_" + k[:-5]]
        elif k == "logo": c = ["logo"]
    return [x + ".png" for x in c if os.path.exists(os.path.join(GAME_DIR, x + ".png"))]


def game_paths(it):
    return ", ".join(f"`kingyo/firmware/art/ref_game/{x}`" for x in game_refs(it))


PRIOR_EN = ("Image 2 is my own earlier drawing of this same subject. Keep its poses, timing, ideas and character design, "
            "but redraw it cleanly in the exact style, colors and pixel size of image 1, with the frame count and size given here.")
PRIOR_JA = "2 枚目は、同じものを前に自分で描いた絵。ポーズ・動きの流れ・アイデア・キャラの見た目は残し、1 枚目の画風・色・ドットの大きさで、ここに書いたコマ数と大きさに描き直す。"


def sheet_en(n, w, h):
    if n == 1:
        return f"Single image. Target in-game size {w}x{h} pixels; draw it on an exact pixel grid so it reduces cleanly to that size."
    return (f"Sprite sheet: {n} frames in ONE horizontal row, equal-width cells, the subject's body center at the same spot in every cell. "
            f"Target in-game size {w}x{h} pixels per frame; draw it on an exact pixel grid so it reduces cleanly to that size.")


def sheet_ja(n, w, h):
    if n == 1:
        return f"1 枚の絵。ゲームでの大きさは {w}×{h} ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。"
    return (f"スプライトシート：{n} コマを横 1 列に、同じ幅のマスで並べる。どのマスでも体の中心は同じ位置。"
            f"ゲームでの大きさは 1 コマ {w}×{h} ドット。その大きさにきれいに縮められるよう、きっちりマス目で描く。")


# ---------------- 項目 ----------------
# (key, 日本語名, 区分, コマ数, 幅, 高さ, 英語の中身, 日本語の中身, 向きの注意あり)
ITEMS = []


def add(key, name, group, n, w, h, en, ja, face=True):
    ITEMS.append(dict(key=key, name=name, group=group, n=n, w=w, h=h, en=en, ja=ja, face=face))


# 2. 金魚の基本
G = "2. 金魚の基本"
for size, (w, h) in {"adult44": (44, 40), "young38": (38, 35), "child32": (32, 29)}.items():
    label = {"adult44": "大人", "young38": "若魚", "child32": "子ども"}[size]
    add(f"{size}_swim", f"泳ぐ（{label}）", G, 4, w, h,
        "The goldfish swimming: frames 1-4 swing the tail left, center, right, center; fins move slightly; eyes open, calm smile.",
        "金魚が泳ぐ：1〜4 コマで尾を 左・まん中・右・まん中 とふる。ひれも少し動く。目は開いて、おだやかな笑顔。")
    add(f"{size}_turn", f"向きかえ（{label}）", G, 5, w, h,
        "The goldfish turning around: 1 side view facing left, 2 three-quarter view, 3 front view facing the viewer, 4 three-quarter view the other way, 5 side view facing right.",
        "金魚が向きをかえる：1 左向きの横、2 ななめ、3 こちらを向いた正面、4 反対のななめ、5 右向きの横。", face=False)
    add(f"{size}_eat", f"食べる（{label}）", G, 5, w, h,
        "The goldfish eating: 1 mouth wide open, 2 mouth closing on food, 3 chewing with puffed cheeks, 4 chewing again, 5 gulp with a happy face.",
        "金魚が食べる：1 口を大きく開ける、2 えさをくわえて閉じる、3 ほっぺをふくらませてもぐもぐ、4 もう一度もぐもぐ、5 ごっくんしてうれしい顔。")
add("adult44_faces", "表情の部品（大人）", G, 11, 44, 40,
    "Eleven heads of the same goldfish with different eyes: normal, sparkling, surprised (wide), sleepy (half-closed), happy closed (arcs), squeezed shut, side glance, looking up, teary, spiral (dizzy), X eyes (dead).",
    "同じ金魚の顔で目だけちがう 11 コマ：ふつう、きらきら、びっくり（大きく）、ねむい（半目）、にっこり閉じ（弧）、ぎゅっとつぶる、横目、上を見る、涙目、うず巻き（目が回る）、×（死んだ）。")
add("adult44_mouths", "口の部品（大人）", G, 6, 44, 40,
    "Six heads of the same goldfish with different mouths: normal lips, smile, big open mouth, small round 'o', wavy worried mouth, tongue out.",
    "同じ金魚で口だけちがう 6 コマ：ふつうのくちびる、にっこり、大口、小さなまるい「o」、波線のこまった口、舌をべーっ。")
for key, name, n, en, ja in [
    ("g_yawn", "しぐさ：あくび", 4, "Yawning: 1 mouth starts to open with eyes closing, 2 mouth half open, 3 mouth fully and widely open with eyes squeezed shut and a tear, 4 mouth closing, sleepy eyes.",
     "あくび：1 目を閉じながら口が開きはじめる、2 口が半分、3 口を大きく全開・目はぎゅっ・涙が 1 つぶ、4 口を閉じる・ねむい目。"),
    ("g_show", "しぐさ：見せびらかし", 2, "Showing off: chest puffed out, fins spread wide, proud closed-eye smile; 2 frames of fins fluttering. The eyes must stay clean and symmetric.",
     "見せびらかし：胸をはって、ひれを大きく広げ、目を閉じて得意げに笑う。ひれがはためく 2 コマ。目はくずさず左右そろえる。"),
    ("g_bonk", "しぐさ：ごつん", 3, "Bonk: 1 swimming fast, 2 head squashed against glass (flat front), 3 dazed with a bump on the head and small stars.",
     "ごつん：1 いきおいよく泳ぐ、2 ガラスに頭がぶつかってつぶれる、3 頭にたんこぶ・小さな星でくらくら。"),
    ("g_hiccup", "しぐさ：しゃっくり", 2, "Hiccup: 1 normal with closed mouth, 2 body jolts up a little, eyes wide, cheeks puffed.",
     "しゃっくり：1 口を閉じてふつう、2 体がぴくっと上がる・目を見開く・ほっぺがぷく。"),
    ("g_tail", "しぐさ：しっぽ追い", 4, "Chasing its own tail: the body curls into a C shape and spins; 4 frames rotating a quarter turn each.",
     "しっぽ追い：体を C の字に丸めてくるくる。4 コマで 4 分の 1 回転ずつ。"),
    ("g_sneeze", "しぐさ：くしゃみ", 3, "Sneeze: 1 'ha...' face scrunching, nose up, 2 'ha...' more scrunched, 3 'achoo' with the body thrown backward and a splash of bubbles from the mouth.",
     "くしゃみ：1「は…」顔をくしゃっ・上を向く、2「は…」もっとくしゃっ、3「くしゅん」で体が後ろへ・口から泡がぱっ。"),
    ("g_nap", "しぐさ：うたた寝", 2, "Dozing: eyes closed, body tilted slightly down, small 'z' bubbles; 2 frames of slow breathing.",
     "うたた寝：目を閉じて少し前に傾く、小さな z の泡。ゆっくり息をする 2 コマ。"),
    ("t_pet", "芸：撫でる", 2, "Being petted: eyes closed happily, blushing cheeks, little hearts; 2 frames swaying.",
     "撫でられる：うれしそうに目を閉じる、ほっぺ赤、小さなハート。ゆれる 2 コマ。"),
    ("t_jump", "芸：ジャンプ", 2, "Jump: 1 leaping out of the water with the body arched back, 2 curled in the air at the top of the jump.",
     "ジャンプ：1 体をそらして水から飛び出す、2 てっぺんで空中に丸まる。"),
    ("t_spin", "芸：回転", 4, "Spin: the goldfish seen from the side rotating; 4 frames with the body pointing left, up, right, down.",
     "回転：横から見た金魚が回る。体が 左・上・右・下 を向いた 4 コマ。"),
    ("t_bubble", "芸：泡", 3, "Blowing a bubble: 1 cheeks puffed, 2 lips push out a growing bubble, 3 a big round bubble floats away.",
     "泡：1 ほっぺをふくらませる、2 くちびるから泡がふくらむ、3 大きなまるい泡がはなれていく。"),
    ("t_puff", "芸：ふくらむ", 3, "Puffing up: the body inflates in 3 steps (110%, 125%, 140% round), fins stick out, eyes proud.",
     "ふくらむ：体が 3 段でふくらむ（110%・125%・140% のまんまる）、ひれがぴんと出る、得意げな目。"),
    ("t_rocket", "芸：ロケット", 2, "Rocket: body stretched straight pointing up, fins tucked, a trail of bubbles under the tail; 2 frames of the trail flickering.",
     "ロケット：体をまっすぐにして上を向く、ひれをたたむ、尾の下に泡のすじ。すじがちらちらする 2 コマ。"),
]:
    add(key, name, G, n, 44, 44, en, ja)

# 3. 死因 47 種：(番号, key, 名前, コマ, 幅, 高さ, 変化 en, 変化 ja, カード en, カード ja)
D = "3. 死因 47 種"
DEATHS = [
    (1, "instant", "即死", 6, 50, 46,
     "Frames: 1 normal goldfish, 2 blank stare with dot eyes, 3 tilted 30 degrees, 4 tilted 60 degrees, 5 tilted 90 degrees, 6 upside down (belly up) with X eyes and mouth half open.",
     "コマ：1 ふつうの金魚、2 目が点できょとん、3 30° 傾く、4 60°、5 90°、6 ひっくり返っておなかが上・目×・口が半開き。",
     "The goldfish floating belly-up near the water surface, X eyes, one small bubble rising from its mouth.",
     "水面ちかくでおなかを上にして浮く金魚、目×、口から小さな泡が 1 つ。"),
    (2, "poison", "毒入り", 7, 50, 46,
     "Frames: 1 normal goldfish gulping a purple pellet with green dots, 2 body turns slightly purple, 3 half purple with green spots, 4 fully purple with green spots, 5 shivering (body offset left), 6 shivering (offset right), 7 belly up, X eyes, tongue sticking out.",
     "コマ：1 紫に緑の点の粒をごっくん、2 体が少し紫に、3 半分紫で緑のぶつぶつ、4 全部紫で緑のぶつぶつ、5 ぶるぶる（左へずれる）、6 ぶるぶる（右へ）、7 おなかが上・目×・舌をぺろっ。",
     "A purple goldfish with green spots, X eyes and tongue out, with a small skull mark floating above it.",
     "緑のぶつぶつの紫の金魚、目×で舌を出す、上に小さなドクロ。"),
    (3, "frozen", "冷凍魚", 6, 52, 48,
     "Frames: 1 shivering goldfish, 2 white frost on the tail tip, 3 frost covers half the body, 4 frost covers the whole body (pale blue-white), 5 a faint square ice block forms around it, 6 solid square ice block with the frozen fish inside, X eyes.",
     "コマ：1 震える金魚、2 尾の先に白い霜、3 体の半分が霜、4 全身が霜（青白い）、5 まわりにうすい四角い氷、6 はっきりした四角い氷の中に凍った金魚・目×。",
     "A pale frozen goldfish inside a square block of ice, frost on its eyelashes.",
     "四角い氷の中の青白い凍った金魚、まつげに霜。"),
    (4, "flower", "頭に開花", 6, 50, 56,
     "Frames: 1 goldfish with puffed cheeks after swallowing a seed, 2 a tiny sprout on top of the head, 3 two leaves, 4 a bud, 5 the flower opens, 6 big flower in full bloom (pink petals with a yellow center, clear outline), fish with X eyes.",
     "コマ：1 種を飲んでほっぺがぷく、2 頭のてっぺんに小さな芽、3 双葉、4 つぼみ、5 花が開く、6 大きな花が満開（ピンクの花びらに黄色のまん中、輪郭はっきり）、金魚は目×。",
     "A goldfish floating peacefully with a big flower blooming on its head and a few petals falling.",
     "頭に大きな花を咲かせてのんびり浮く金魚、花びらが少しちる。"),
    (5, "burnt", "自分もこんがり", 6, 56, 50,
     "Frames: 1 cheeks turn bright red, 2 steam rises from the head, 3 the goldfish breathes a flame from its mouth, 4 recoil backward, 5 half grilled brown, 6 fully grilled (toasty brown with black char marks), X eyes, smoke from the head.",
     "コマ：1 ほっぺがまっ赤、2 頭から湯気、3 口から火をふく、4 反動で後ろへ、5 半分こんがり茶色、6 全部こんがり（焼き魚の茶色に黒いこげ目）・目×・頭から煙。",
     "Exactly the final grilled look: a toasty brown grilled goldfish with black char marks, X eyes, a wisp of smoke.",
     "死ぬ場面の最後と同じ見た目：黒いこげ目のあるこんがり茶色の金魚、目×、煙がひとすじ。"),
    (6, "shock", "感電", 4, 52, 48,
     "Frames: 1 normal goldfish with a small lightning bolt, 2 X-ray look (dark body showing a white skeleton), 3 fins standing up stiff, slightly scorched, 4 floating belly up, X eyes, frizzy fins.",
     "コマ：1 ふつうの金魚と小さないなずま、2 レントゲン（黒い体に白い骨がすける）、3 ひれがぴんと逆立つ・少しこげる、4 おなかが上・目×・ひれがちりちり。",
     "An X-ray goldfish showing its white skeleton with yellow lightning bolts around it.",
     "白い骨がすけたレントゲンの金魚、まわりに黄色いいなずま。"),
    (7, "sucked", "吸い込まれた", 4, 60, 48,
     "Frames: 1 surprised goldfish being pulled toward a vacuum nozzle on the right, 2 body stretches long toward the nozzle, 3 stretched even more, 4 half of the body inside the nozzle. Draw the nozzle (grey-blue plastic, 20x14) in every frame.",
     "コマ：1 右の掃除機のノズルへ引っぱられてびっくりする金魚、2 体がノズルのほうへ細長くのびる、3 もっとのびる、4 体の半分がノズルの中。ノズル（灰青のプラスチック、20×14）はどのコマにも描く。",
     "A goldfish being sucked into a vacuum cleaner nozzle, stretched toward it, with suction lines.",
     "掃除機のノズルの前で吸われかけている金魚、ノズルへのびる体、吸いこむ線。"),
    (8, "overpolished", "磨きすぎ", 6, 52, 48,
     "Frames: 1 normal goldfish, 2 slightly whitened, 3 half white, 4 almost white, 5 pure glossy white, 6 pure white with a bright shine burst and sparkle pixels, X eyes.",
     "コマ：1 ふつう、2 少し白く、3 半分白、4 ほぼ白、5 つやつやの真っ白、6 真っ白に強い光とキラキラ・目×。",
     "A pure white, glossy goldfish shining brightly, with a cleaning brush beside it.",
     "真っ白でつやつやに光る金魚と、そばにブラシ。"),
    (9, "cat", "猫の手だった", 3, 60, 64,
     "Frames: 1 a big furry cat paw (grey tabby, pink paw pads, visible claws) comes down from above toward the goldfish, 2 the paw grabs the goldfish (fish surprised inside the paw), 3 the paw lifts the fish up with water drops.",
     "コマ：1 太くて大きい猫の手（灰色のしま、ピンクの肉球、爪が見える）が上から金魚へ、2 手が金魚をつかむ（手の中でびっくりする金魚）、3 しずくを落としながら持ち上げる。",
     "A big furry cat paw grabbing a surprised goldfish and lifting it out of the water.",
     "大きな猫の手につかまれて水から出される、びっくりした金魚。"),
    (10, "bird", "鳥のおやつ", 4, 64, 56,
     "Frames: 1 goldfish jumping out of the water, 2 a bird (white and grey gull-like, not orange) swoops down, 3 the bird catches the fish in its beak, 4 the bird flies away and one feather drifts down.",
     "コマ：1 水から飛び出す金魚、2 鳥（白と灰色のカモメ風。オレンジは使わない）が急降下、3 くちばしで金魚をくわえる、4 鳥が飛び去り、羽が 1 枚ひらひら落ちる。",
     "A bird carrying a goldfish in its beak, one feather falling down.",
     "金魚をくわえて飛ぶ鳥、羽が 1 枚落ちてくる。"),
    (11, "dizzy", "回りすぎ", 4, 50, 48,
     "Frames: 1 spinning (body pointing up), 2 spinning (body pointing down), 3 wobbling with spiral eyes, 4 upside down with spiral eyes and little stars circling the head.",
     "コマ：1 回転（体が上向き）、2 回転（下向き）、3 うず巻き目でふらふら、4 ひっくり返ってうず巻き目・頭のまわりに小さな星。",
     "A goldfish with spiral eyes and stars circling its head, wobbling.",
     "うず巻きの目、頭のまわりを星が回る、ふらふらの金魚。"),
    (12, "bubblegone", "泡と消えた", 5, 50, 56,
     "Frames: 1 normal goldfish, 2 small bubbles appear on the body surface, 3 half of the body turned into bubbles, 4 only the outline shape remains made of bubbles, 5 the bubbles come apart and drift upward.",
     "コマ：1 ふつう、2 体の表面に小さな泡がぽつぽつ、3 体の半分が泡、4 形だけ残ってほとんど泡、5 泡がばらばらにほどけて上へ。",
     "A goldfish dissolving into bubbles from the tail, bubbles rising.",
     "尾のほうから泡になってほどけていく金魚、泡がのぼる。"),
    (13, "floataway", "浮いたまま", 4, 50, 60,
     "Frames: 1 goldfish starts puffing up, 2 rounder, 3 a perfect round balloon shape (36x36) with tiny fins and tail, 4 a balloon string hangs from its belly.",
     "コマ：1 ふくらみはじめる、2 もっとまるく、3 まんまるの風船（36×36）で小さなひれと尾、4 おなかから風船のひもがたれる。",
     "A round balloon goldfish with a string, floating up into the sky.",
     "ひものついた風船の金魚が空へのぼっていく。"),
    (14, "netted", "すくえちゃった", 4, 50, 46,
     "Frames of the goldfish panicking inside a fishing net: 1 wide surprised eyes, open mouth, sweat drop, 2 flapping the tail up, 3 flapping the tail down, 4 almost crying.",
     "網の中であわてる金魚のコマ：1 目を見開き・口を開け・汗、2 尾を上にばたつかせる、3 尾を下にばたつかせる、4 泣きそう。",
     "The usual goldfish panicking inside a fishing net being lifted, water splashing.",
     "持ち上げられる網の中であわてる、いつもの金魚。水しぶき。"),
    (15, "stuck", "ガラスに刺さった", 3, 50, 48,
     "Frames: 1 swimming fast with the body stretched, 2 head hits the glass and squashes, 3 head stuck into the glass with cracks, only the tail sticking up.",
     "コマ：1 体をのばしていきおいよく泳ぐ、2 頭がガラスにぶつかってつぶれる、3 頭がガラスにめりこんでひび、しっぽだけぴんと立つ。",
     "A goldfish stuck head-first in cracked glass, tail sticking straight up.",
     "ひびの入ったガラスに頭から刺さり、しっぽがぴんと立つ金魚。"),
    (16, "knotted", "結んじゃった", 4, 48, 48,
     "Frames: 1 curling up chasing its tail, 2 the body forms a ring, 3 twisting, 4 the body tied into one clear knot, X eyes.",
     "コマ：1 しっぽを追って丸くなる、2 体が輪になる、3 ねじれる、4 体がはっきり 1 回結ばれる・目×。",
     "A goldfish whose body is tied in a big clear knot.",
     "体が大きくはっきり結び目になった金魚。"),
    (17, "flat", "ぺらぺら", 6, 56, 50,
     "Frames: 1 hits the glass after a sneeze, 2 squashed to 75% width, 3 squashed to 55%, 4 squashed to 35%, 5 paper-thin flat goldfish seen from the front, 6 the paper goldfish fluttering at an angle, X eyes.",
     "コマ：1 くしゃみの反動でガラスにぶつかる、2 はばが 75% につぶれる、3 55%、4 35%、5 紙のようにうすい正面の金魚、6 ななめにひらひらする紙の金魚・目×。",
     "A paper-thin flat goldfish fluttering down like a sheet of paper.",
     "紙のようにぺらぺらになって、ひらひら落ちる金魚。"),
    (18, "nowake", "起きなかった", 3, 50, 60,
     "Frames: 1 sleeping goldfish with closed eyes and a 'z', 2 a small white-and-light-blue ghost goldfish (soul, 16x12) half out of the body, 3 the soul fully out and floating above, the body asleep below.",
     "コマ：1 目を閉じて z の寝ている金魚、2 白とうす水色の小さな魂の金魚（16×12）が体から半分出る、3 魂がぬけて上にうかび、体は下で眠ったまま。",
     "A sleeping goldfish with its little ghost soul floating out of it.",
     "眠った金魚から、小さな魂がふわっと出ている。"),
    (19, "jumpout", "飛び出した", 3, 52, 52,
     "Frames: 1 leaping out of the water with the body arched back, 2 curled in mid-air, 3 flying over the tank rim with a slightly worried face.",
     "コマ：1 体をそらして水から飛び出す、2 空中で丸まる、3 少しあせった顔で水槽の縁をこえる。",
     "A goldfish flying over the rim of the tank and out, with a splash below.",
     "水槽の縁をこえて外へ飛んでいく金魚、下に水しぶき。"),
    (20, "abducted", "宇宙人にさらわれた", 3, 50, 50,
     "Frames of the goldfish in a tractor beam: 1 surprised, 2 spinning at an angle, 3 smaller as it is pulled up.",
     "光線の中の金魚のコマ：1 びっくり、2 ななめに回る、3 吸い上げられて小さく。",
     "A UFO pulling a goldfish up with a wide green beam of light.",
     "UFO の太い緑の光線で吸い上げられる金魚。"),
    (21, "sushi", "寿司にされた", 7, 58, 68,
     "Frames: 1 a chef's arm in a white sleeve holding a knife comes down (hand only, no face), 2 the hand grips the goldfish, 3 the fish is placed on a block of sushi rice, 4 pressed, 5 shaped, 6 almost nigiri, 7 the goldfish as nigiri sushi on rice, X eyes.",
     "コマ：1 白い袖の板前の腕が包丁を持って下りてくる（手だけ、顔なし）、2 手が金魚をにぎる、3 シャリの上にのせる、4 にぎる、5 形をととのえる、6 ほぼにぎり、7 シャリの上のにぎり寿司になった金魚・目×。",
     "A goldfish turned into nigiri sushi on rice, a chef's hand in a white sleeve beside it.",
     "シャリにのったにぎり寿司の金魚、そばに白い袖の板前の手。"),
    (22, "meteor", "隕石直撃", 3, 52, 52,
     "Frames: 1 the instant a flaming meteor hits the goldfish (fish squashed), 2 scorched with X eyes, 3 the meteor resting on its head.",
     "コマ：1 燃える隕石が金魚に当たる瞬間（金魚がつぶれる）、2 こげて目×、3 頭に隕石がのる。",
     "A burning meteor with a fire trail falling onto a goldfish.",
     "火の尾を引く燃える隕石が金魚に落ちてくる。"),
    (23, "possessed", "おばけになった", 6, 56, 52,
     "Frames: 1 normal goldfish, 2 starting to turn pale, 3 half white-and-light-blue, 4 ghostly white, 5 the bottom becomes a wavy ghost hem, 6 a white ghost goldfish floating up.",
     "コマ：1 ふつう、2 白っぽくなりはじめる、3 半分が白とうす水色、4 おばけの白、5 下が波形のおばけのすそになる、6 白いおばけの金魚がふわっとのぼる。",
     "A ghost goldfish (white with a wavy hem) floating up with a blue will-o'-the-wisp.",
     "白くてすそが波形のおばけ金魚が、青いひとだまとふわふわのぼる。"),
    (24, "fished", "釣られた", 3, 50, 60,
     "Frames: 1 the goldfish bites a worm on a fishing hook, 2 its lips are pulled upward by the hook and the body stretches, 3 flapping its tail in panic while pulled up.",
     "コマ：1 釣り針のミミズに食いつく、2 くちびるが針で上へ引っぱられ体がのびる、3 引き上げられながら尾をばたばた。",
     "A goldfish clearly pulled up out of the water by a fishing line hooked in its lips.",
     "くちびるに針がかかって、釣り糸で水の外へ引き上げられる金魚（分かりやすく）。"),
    (25, "boiled", "のぼせた", 4, 50, 50,
     "Frames: 1 slightly red, 2 red, 3 bright red with steam, 4 wobbling with X eyes, bright red, steam.",
     "コマ：1 少し赤い、2 赤い、3 まっ赤で湯気、4 目×でふらふら・まっ赤・湯気。",
     "A bright red overheated goldfish with X eyes and steam.",
     "まっ赤にのぼせた金魚、目×、湯気。"),
    (26, "photo", "写真になった", 3, 50, 50,
     "Frames: 1 dazzled by a camera flash, squinting, 2 the body flattens, 3 the goldfish inside a framed photo (30x24 frame).",
     "コマ：1 カメラのフラッシュでまぶしそうに目を細める、2 体が平たくなる、3 額縁の写真（30×24）の中の金魚。",
     "A framed photograph of the goldfish lying on the sand.",
     "砂の上に落ちた、金魚が写った額縁の写真。"),
    (27, "pigeon", "ハトにされた", 10, 60, 66,
     "Frames: 1 a black top hat is put on the goldfish, 2 only the tail sticks out under the hat, 3 the hat wobbles, 4 smoke puffs out, 5 white feathers appear in the smoke, 6 half goldfish half white pigeon, 7 a white pigeon head appears, 8 the pigeon stands under the hat, 9 the pigeon spreads its wings, 10 the white pigeon about to fly away. Smooth transformation.",
     "コマ：1 金魚に黒いシルクハットをかぶせる、2 帽子の下から尾だけ見える、3 帽子がゆれる、4 けむりがぽわっ、5 けむりの中に白い羽、6 半分金魚・半分白いハト、7 白いハトの頭が出る、8 帽子の下にハトが立つ、9 ハトが羽を広げる、10 白いハトが飛び立つところ。なめらかに変わるように。",
     "A white pigeon bursting out of a magician's black top hat.",
     "手品師の黒いシルクハットから白いハトが飛び出す。"),
    (28, "haircut", "散髪されすぎ", 4, 50, 46,
     "Frames: 1 normal goldfish, 2 fins cut short, 3 tail cut short too, 4 no fins and no tail, a smooth round body, X eyes. Same art style as the normal goldfish.",
     "コマ：1 ふつう、2 ひれが短く切られる、3 尾も短く、4 ひれも尾もない、つるんとしたまるい体・目×。ふつうの金魚と同じ絵柄で。",
     "A crab's claw next to a perfectly round goldfish with no fins and no tail.",
     "カニのはさみと、ひれも尾もないつるつるの金魚（分かりやすく）。"),
    (29, "squashed", "カメにつぶされた", 3, 56, 40,
     "Frames: 1 squashed a little (wider, shorter), 2 squashed more, 3 completely flat (1.4x width, half height) with X eyes, face drawn so it looks natural when peeking out from under a turtle shell.",
     "コマ：1 少しつぶれる（はばが広く、高さが低く）、2 もっとつぶれる、3 ぺちゃんこ（はば 1.4 倍・高さ半分）・目×。カメの甲羅の下から顔をのぞかせても自然に見えるように。",
     "A flattened goldfish peeking out from under a turtle's shell.",
     "カメの甲羅の下からはみ出した、ぺちゃんこの金魚。"),
    (30, "loach", "まねして抜けなくなった", 3, 50, 50,
     "Frames: 1 diving head-first into a clear sand mound, 2 half buried, 3 only the tail sticking out of the sand, flapping. The sand mound (40x14) is grainy with small pebbles and clearly reads as soil.",
     "コマ：1 頭からはっきりした砂の山へもぐる、2 半分うまる、3 しっぽだけ砂から出てぱたぱた。砂の山（40×14）はつぶつぶで小石まじり、ひと目で土と分かるように。",
     "Only a goldfish tail sticking out of a sand mound, with a loach next to it.",
     "砂の山からしっぽだけ出た金魚、となりにドジョウ（分かりやすく）。"),
    (31, "catfish", "ナマズにのまれた", 3, 50, 46,
     "Frames of the goldfish being sucked in: 1 curious face with a '?' approaching, 2 surprised, 3 stretched toward a mouth on the left.",
     "吸いこまれる金魚のコマ：1「?」で興味しんしんに近づく、2 びっくり、3 左の口のほうへのびる。",
     "A goldfish being sucked into the wide-open mouth of a big catfish.",
     "大きく開いたナマズの口に吸いこまれる金魚。"),
    (32, "kicked", "エビにけられた", 3, 60, 60,
     "Frames: 1 kicked, flying, 2 spinning toward the viewer, 3 big front view smashed against the screen glass, one side of the face dented, X eyes.",
     "コマ：1 けられて飛ぶ、2 こちらへ回りながら飛んでくる、3 画面のガラスにべちゃっとつぶれた大きな正面の顔・片側がへこむ・目×。",
     "A goldfish's face with one side dented from a shrimp's kick.",
     "エビにけられて顔の片側がへこんだ金魚。"),
    (33, "bug", "バグった", 3, 50, 46,
     "Glitch frames of the goldfish: 1 horizontal slices shifted sideways, 2 wrong colors in blocks, 3 missing pixels in a checker pattern. Eyes wide open.",
     "バグった金魚のコマ：1 横にスライスされてずれる、2 四角いかたまりで色がおかしい、3 市松もようにドットが欠ける。目は大きく見開く。",
     "A glitched goldfish with shifted slices and wrong-colored blocks.",
     "横にずれて色がまだらになった、バグった金魚。"),
    (34, "duck", "アヒルに交代", 3, 50, 46,
     "Frames: 1 surprised goldfish being scrubbed, 2 turning whitish, 3 pure shiny white. Separately draw a lemon-yellow rubber duck toy (16x13) floating, 2 frames bobbing.",
     "コマ：1 みがかれてびっくり、2 白っぽく、3 真っ白でぴかぴか。べつに、水に浮かぶレモン寄りの黄色のアヒルのおもちゃ（16×13）、ゆれる 2 コマ。",
     "A yellow rubber duck floating at the surface while a white goldfish vanishes in a puff of smoke.",
     "水面にうかぶ黄色いアヒルと、けむりの中で消えかける白い金魚（分かりやすく）。"),
    (35, "moss", "コケまみれ", 5, 52, 52,
     "Frames: green fluffy moss grows on the goldfish: 1 10% (a few spots), 2 30%, 3 50%, 4 75%, 5 100% covered in fluffy moss with a red-and-white mushroom and a tiny flower on the head, sleepy eyes.",
     "コマ：金魚にもこもこの緑のコケが生える：1 10%（ぽつぽつ）、2 30%、3 50%、4 75%、5 全身もこもこ・頭に赤に白い点のキノコと小さな花・ねむい目。",
     "A goldfish completely covered in fluffy green moss with a mushroom on its head.",
     "もこもこの緑のコケにおおわれた金魚、頭にキノコ。"),
    (36, "stone", "緊張で石化", 6, 54, 44,
     "Frames: 1 normal goldfish looking tense, 2 the tail turns to grey stone, 3 half stone, 4 mostly stone, 5 all stone (rough grey texture), 6 stone with cracks.",
     "コマ：1 ふつう（緊張した顔）、2 尾が灰色の石に、3 半分石、4 ほとんど石、5 全部石（ごつごつした灰色）、6 石にひび。",
     "A grey stone goldfish statue with cracks, sitting on the sand.",
     "砂の上の、ひびが入った灰色の石の金魚。"),
    (37, "split", "分裂失敗", 6, 60, 52,
     "Frames: 1 normal, 2 the head bulges, 3 two heads, 4 two and a half heads, 5 three heads, 6 struggling with three heads.",
     "コマ：1 ふつう、2 頭がふくらむ、3 頭が 2 つ、4 2 つ半、5 3 つ、6 頭 3 つでもがく。",
     "A goldfish with three heads looking at each other in confusion.",
     "頭が 3 つの金魚が、おたがいを見てこまっている。"),
    (38, "skeleton", "空腹でスケルトン", 5, 50, 46,
     "Frames: 1 normal, 2 thinner, 3 very thin, 4 bones showing through, 5 only bones (skull, spine, tail bones) swimming.",
     "コマ：1 ふつう、2 やせる、3 とてもやせる、4 骨がすける、5 骨だけ（頭の骨・背骨・尾の骨）で泳ぐ。",
     "A goldfish skeleton swimming with a hungry growl.",
     "おなかが鳴る、骨だけの金魚。"),
    (39, "overeat", "食べすぎ", 6, 60, 52,
     "Frames: the goldfish gets rounder in 5 steps, then 6 a perfectly round fat goldfish burping.",
     "コマ：5 段でまるくふくらみ、6 まんまるに太った金魚が「げぷっ」。",
     "A perfectly round, overstuffed goldfish burping.",
     "まんまるに太って「げぷっ」とする金魚。"),
    (40, "fishman", "魚人なのに溺死", 6, 60, 82,
     "Frames: 1 normal, 2 little legs sprout, 3 legs grow longer, 4 longer, 5 standing on long legs on the sand, 6 arms appear too, a humanlike fish.",
     "コマ：1 ふつう、2 小さな足が生える、3 足がのびる、4 もっとのびる、5 長い足で砂の上に立つ、6 腕も出て人っぽい魚に。",
     "A fish-man with long legs standing on the sand, flailing as if drowning.",
     "長い足で砂に立ち、おぼれてじたばたする魚人。"),
    (41, "oldage", "大往生", 6, 52, 52,
     "Frames: 1 normal, 2 wrinkles, 3 white eyebrows, 4 a white beard, 5 bent back, gentle smile, 6 a halo appears above the head.",
     "コマ：1 ふつう、2 しわ、3 白いまゆ、4 白いひげ、5 腰がまがってやさしく笑う、6 頭の上に天使の輪。",
     "An old goldfish with a white beard and a halo, smiling peacefully.",
     "白いひげと天使の輪の、おだやかに笑うおじいさん金魚。"),
    (42, "dragon", "竜になった", 6, 80, 50,
     "Frames: 1 normal, 2 the body stretches long, 3 horns and whiskers grow, 4 scales appear, 5 an Eastern dragon with clear eyes, 6 the dragon rising. Clean pixels, clearly visible eyes.",
     "コマ：1 ふつう、2 体が長くのびる、3 角とひげが生える、4 うろこが出る、5 目がはっきりした東洋の竜、6 竜がのぼる。ドットはきれいに、目ははっきり。",
     "An Eastern dragon with clear eyes rising into the clouds.",
     "目のはっきりした東洋の竜が雲へのぼる。"),
    (43, "golden", "純金になった", 5, 50, 46,
     "Frames: 1 normal, 2 the tail turns gold, 3 half gold, 4 all gold, 5 shining pure gold goldfish with sparkles. Use lemon gold (hue above 50 degrees) and white, not orange.",
     "コマ：1 ふつう、2 尾が金に、3 半分金、4 全部金、5 キラキラ光る純金の金魚。金はレモン寄り（色相 50° より上）と白で、オレンジは使わない。",
     "A solid gold goldfish sparkling on the sand, same style as the normal goldfish.",
     "砂の上でキラキラ光る純金の金魚（ふつうの金魚と同じ絵柄で）。"),
    (44, "hermit", "人間不信", 8, 50, 46,
     "Frames: 1 swimming down to the sand, 2 touching the sand, 3 tail buried, 4 a quarter buried, 5 half buried, 6 three quarters, 7 only the head, 8 only the eyes peeking out of a sand mound.",
     "コマ：1 砂へ泳ぎ下りる、2 砂にふれる、3 尾がうまる、4 4 分の 1、5 半分、6 4 分の 3、7 頭だけ、8 砂の山から目だけのぞく。",
     "Only a goldfish's eyes peeking out of a sand mound, suspicious.",
     "砂の山から目だけのぞかせて、うたがう金魚。"),
    (45, "giant", "巨大化", 6, 120, 150,
     "Frames: the goldfish grows in 3 big steps until it fills the whole 160x240 screen; the last frame is a huge goldfish pressing against the glass, face fully inside the screen.",
     "コマ：3 段で大きくなり、160×240 の画面いっぱいに。最後のコマはガラスを内側から押す巨大な金魚、顔は画面の中に全部入る。",
     "A giant goldfish too big for its tank, pressing against the glass, cracks appearing.",
     "水槽からはみ出しそうな巨大な金魚、ガラスにひび（分かりやすく）。"),
    (46, "babies", "子だくさん", 5, 56, 56,
     "Frames: 1 normal, 2 the belly bulges unnaturally, 3 bigger, 4 bigger, 5 the biggest bulge, body stretched tall. Separately draw a baby goldfish (10x8): round body, big eyes, red lips, forked tail, 2 swim frames.",
     "コマ：1 ふつう、2 おなかが不自然にぼこっとふくらむ、3 もっと、4 もっと、5 いちばん大きく、体が縦にのびる。べつに、稚魚（10×8）：まるい体・大きな目・赤いくちびる・二股の尾、泳ぎ 2 コマ。",
     "A mother goldfish surrounded by many baby goldfish, same style as the normal goldfish.",
     "たくさんの稚魚にかこまれたお母さん金魚（ふつうの金魚と同じ絵柄で）。"),
    (47, "frog", "カエルにぱくっ", 1, 50, 46,
     "One frame: a surprised goldfish stuck to the tip of a frog's tongue.",
     "1 コマ：カエルの舌の先にくっついたびっくり顔の金魚。",
     "A goldfish stuck to a frog's long tongue, the frog's mouth wide open.",
     "カエルの長い舌にくっついた金魚と、大きく開いたカエルの口。"),
]
for no, key, name, n, w, h, en, ja, cen, cja in DEATHS:
    add(f"{key}_seq", f"No.{no} {name}：変化のコマ", D, n, w, h, en, ja)
    add(f"{key}_card", f"No.{no} {name}：カード", D, 1, 126, 83,
        "Death card illustration (game card art, 126x83, with a simple underwater tank background in light teal): " + cen,
        "死因カードの絵（126×83、うすい青緑の水槽の中のかんたんな背景）：" + cja)

# 4. お客さん
V = "4. お客さん"
for key, name, n, w, h, en, ja in [
    ("snail", "タニシ", 3, 16, 14, "A small pond snail: 2 frames crawling on glass, 1 frame hiding in its shell. Brown-grey shell, not orange.",
     "小さなタニシ：ガラスをはう 2 コマ、殻にかくれる 1 コマ。殻は茶灰色（オレンジはさける）。"),
    ("crab", "カニ", 6, 40, 30, "A red crab (deep red, not orange): 2 frames walking sideways, 2 frames claws open/closed, 1 angry face, 1 friendly pose making a heart with its claws.",
     "赤いカニ（濃い赤、オレンジはさける）：横歩き 2、はさみ開く/閉じる 2、おこった顔 1、はさみでハートを作るなかよし 1。"),
    ("shrimp", "エビ", 4, 36, 26, "A pink-and-white striped shrimp: 2 frames swimming, 1 back kick with the tail, 1 friendly pose waving its antennae.",
     "ピンクと白のしまのエビ：泳ぐ 2、尾で後ろげり 1、ひげをふるなかよし 1。"),
    ("turtle", "カメ", 6, 50, 28, "A green pond turtle: 3 frames swimming, 1 looking at the viewer, 1 blinking, 1 friendly pose with a goldfish riding on its back.",
     "緑のカメ：泳ぐ 3、こちらを見る 1、まばたき 1、背中に金魚を乗せるなかよし 1。"),
    ("loach", "ドジョウ", 7, 50, 12, "A brown spotted loach: 3 frames wiggling, 3 frames diving into sand, 1 face peeking out of the sand happily.",
     "茶色の点々のドジョウ：くねくね 3、砂にもぐる 3、砂から顔を出してうれしそう 1。"),
    ("catfish", "ナマズ", 8, 70, 40, "A dark blue-grey catfish with long whiskers: 3 frames swimming, 3 frames mouth opening wider and wider, 1 belly full after eating, 1 friendly pose stroking with its whiskers.",
     "長いひげの濃い青灰色のナマズ：泳ぐ 3、口がだんだん大きく開く 3、食べたあとおなかがふくれる 1、ひげでなでるなかよし 1。"),
    ("frog_sit", "カエル：座る", 2, 40, 34, "A bright green frog with big round eyes and red lips, cream belly, sitting facing the viewer: 2 frames breathing.",
     "大きなまるい目と赤いくちびる、クリームのおなかの黄緑のカエルが、正面向きで座る：息をする 2 コマ。"),
    ("frog_swim", "カエル：泳ぐ", 4, 40, 34, "The same frog swimming sideways facing left: legs stretch back, pull in, stretch, pull in (4 frames).",
     "同じカエルが左向きで泳ぐ：足を後ろへのばす・ちぢめる・のばす・ちぢめる（4 コマ）。"),
    ("frog_hop", "カエル：ジャンプ", 6, 40, 34, "The same frog hopping on sand, side view facing left: crouch, push off, mid-air stretched, land, settle (6 frames).",
     "同じカエルが砂の上をぴょん、左向き：かがむ・けり出す・空中でのびる・着地・おちつく（6 コマ）。"),
    ("frog_croak", "カエル：ゲコ", 4, 40, 34, "The same frog croaking, front view: mouth closed, half open, wide open with eyes squeezed, closing (4 frames).",
     "同じカエルが鳴く、正面：口を閉じる・半分・目をぎゅっとして大きく開ける・閉じる（4 コマ）。"),
    ("frog_tongue", "カエル：舌", 8, 80, 34, "The same frog shooting its tongue to the left: mouth opens, tongue starts, extends 25%, 50%, 100% (tip slightly larger and round), retracts 50%, 25%, mouth closes (8 frames).",
     "同じカエルが左へ舌をのばす：口を開ける・舌が出る・25%・50%・100%（先は少し大きくまるい）・50% にもどる・25%・口を閉じる（8 コマ）。"),
    ("frog_full", "カエル：おなかいっぱい", 2, 40, 34, "The same frog with a round full belly after eating, satisfied face, 2 frames.",
     "同じカエルが食べたあと、まるくふくれたおなかで満足そう（2 コマ）。"),
    ("frog_friend", "カエル：なかよし", 1, 40, 34, "The same frog smiling with eyes closed, friendly.",
     "同じカエルが目を閉じてにっこり、なかよし。"),
]:
    add(key, f"お客さん：{name}", V, n, w, h, en, ja)

# 5. イベントの道具
E = "5. イベントの道具"
for key, name, n, w, h, en, ja in [
    ("house_cat", "ネコ：奥の飼い猫", 3, 60, 50, "A grey tabby house cat seen behind the aquarium glass: 1 sitting, 2 leaning in and staring, 3 angry with ears back.",
     "水槽のガラスの向こうの灰色しまの飼い猫：1 座る、2 身を乗り出してのぞきこむ、3 耳をふせておこる。"),
    ("cat_paw", "ネコ：大きい手", 2, 40, 50, "A big furry grey tabby cat paw with pink pads and claws: 1 open, 2 grabbing.",
     "ピンクの肉球と爪のある、太くて大きい灰色しまの猫の手：1 開いた形、2 つかんだ形。"),
    ("vacuum", "掃除機のノズル", 1, 30, 40, "A vacuum cleaner hose and nozzle in grey-blue plastic coming down from above.",
     "上から下りてくる、灰青のプラスチックの掃除機のホースとノズル。"),
    ("bird", "鳥", 5, 40, 30, "A white-and-grey bird: 3 frames flapping, 1 swooping, 1 carrying something in its beak. Separately one white feather (6x10), 2 frames swaying.",
     "白と灰色の鳥：羽ばたき 3、急降下 1、くちばしで何かをくわえる 1。べつに白い羽 1 枚（6×10）、ゆれる 2 コマ。"),
    ("balloon_string", "風船のひも", 1, 4, 24, "A thin curly balloon string, white.", "白くて細い、くるっとした風船のひも。"),
    ("bulb", "停電：電球", 2, 10, 14, "A light bulb: 1 lit (lemon yellow), 2 off (grey).", "電球：1 点く（レモン色）、2 消える（灰色）。"),
    ("mystery", "なぞの粒", 2, 8, 8, "A mysterious glowing pellet, purple and cyan, 2 frames pulsing.", "なぞの光る粒、紫と水色、ぴかぴか 2 コマ。"),
    ("ufo", "UFO", 2, 48, 20, "A silver flying saucer with a glass dome and a little green alien inside, lights blinking (2 frames).",
     "ガラスのドームに小さな緑の宇宙人が乗った銀色の空飛ぶ円盤、ライトが点滅（2 コマ）。"),
    ("chef_hand", "板前の腕と手", 2, 30, 60, "A sushi chef's arm in a white sleeve coming down from the top: 1 hand holding a knife, 2 hand gripping. Hand only, no face.",
     "上から下りてくる白い袖の板前の腕：1 包丁を持つ手、2 にぎる手。手だけで顔はなし。"),
    ("meteor", "隕石", 4, 20, 20, "A rocky meteor glowing red-hot, 4 frames rotating, with a separate fire trail (20x30) and a sand crater (30x8).",
     "赤く焼けた岩の隕石、回る 4 コマ。べつに火の尾（20×30）と砂のクレーター（30×8）。"),
    ("ghost", "おばけ", 3, 30, 30, "A cute white ghost with a wavy hem: 2 frames swaying, 1 angry. Separately a blue will-o'-the-wisp (6x8), 2 frames.",
     "すそが波形のかわいい白いおばけ：ゆれる 2、おこる 1。べつに青いひとだま（6×8）、2 コマ。"),
    ("hook", "釣り針とミミズ", 2, 10, 16, "A fishing line, a silver hook and a pink worm on it, 2 frames wiggling.", "釣り糸、銀の針、ピンクのミミズ。くねる 2 コマ。"),
    ("heat", "猛暑：太陽・温度計・氷", 4, 30, 30, "A smiling hot sun (2 frames, rays rotating), a red thermometer (8x30), and an ice cube (12x12).",
     "にっこり笑う暑い太陽（光が回る 2 コマ）、赤い温度計（8×30）、氷（12×12）。"),
    ("camera", "カメラと写真", 3, 30, 24, "A small camera (2 frames: idle, flash) and a photo frame (30x24) with a goldfish picture.",
     "小さなカメラ（ふつう・フラッシュの 2 コマ）と、金魚の写真が入った額（30×24）。"),
    ("magic", "手品師の道具", 5, 30, 30, "Magician props: a black top hat, a white glove (2 frames: grab, point), a magic wand (2 frames: plain, sparkling tip).",
     "手品師の道具：黒いシルクハット、白い手袋（つかむ・指さすの 2 コマ）、魔法の杖（ふつう・先が光るの 2 コマ）。"),
    ("pigeon_fly", "ハト（飛ぶ）", 4, 30, 26, "A white pigeon flying, 4 frames of flapping.", "飛ぶ白いハト、羽ばたき 4 コマ。"),
    ("duck_toy", "アヒルのおもちゃ", 2, 16, 13, "A lemon-yellow rubber duck toy floating, 2 frames bobbing.", "水に浮かぶレモン色のアヒルのおもちゃ、ゆれる 2 コマ。"),
    ("finger", "指（はじく）", 2, 14, 20, "A human finger flicking: 1 ready, 2 flicked.", "はじく指：1 かまえ、2 はじいた形。"),
    ("net", "網", 3, 30, 40, "A fishing net with a dark wooden handle: 1 dry, 2 wet, 3 sagging with weight.", "暗い木の柄の網：1 かわいた網、2 ぬれた網、3 重みでたるんだ網。"),
    ("brush", "そうじのブラシ", 2, 20, 10, "A cleaning brush with a dark brown handle and white bristles, 2 frames scrubbing.", "こげ茶の柄と白い毛のそうじブラシ、こする 2 コマ。"),
]:
    add(key, f"道具：{name}", E, n, w, h, en, ja, face=False)

# 6. アイコン・図鑑
I = "6. アイコン・図鑑・タイトル"
ICONS = [("hungry", "腹ぺこ", "an empty bowl"), ("full", "満腹", "a full round belly"), ("want", "したいこと", "a speech bubble with a heart"),
         ("baby", "赤ちゃん", "a tiny baby goldfish"), ("clock", "時計", "a round clock"), ("shine", "光", "a sparkle"), ("btn", "ボタン", "a round push button"),
         ("ev_camera", "イベント：カメラ", "a camera"), ("ev_chef", "イベント：板前", "a sushi chef's hand with a knife"), ("ev_ghost", "イベント：おばけ", "a ghost"),
         ("ev_heat", "イベント：猛暑", "a hot sun"), ("ev_hook", "イベント：釣り針", "a fishing hook with a worm"), ("ev_magic", "イベント：手品師", "a top hat"),
         ("ev_meteor", "イベント：隕石", "a flaming meteor"), ("ev_ufo", "イベント：UFO", "a UFO"), ("ev_cat", "イベント：ネコ", "a cat face"),
         ("ev_blackout", "イベント：停電", "a light bulb turned off"), ("ev_mystery", "イベント：なぞの粒", "a glowing mystery pellet"),
         ("g_bonk", "しぐさ：ごつん", "a bump with stars"), ("g_hiccup", "しぐさ：しゃっくり", "a small 'hic' bubble"), ("g_nap", "しぐさ：うたた寝", "Zzz"),
         ("g_sneeze", "しぐさ：くしゃみ", "a sneeze burst"), ("g_tail", "しぐさ：しっぽ追い", "a curled fish tail with a circular arrow"),
         ("p_gold", "粒：金", "a gold pellet"), ("p_hot", "粒：熱い", "a red pellet with a flame"), ("p_ice", "粒：冷たい", "a snowflake pellet"),
         ("p_poison", "粒：毒", "a purple pellet with green dots"), ("p_seed", "粒：種", "a seed"), ("p_spark", "粒：ビリビリ", "a pellet with a lightning bolt"),
         ("t_bubble", "芸：泡", "a big bubble"), ("t_jump", "芸：ジャンプ", "a fish jumping arc"), ("t_pet", "芸：撫でる", "a petting hand"),
         ("t_puff", "芸：ふくらむ", "a puffed round fish"), ("t_rocket", "芸：ロケット", "a fish pointing up with a trail"), ("t_spin", "芸：回転", "a circular arrow"),
         ("v_snail", "お客さん：タニシ", "a pond snail"), ("v_crab", "お客さん：カニ", "a crab"), ("v_shrimp", "お客さん：エビ", "a shrimp"), ("v_turtle", "お客さん：カメ", "a turtle"),
         ("v_loach", "お客さん：ドジョウ", "a loach"), ("v_catfish", "お客さん：ナマズ", "a catfish"), ("v_frog", "お客さん：カエル", "a frog")]
for key, name, what in ICONS:
    add(f"icon_{key}", f"アイコン：{name}", I, 1, 12, 12,
        f"A tiny 12x12 pixel icon of {what}. Readable at 12x12: bold silhouette, 1-pixel dark outline, at most 4 colors.",
        f"12×12 の小さなアイコン：{name}。12×12 で分かるように、太い形・1 ドットの暗い輪郭・4 色まで。", face=False)
for no, key, name, *_ in DEATHS:
    add(f"{key}_small", f"No.{no} {name}：図鑑の小さいカード", I, 1, 34, 28,
        f"A small 34x28 zukan (encyclopedia) thumbnail of the death card 'No.{no}': the final look of the goldfish only, centered, readable at small size.",
        f"34×28 の図鑑の小さいカード（No.{no}）：金魚の最後の姿だけを中央に、小さくても分かるように。", face=False)
    add(f"{key}_cell", f"No.{no} {name}：図鑑のマス", I, 1, 18, 10,
        f"An 18x10 tiny zukan cell icon for 'No.{no}': the silhouette of the goldfish's final look, recognizable at 18x10.",
        f"18×10 の図鑑のマス（No.{no}）：金魚の最後の姿の形。18×10 で見分けられるように。", face=False)
add("logo", "タイトルロゴ", I, 2, 140, 50, "The game title logo in Japanese pixel lettering, playful, with a small goldfish; frame 2 adds a shine sweep.",
    "日本語のドット文字のタイトルロゴ、楽しい感じ、小さな金魚つき。2 コマ目は光が横切る。", face=False)


# ---------------- 書き出し ----------------
def bg_en(it):
    return ("Opaque background: a simple light teal underwater tank scene filling the whole card." if it["key"].endswith("_card")
            else "Fully transparent background.")


def bg_ja(it):
    return "背景は不透明：カード全体にうすい青緑のかんたんな水槽の中。" if it["key"].endswith("_card") else "背景は完全に透明。"


def image_prompt_en(it):
    face = " The goldfish faces LEFT." if it["face"] else ""
    extra = [PRIOR_EN] if prior(it) else []
    return " ".join([STYLE_EN, bg_en(it), COLOR_EN, sheet_en(it["n"], it["w"], it["h"]), "Content: " + it["en"] + face] + extra)


def image_prompt_ja(it):
    face = "金魚は左向き。" if it["face"] else ""
    extra = [PRIOR_JA] if prior(it) else []
    return "".join([STYLE_JA, bg_ja(it), COLOR_JA, sheet_ja(it["n"], it["w"], it["h"]), "中身：" + it["ja"], face] + extra)


def codex_prompt_en(it):
    n, w, h = it["n"], it["w"], it["h"]
    face = " Goldfish faces left." if it["face"] else ""
    return (
        f"Task: create the pixel art `kingyo/firmware/art/incoming/codex/{it['key']}.png` for the kingyo goldfish game. "
        "First run `git pull`. Read `kingyo/firmware/ART_SPEC.md` for the scene (its old one-eye fish description is outdated: the style reference wins) and match the goldfish "
        "in `kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` in style (two googly eyes, red lips, peach belly, stubby feet, thick dark outline). "
        f"Size: {n} frame(s) of exactly {w}x{h} pixels in one horizontal row (image {w * n}x{h}), RGBA. {bg_en(it)} "
        "1 pixel = 1 dot, no anti-aliasing, no semi-transparent pixels. "
        "Palette: body #fe8b1a, shade #f37017, belly #ffd8b8, lips #f04a2a, whites #ffffff, pupils and outline #1e0a05. "
        "Use orange (hue 14-48 degrees) only for the goldfish body; props must avoid that hue range. "
        f"Content: {it['en']}{face} "
        + (f"My earlier drawing(s) of this subject: {prior_paths(it)}. Keep their poses, timing and ideas, but redraw them in the style reference's look at this exact size. " if prior(it) else "")
        + (f"Current in-game screens for scene, size and timing only (old art style, do NOT copy their look): {game_paths(it)}. " if game_refs(it) else "")
        + f"Also write a 4x enlarged preview `art/incoming/codex/{it['key']}_x4.png`. "
        "Write the result at the top of `kingyo/firmware/CODEX_LOG.md` (what you drew, sizes, anything unsure with a confidence level). "
        "Do not edit any other files. Do not upload to the ESP32. Do not put real names or PC user paths in files or commits."
    )


def codex_prompt_ja(it):
    n, w, h = it["n"], it["w"], it["h"]
    face = "金魚は左向き。" if it["face"] else ""
    return (
        f"やること：金魚ゲーム kingyo のドット絵 `kingyo/firmware/art/incoming/codex/{it['key']}.png` を作る。"
        "最初に `git pull`。`kingyo/firmware/ART_SPEC.md` で場面を読み（金魚の見た目の説明は古い。画風の参考を優先）、"
        "`kingyo/firmware/art/ref_gpt/style_ref_goldfish.png` の金魚と同じ絵柄にする（ぎょろ目 2 つ・赤いくちびる・ピーチのおなか・小さな足・太い暗い輪郭）。"
        f"大きさ：1 コマ {w}×{h} ドットぴったりを {n} コマ横 1 列（画像は {w * n}×{h}）、RGBA。{bg_ja(it)}"
        "1 画素＝1 ドット、なめらか処理なし、半透明の画素なし。"
        "色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。"
        "オレンジ（色相 14〜48°）は金魚の体だけ。道具はその範囲をさける。"
        f"中身：{it['ja']}{face}"
        + (f"前に描いた絵：{prior_paths(it)}。ポーズ・動きの流れ・アイデアは残し、画風の参考の見た目で、この大きさぴったりに描き直す。" if prior(it) else "")
        + (f"今のゲームの画面（場面・大きさ・動きの流れの参考だけ。絵柄は古いのでまねしない）：{game_paths(it)}。" if game_refs(it) else "")
        + f"4 倍に大きくした確認用 `art/incoming/codex/{it['key']}_x4.png` も作る。"
        "結果は `kingyo/firmware/CODEX_LOG.md` の一番上に書く（描いたもの・大きさ・自信のない所は確信度つき）。"
        "ほかのファイルは書きかえない。ESP32 への書き込みはしない。実名や PC のユーザー名のパスをファイルや commit に入れない。"
    )


GROUP_FILE = {G: "1_fish", D: "2_deaths", V: "3_visitors", E: "4_props", I: "5_icons"}


def write(kind, title, intro, fn_en, fn_ja):
    # GitHub で開けるよう、区分ごとにファイルを分ける（1 つにすると 800KB をこえて表示されない）
    outdir = os.path.join(ROOT, "art_prompts")
    os.makedirs(outdir, exist_ok=True)
    head = ["見方：項目ごとに「英語のプロンプト」と「日本語訳」がある。**貼るのは英語のほう**（日本語訳は中身の確認用）。どれも省略なしで、そのままコピペできる。", "",
            "（`python3 tools/make_art_prompts.py` で作る。手で書きかえない）", ""]
    index = [f"# {title}", "", intro, ""] + head + ["| 区分 | ファイル | 項目数 |", "|---|---|---|"]
    for group, stem in GROUP_FILE.items():
        items = [it for it in ITEMS if it["group"] == group]
        fname = f"{kind}_{stem}.md"
        out = [f"# {title}：{group}", "", intro, ""] + head
        for it in items:
            pr = prior(it)
            mark = f"・前の絵あり：{'・'.join(f'{x:02d}' for x in pr)}" if pr else ""
            out += [f"## {it['name']}（`{it['key']}`・{it['n']} コマ・{it['w']}×{it['h']}{mark}）", "",
                    "英語のプロンプト", "", "```text", fn_en(it), "```", "",
                    "日本語訳", "", "```text", fn_ja(it), "```", ""]
        with open(os.path.join(outdir, fname), "w", encoding="utf-8") as f:
            f.write("\n".join(out))
        index.append(f"| {group} | [{fname}]({fname}) | {len(items)} |")
    with open(os.path.join(outdir, f"{kind}_README.md"), "w", encoding="utf-8") as f:
        f.write("\n".join(index) + "\n")


write("IMAGE", "画像生成 AI 用のプロンプト",
      "ChatGPT・Gemini などの画像生成にそのまま貼る。**毎回、画風の参考の絵を添付する**（`art/ref_gpt/` にある。番号の一覧は `art/ref_gpt/ref_overview.png`）。" + REF_NOTE_JA +
      "\n\n画像生成 AI はぴったりのドット数で出せないことが多い。出てきた絵は `kingyo/firmware/art/incoming/<日付>/` に置けば、"
      "クラウドの Claude がマス目に合わせて縮め、色をそろえてゲームに入れる。",
      image_prompt_en, image_prompt_ja)
write("CODEX", "Codex 用のプロンプト",
      "Codex にそのまま渡す（`codex exec` の引数か、TODO_FOR_CODEX.md の [X#] に貼る）。Codex はプログラムで 1 ドットずつ PNG を作る。",
      codex_prompt_en, codex_prompt_ja)
# 死因だけ、英語のプロンプトだけを番号順に並べたコピペ用（日本語訳は IMAGE_2_deaths.md）
def write_deaths_copy():
    items = [it for it in ITEMS if it["group"] == D]
    out = ["# 死因 47 種：コピペ用（英語のプロンプトだけ）", "",
           "1 つのコードブロックが 1 枚分。画像AIに 1 つずつ貼る。毎回、画風の参考 `style_ref_goldfish.png` を添付する。見出しに「前の絵あり」とある項目は、その絵も 2 枚目に添付する。",
           "日本語訳は [IMAGE_2_deaths.md](IMAGE_2_deaths.md)。背景が透明にならないときは、最後に次の 1 文を足す：", "",
           "```text", "If a transparent background is not possible, use a solid flat magenta background (#ff00ff) instead, with no other color touching it.", "```", "",
           "| No. | 死因 | 変化のコマ | カード |", "|---|---|---|---|"]
    for no, key, name, n, w, h, *_ in DEATHS:
        out.append(f"| {no} | {name} | {n} コマ・{w}×{h} | 126×83 |")
    out.append("")
    for it in items:
        pr = prior(it)
        mark = f"（前の絵あり：{'・'.join(f'{x:02d}' for x in pr)}）" if pr else ""
        out += [f"## {it['name']}{mark}", "", "```text", image_prompt_en(it), "```", ""]
    with open(os.path.join(ROOT, "art_prompts", "IMAGE_2_deaths_copy.md"), "w", encoding="utf-8") as f:
        f.write("\n".join(out))


write_deaths_copy()

# 全部を 1 つの HTML に：画像（画風の参考＋前の絵）とプロンプト（英語＋日本語訳）。コピーボタン・保存ボタンつき
def write_html():
    import base64, io, html
    from PIL import Image
    refdir = os.path.join(ROOT, "art", "ref_gpt")
    imgs = {}

    def enc(path, name):
        im = Image.open(path).convert("RGBA")
        im.thumbnail((1000, 1000), Image.LANCZOS)
        im = im.quantize(colors=48, method=Image.FASTOCTREE)   # 色を減らして軽くする（見た目はほぼ同じ）
        b = io.BytesIO(); im.save(b, "PNG", optimize=True)
        imgs[name] = base64.b64encode(b.getvalue()).decode()

    enc(os.path.join(refdir, "style_ref_goldfish.png"), "style_ref_goldfish.png")
    for n, sl in REF_FILES.items():
        enc(os.path.join(refdir, f"{n:02d}_{sl}.png"), f"{n:02d}_{sl}.png")
    for it in ITEMS:
        for g in game_refs(it):
            if g not in imgs: enc(os.path.join(GAME_DIR, g), g)
    E = html.escape
    out = ['<!DOCTYPE html><html lang="ja"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">',
           '<title>金魚の絵：画像とプロンプト全部</title><style>',
           'body{font-family:sans-serif;margin:0;background:#f4f4f7;color:#222}main{max-width:900px;margin:auto;padding:12px}',
           'h1{font-size:20px}h2{font-size:18px;margin-top:28px;border-bottom:2px solid #f37017}h3{font-size:15px;margin:0 0 6px}',
           '.it{background:#fff;border-radius:10px;padding:10px;margin:10px 0;box-shadow:0 1px 3px #0002}',
           '.att{display:flex;gap:8px;flex-wrap:wrap;margin:6px 0}.att figure{margin:0;text-align:center;font-size:12px}',
           '.att img{height:90px;background:#ccd;border-radius:6px;image-rendering:pixelated}',
           'textarea{width:100%;height:110px;font-size:12px;box-sizing:border-box}button,a.b{font-size:14px;padding:6px 12px;margin:4px 4px 0 0;border-radius:6px;border:1px solid #888;background:#fff;color:#222;text-decoration:none;display:inline-block}',
           'details{margin-top:6px;font-size:13px}nav a{margin-right:10px}.gal img{max-width:100%;background:#ccd;image-rendering:pixelated}',
           '</style></head><body><main>',
           '<h1>金魚の絵：画像とプロンプト全部</h1>',
           '<p>使い方：項目ごとに「添付する画像」を保存して画像AIに添付し、「英語をコピー」で文をコピーして貼る。日本語訳は中身の確認用。</p>',
           '<nav>' + "".join(f'<a href="#g{i}">{E(g)}</a>' for i, g in enumerate(GROUP_FILE)) + '<a href="#gal">画像の一覧</a></nav>']
    for gi, group in enumerate(GROUP_FILE):
        out.append(f'<h2 id="g{gi}">{E(group)}</h2>')
        for it in [x for x in ITEMS if x["group"] == group]:
            names = ["style_ref_goldfish.png"] + [f"{n:02d}_{REF_FILES[n]}.png" for n in prior(it)]
            figs = "".join(f'<figure><img data-k="{nm}" alt="{nm}"><br>{nm}<br><a class="b" data-dl="{nm}">保存</a></figure>' for nm in names)
            gfig = "".join(f'<figure><img data-k="{nm}" alt="{nm}"><br>{nm}</figure>' for nm in game_refs(it))
            gdiv = f'<details><summary>今のゲームの画面（見るだけ・添付しない）</summary><div class="att">{gfig}</div></details>' if gfig else ""
            out.append(f'<div class="it"><h3>{E(it["name"])}（{it["n"]} コマ・{it["w"]}×{it["h"]}）</h3>'
                       f'<div>添付する画像（{len(names)} 枚）</div><div class="att">{figs}</div>{gdiv}'
                       f'<textarea readonly>{E(image_prompt_en(it))}</textarea><button onclick="cp(this)">英語をコピー</button>'
                       f'<details><summary>日本語訳</summary><p>{E(image_prompt_ja(it))}</p></details></div>')
    out.append('<h2 id="gal">画像の一覧（原寸に近い大きさ）</h2><div class="gal">')
    for nm in [x for x in imgs if not x[:1].isalpha() or x.startswith("style")]:
        out.append(f'<p>{nm}<br><img data-k="{nm}" alt="{nm}"><br><a class="b" data-dl="{nm}">保存</a></p>')
    out.append('</div></main><script>const I=' + json.dumps(imgs) + ';'
               'document.querySelectorAll("[data-k]").forEach(e=>e.src="data:image/png;base64,"+I[e.dataset.k]);'
               'document.querySelectorAll("[data-dl]").forEach(a=>{a.href="data:image/png;base64,"+I[a.dataset.dl];a.download=a.dataset.dl;});'
               'function cp(b){const t=b.previousElementSibling;t.select();(navigator.clipboard?navigator.clipboard.writeText(t.value):Promise.reject()).catch(()=>document.execCommand("copy"));b.textContent="コピーしました";setTimeout(()=>b.textContent="英語をコピー",1500);}'
               '</script></body></html>')
    with open(os.path.join(ROOT, "art_prompts", "ALL_IMAGES_AND_PROMPTS.html"), "w", encoding="utf-8") as f:
        f.write("\n".join(out))


write_html()

# Codex がこのファイル 1 つを渡されるだけで作業を始められる指示書と、検査用の一覧（JSON）
def write_codex_task():
    man = []
    for it in ITEMS:
        man.append(dict(key=it["key"], name=it["name"], group=it["group"], frames=it["n"], w=it["w"], h=it["h"],
                        opaque=it["key"].endswith("_card"), out=f"art/incoming/codex/{it['key']}.png"))
    with open(os.path.join(ROOT, "art_prompts", "codex_manifest.json"), "w", encoding="utf-8") as f:
        json.dump(man, f, ensure_ascii=False, indent=0)
    L = ["# CODEX_ART_TASK.md — 金魚ゲームの絵を描く（Codex への指示書）", "",
         "**Codex へ：このファイルを渡されたら、下の「やり方」に従ってすぐ作業を始めてください。質問で止まらず、迷った所は確信度つきで CODEX_LOG.md に書いて先へ進む。**", "",
         "（このファイルは `python3 tools/make_art_prompts.py` で作る。手で書きかえない）", "",
         "## やり方（毎回これを守る）", "",
         "1. `git pull` する（`.git` に書けない設定なら飛ばしてよい）。作業する場所は `kingyo/firmware/`。",
         "2. 下の「項目の一覧」を上から見て、`art/incoming/codex/<key>.png` が**まだ無い項目**を 10 個まで選ぶ（1 回の作業は 10 個まで）。",
         "3. 1 項目ずつ、Python と Pillow で **1 ドットずつ** PNG を作る。描画のスクリプトは `art/incoming/codex/src/<key>.py` に置く（あとで直せるように）。",
         "4. 同じ絵を 4 倍に拡大した確認用 `art/incoming/codex/<key>_x4.png` も作る（拡大は最近傍法）。",
         "5. `python3 tools/check_codex_art.py` を実行し、エラーが出た項目は直す。",
         "6. 4 倍の確認用を自分で開いて見る。参考の絵と見くらべて、ぎょろ目 2 つ・赤いくちびる・足・太い輪郭がそろっているか確かめる。",
         "7. `CODEX_LOG.md` の一番上に `## [K#番号] 日時 絵 N 個の結果：…` で、描いた項目・自信のない所（確信度：高／中／低）・検査の結果を書く。",
         "8. commit・push する（件名は `codex: K#番号 絵 …`）。PC の Claude から `codex exec` で呼ばれたとき（`.git` に書けない）は commit せずに止まる。",
         "", "## 守ること", "",
         "- 画風は `art/ref_gpt/style_ref_goldfish.png` に合わせる（ぎょろ目 2 つ・赤いだ円のくちびる・ピーチのおなか・小さな足 2 つ・太い暗い輪郭・頭は左）。**これがいちばん優先**。",
         "- 色：体 #fe8b1a・かげ #f37017・おなか #ffd8b8・くちびる #f04a2a・白目 #ffffff・黒目と輪郭 #1e0a05。",
         "- オレンジ（色相 14〜48°）は金魚の体だけに使う（ゲームがその色を金魚の 6 色にぬりかえる）。道具やほかの生き物はその範囲をさける。",
         "- 大きさ：1 コマ W×H ドットぴったりを、コマ数ぶん横 1 列に並べる（画像の幅＝W×コマ数）。どのコマも体の中心は同じ位置。",
         "- 背景は透明（アルファは 0 か 255 だけ。半透明なし）。**カード（`_card`）だけは不透明**で、うすい青緑の水槽の背景を描く。",
         "- なめらか処理・ぼかし・グラデーションは使わない。",
         "- 参考の絵は 3 種類：",
         "  - 画風の参考 `art/ref_gpt/style_ref_goldfish.png`：見た目はこれに合わせる",
         "  - 前の絵 `art/ref_gpt/NN_*.png`：ポーズ・動きの流れ・アイデアを残す（大きさとコマ数はこの指示書に合わせる）",
         "  - 今のゲームの画面 `art/ref_game/*.png`：場面・大きさのつり合い・動きの流れを見るだけ。**金魚の絵柄は古い（目 1 つ）ので、まねしない**",
         "- `ART_SPEC.md` は場面の説明として読んでよい。ただし金魚の見た目の説明は古いので、画風の参考を優先する。",
         "- 書いてよいのは `art/incoming/codex/` の中と `CODEX_LOG.md` だけ。ほかのファイルは書きかえない。",
         "- ESP32 への書き込み・シリアル操作はしない。PR は作らない。実名・PC のユーザー名のパスをファイルや commit に入れない。",
         "", "## 項目の一覧（上から順にやる）", ""]
    for gi, group in enumerate(GROUP_FILE):
        L += [f"### {group}", ""]
        for it in [x for x in ITEMS if x["group"] == group]:
            refs = ["`art/ref_gpt/style_ref_goldfish.png`（画風）"]
            refs += [f"`art/ref_gpt/{n:02d}_{REF_FILES[n]}.png`（前の絵）" for n in prior(it)]
            refs += [f"`art/ref_game/{g}`（今のゲーム・見るだけ）" for g in game_refs(it)]
            L += [f"#### `{it['key']}` {it['name']}", "",
                  f"- 出力：`art/incoming/codex/{it['key']}.png`（{it['n']} コマ × {it['w']}×{it['h']} ＝ 画像 {it['w'] * it['n']}×{it['h']}・{'不透明' if it['key'].endswith('_card') else '背景透明'}）",
                  f"- 参考：{'、'.join(refs)}",
                  f"- 中身：{it['ja']}{'（金魚は左向き）' if it['face'] else ''}",
                  f"- Content (EN): {it['en']}", ""]
    with open(os.path.join(ROOT, "art_prompts", "CODEX_ART_TASK.md"), "w", encoding="utf-8") as f:
        f.write("\n".join(L))


write_codex_task()
print(len(ITEMS), "items")
