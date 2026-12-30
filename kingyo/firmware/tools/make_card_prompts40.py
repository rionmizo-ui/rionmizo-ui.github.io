#!/usr/bin/env python3
"""死因カード 40 枚を画像 AI（GPT）で作るためのプロンプトと、カードの文章。
使い方（kingyo/firmware で）: python3 tools/make_card_prompts40.py
→ src/card_lines.h（ゲームに出るひとこと）、art_prompts/CARDS_40.md（文字だけ）、 art_prompts/CARDS_40.html（参考画像・コピーボタンつき）"""
import base64, html, io, os, re
from PIL import Image

INC = 'art/incoming/'
COMMON = """ドット絵のゲーム用の「死因カード」の絵を 1 枚描いてください。添付した画像の金魚と、同じ金魚・同じ絵柄にしてください。
添付画像は、左はしが基本の金魚、その右が場面や道具の参考です。参考のように何コマも並べず、下の【描くもの】の 1 場面だけを描いてください。参考と文章がちがうときは、文章を優先してください。

【大きさ】横 1536 × 縦 1024 の横長、1 枚だけ。あとで横 126 × 縦 83 ドットまで小さくするので、細かい線や小さい物は描かず、大きく単純な形にする。
【絵柄】太いこげ茶（#1e0a05）の縁、ベタ塗り、大きめのドット。ぼかし・グラデーション・光のにじみ・半透明・細かい模様・体の陰は使わない。
【金魚】ころんと丸い体、オレンジ（#fe8b1a）、おなかはうすい肌色（#ffd8b8）、白くて大きい丸い目が 2 つ、赤くて厚いくちびる、小さい背びれ、扇形のしっぽ、短い足が 2 本。文章に指定がなければ、頭は左向き。
【背景】うすい青緑（#5ecfb4）の水槽の中。下に、うすいベージュの砂を細く 1 本。ほかの飾りは入れない。背景は四角いっぱいまで塗る。
【構図】いちばん見せたい物を真ん中に大きく。金魚や道具は、上下左右のふちから少し離し、切れないようにする。
【色】オレンジは、体の色が変わっていない金魚の体だけに使う（あとで体の色を 6 色に変えるため）。
【入れない物】文字・数字・吹き出し・枠・ロゴ・署名。血や傷口のリアルな表現。
【ふんい気】こわくなく、まぬけで笑える感じ。"""

# No, id, 名前, ひとこと（カードと図鑑。16 文字まで）, 絵の中身, 参考（フォルダ種類, 名前, コマ）
D = 'die'; V = 'vis'; C = 'card'
CARDS = [
 (1,'instant','即死','はじめまして、さようなら。','来たばかりの金魚が、水槽の真ん中で、いきなりおなかを上にしてひっくり返っている。目は両方とも「×」、口は小さく開いて、きょとんとした顔。足は 2 本とも上を向いて、ぴんとのびている。けがも道具もなく、金魚だけを大きく描く。水面・水しぶき・飛びはねる動きは描かない。',(D,'instant',())),
 (2,'poison','毒入り','ごはんの見た目は大事。','体がむらさき色（#8a4ab8）に変わった金魚。目は「×」、舌を少し出している。左上に、ドクロのマークがついた、むらさきの丸いエサを 1 つ大きく。体から、むらさきの泡が 2〜3 個。',(D,'poison',(0,12,18))),
 (3,'frozen','冷凍魚','賞味期限だけは、のびた。','大きな四角い氷の中に、金魚がまるごと閉じこめられている。金魚の体は水色（#8ad8f0）で、びっくりした丸い目のまま固まっている。氷の角に白い光を 2 か所。',(D,'frozen',(0,12,20))),
 (4,'flower','頭に開花','頭の中が、お花畑。','金魚の頭のてっぺんから緑の茎と葉がのび、大きな赤い花（まん中は黄色）が 1 輪さいている。金魚はうっとりした笑い目。花は金魚の体の半分くらいの大きさ。',(D,'flower',(0,12,18))),
 (5,'burnt','自分もこんがり','外はカリッ、中もカリッ。','真っ黒な炭（#3a3436）になった金魚が、砂の上に座っている。目は白地に「×」、くちびるだけ赤い。頭から灰色のけむりが 1 本。火はもう消えている（炎は描かない）。',(D,'burnt',(12,17,23))),
 (6,'shock','感電','ごはんに、しびれた。','感電した瞬間の金魚。体のまわりに、太いレモン黄色（#ffe23a）のいなずまを 4 本。体は黒っぽく、白い骨がすけて見える。目は大きく見開き、口はギザギザ。',(D,'shock',(6,10,14))),
 (7,'sucked','吸い込まれた','ゴミと、まちがえられた。','上から大きな青灰色の掃除機の吸い口が下りてきて、金魚の頭を吸いこんでいる。金魚の体は、上に向かって細長くのびている。しっぽと足は下でばたばた。吸い口は大きく描く。',(D,'sucked',(4,10,16))),
 (8,'overpolished','磨きすぎ','汚れも色も、落ちました。','色が全部落ちて、真っ白になった金魚。おなかを上にして浮き、目は「×」。くちびるだけ赤い。体のまわりに白と水色のキラキラを 4 つ。横に緑と黄色のスポンジを 1 つ。',(D,'overpolished',(8,14,23))),
 (9,'cat','猫の手だった','見てたのは、飼い主じゃなかった。','上から太くて大きい猫の手（黒いもこもこの毛、指先はうすいベージュ、ピンクの肉球）がのびて、金魚をがしっとつかんでいる。金魚は目を見開き、口を大きくあけてあわてている。',(D,'cat',(4,12,18))),
 (10,'dizzy','回りすぎ','世界のほうが回っている。','金魚がさかさまにかたむいて、目が両方ともぐるぐるのうずまき。頭のまわりを、レモン黄色の星が 3 つ回っている。舌を少し出している。',(D,'dizzy',(6,12,20))),
 (11,'bubblegone','泡と消えた','のこったのは、目だけ。','金魚の体はもうなくて、白い大きな目玉が 2 つだけ、砂の上にちょこんとのっている。目玉は左右でちがう方を見ている。上には、はじけた水色の泡のかけらと小さい泡。金魚の体は描かない。',(D,'bubblegone',(10,15,23))),
 (12,'floataway','浮いたまま','もう、下りられない。','風船のようにまん丸にふくらんだ金魚。体の下に、風船のひもが 1 本ついて、ゆらゆらしている。ひれと足は小さい。こまった目で下を見ている。体に白いつやを 1 つ。',(D,'floataway',(4,12,16))),
 (13,'netted','すくえちゃった','まだ、生きてたのに。','大きなすくい網（青い輪、白い網目、右上へのびる茶色の柄）の中に、生きている金魚が入っている。金魚は目を見開いて、じたばたあばれている。水しぶきを 3 つ。',(D,'netted',(4,10,16))),
 (14,'stuck','ガラスに刺さった','前を見て泳ぎましょう。','左側に、たてのガラスの板。金魚の顔がガラスを突きやぶって、口と目だけ向こう側に出て、おなかがつかえて抜けない。穴のまわりに白い太いひびを 5〜6 本。',(D,'stuck',(8,14,20))),
 (15,'nowake','起きなかった','あと5分…のつもりだった。','目をつぶって、すやすや笑顔の金魚が砂の上で横になっている。口から、うすい水色の小さい魂（金魚の形、目が点）がふわっと上へ出ていく。',(D,'nowake',(6,14,20))),
 (16,'jumpout','飛び出した','水槽の外は、床だった。','水槽のふち（ガラスの角）を、金魚が左へ向かって元気よく飛びこえた瞬間。右下に水槽の水面と水しぶき、左側は水槽の外（うすいクリーム色の部屋。砂は描かない）。金魚は「しまった」という顔。',(D,'jumpout',(8,14,18))),
 (17,'abducted','宇宙人にさらわれた','お土産は、金魚1匹。','上に、うすむらさきと水色の大きな UFO。丸い窓に、緑の小さい宇宙人が 1 人。下へ太い黄緑の光の柱がのび、その中を金魚が足をばたばたさせて吸い上げられている。',(D,'abducted',(6,12,18))),
 (18,'sushi','寿司にされた','へい、おまち。','白いごはん（シャリ）の上に、金魚がネタとしてべたっとのっている。目は「×」。下に、濃い青のお皿。',(D,'sushi',(10,16,23))),
 (19,'possessed','おばけになった','入られちゃった。','金魚がうすい青緑のおばけになっている。体の下半分は足のかわりに、しゅるっとした 1 本のしっぽ。両わきに水色の人だまを 2 つ。顔はいつものまぬけな顔のまま。背景は少し暗い青緑。',(D,'possessed',(8,14,17))),
 (20,'fished','釣られた','おいしい話には、針がある。','上から太い白い糸がまっすぐ下り、大きな銀の釣り針が金魚のくちびるにかかっている。金魚は頭を上にしてつり上げられ、びっくり顔。針の先にピンクのミミズ。水しぶきを 2〜3 個。',(D,'fished',(8,14,18))),
 (21,'boiled','のぼせた','いい湯だな、が最後の言葉。','ゆでだこのように真っ赤（#e83a2a）になった金魚。目は「×」。頭に、たたんだ白いタオル。体から白い湯気を 3 本。右に赤い温度計を 1 本（目盛りだけ、数字なし）。',(D,'boiled',(6,12,20))),
 (22,'photo','写真になった','思い出の中で、生きている。','白いふちのインスタント写真が 1 枚、少しかたむいて砂の上に落ちている。写真の中に、びっくり顔の金魚の顔が大きく写っている。右に青いカメラ（参考のカメラと同じ形で、色は青）。写真の外に金魚は描かない。',(C,'photo',(77,37,121,74))),
 (23,'haircut','カニに真っ二つ','頭としっぽ、現地解散。','金魚が、頭の側としっぽの側の 2 つにきれいに分かれて、間が少しあいている。切り口はうすいピンクの平らな面（血は描かない）。顔は「あれ？」と気づいていない表情。右下に、赤いカニが大きいはさみを上げている。',(V,'crab_snip_fish',(10,))),
 (24,'squashed','カメにつぶされた','カメは急に止まれない。','大きな緑のカメが、どっしり砂の上に座っている。その下から、ぺちゃんこにつぶれた金魚の顔としっぽがはみ出している。金魚の目は「×」。カメは知らん顔。',(V,'turtle_walk',(0,))),
 (25,'loach','ドジョウのまね','もぐれたけど、出られない。','金魚が頭から砂にもぐり、しっぽと足だけ外に出て動けない。となりで茶色のドジョウがふしぎそうに見ている。ドジョウには細いひげ。',(V,'loach_dive_sand',(0,7))),
 (26,'catfish','ナマズにのまれた','あくびだと、思ったのに。','右に、青灰色の大きなナマズ。左を向いて口を大きく開け、金魚をひと口で飲みこむところ。口から金魚の顔だけが出て、助けてという目。ナマズに長いひげを 2 本。',(V,'catfish_eat_fish',(0,4))),
 (27,'kicked','エビにけられた','エビの後ろに立つな。','右下に、赤いエビ（オレンジにしない）が後ろ足を思いきりけり上げている。金魚はほっぺたが大きくへこみ、体が「く」の字に曲がって、左上へふっとんでいる。目は「×」。当たった所にレモン黄色の星形の光。',(C,'kicked',(78,28,121,74))),
 (28,'bug','バグった','金魚は応答していません。','ゲームがこわれたように、金魚の体が横に 5〜6 本の帯に切れて、左右にずれている。ずれた所に、ピンク・水色・黄緑・黒の四角いノイズ。目は片方だけ大きい。',(D,'bug',(8,14,20))),
 (29,'moss','コケまみれ','もう、水草でいいです。','もこもこの緑のコケにすっぽりおおわれて、こんもりした山になった金魚が砂の上にいる。コケの間から、あきらめた半目と赤いくちびるだけが見える。てっぺんに小さい芽が 1 本。',(D,'moss',(8,14,23))),
 (30,'stone','緊張で石化','緊張で、カチンコチン。','灰色の石（#8a8a92）になった金魚が、砂にめりこんで座っている。体に大きいひびを 3 本だけ。目は見開いたまま、口は一文字。まわりに小さい石のかけらを 3 つ。',(D,'stone',(8,14,23))),
 (31,'split','分裂失敗','三びき寄っても、まとまらず。','1 つの金魚の体に、頭が 3 つくっついている（上・左・下）。それぞれちがう方を見て、ちがう表情（びっくり・おこり・ねむそう）。体はくっついたまま、もちもちにのびている。',(D,'split',(8,14,18))),
 (32,'skeleton','空腹でスケルトン','ごはん、まだですか。','金魚の骨だけの姿。白い頭の骨に大きな黒い目の穴、太い背骨とあばら骨 5 本、しっぽの骨。砂の上に、からんと横たわっている。口は開いたまま。かわいく、こわくしない。',(D,'skeleton',(12,18,23))),
 (33,'overeat','食べすぎ','もう一口が、多かった。','まん丸に太った金魚が、画面いっぱいの大きさで砂の上にどすんと座っている。おなかが特に大きく、手足はちょこんと小さい。ほっぺたがふくらみ、苦しそうな半目。まわりに茶色のエサの粒を 3 つ。',(D,'overeat',(10,16,23))),
 (34,'fishman','魚人なのに溺死','人間になれた。水の中で。','金魚の体から、人間の長い足 2 本と腕 2 本がはえた魚人。水の中で手足をばたつかせておぼれている。目は「×」、口から大きい泡を 3 つ。足と腕はうすい肌色。',(D,'fishman',(8,14,18))),
 (35,'oldage','大往生','いい魚生でした。','年をとって色のうすくなった金魚。白いふさふさのまゆ毛と、長い白いひげ。目をつぶって、おだやかな笑顔で砂の上に横になっている。頭の上に黄色い天使の輪。小さいキラキラを 3 つ。',(D,'oldage',(10,16,23))),
 (36,'dragon','竜になった','鯉だけの特権じゃない。','金魚が竜になった姿。長くうねる体、鹿のような角が 2 本、長いひげ、短い手足。顔は金魚のまぬけな丸い目と赤いくちびるのまま。レモン黄色の雲を 2 つしたがえて、空へのぼっていく。体の色はオレンジ。',(D,'dragon',(6,10,14))),
 (37,'golden','純金になった','重すぎて、沈む24金。','全身がぴかぴかの純金（明るい金色 #ffd83a と濃い金色 #c89a10 の 2 色）になった金魚が、重さで砂に半分めりこんでいる。目も口も金色。白い十字のキラキラを 4 つ。',(D,'golden',(8,14,23))),
 (38,'giant','巨大化','水槽のほうが、小さくなった。','小さいガラスの水槽の中に、巨大になった金魚がぎゅうぎゅうにつまっている。ほっぺたがガラスに押しつけられ、ガラスに大きいひびが入り、水がふき出している。金魚は、こまった顔。',(D,'giant',(8,12,16))),
 (39,'babies','子だくさん','気づけば、大家族。','真ん中に、つかれ顔の親の金魚。まわりを、小さい子どもの金魚 8 匹がぐるっと囲んで泳いでいる。子どもは親と同じ形で、色はピンク・黄緑・水色・黄・むらさき。ピンクのハートを 1 つ。',(D,'babies',(8,14,23))),
 (40,'frog','カエルにぱくっ','舌は、見えないほど速い。','右に、左を向いた大きな黄緑のカエル。口から長いピンクの舌が左へのび、少し離れた所の金魚をぐるっと巻いてつかまえている。金魚は目が飛び出しそうなびっくり顔。カエルはすまし顔。',(D,'frog',(4,8,10))),
]
LINE_MAX = 16
# 英語（id: 名前 22 文字まで, ひとこと 32 文字まで。どちらも半角の英数と記号だけ）。直訳ではなく、英語で笑えるように書く
EN = {
 'instant': ('Dead on Arrival', 'Hello. Goodbye.'),
 'poison': ('Poisoned', 'Always check your food.'),
 'frozen': ('Frozen Fish', 'At least it will keep.'),
 'flower': ('In Full Bloom', 'Head full of flowers.'),
 'burnt': ('Well Done', 'Crispy outside. Crispy inside.'),
 'shock': ('Electrocuted', 'Shockingly good food.'),
 'sucked': ('Vacuumed Up', 'Mistaken for dirt.'),
 'overpolished': ('Over-Polished', 'No more dirt. No more fish.'),
 'cat': ("The Cat's Paw", 'That was not my owner watching.'),
 'dizzy': ('Spun Out', 'The world is spinning, not me.'),
 'bubblegone': ('Burst Like a Bubble', 'Only the eyes remain.'),
 'floataway': ('Floated Away', 'No way down now.'),
 'netted': ('Netted Alive', 'I was still using that life.'),
 'stuck': ('Stuck in the Glass', 'Watch where you swim.'),
 'nowake': ('Never Woke Up', 'Just five more minutes...'),
 'jumpout': ('Jumped Out', 'Outside the tank was the floor.'),
 'abducted': ('Abducted by Aliens', 'One goldfish, to go.'),
 'sushi': ('Made into Sushi', 'Order up!'),
 'possessed': ('Became a Ghost', 'Something moved in.'),
 'fished': ('Hooked', 'There is always a catch.'),
 'boiled': ('Boiled', '"Nice bath." - last words'),
 'photo': ('Became a Photo', 'Lives on in memories.'),
 'haircut': ('Cut in Half by a Crab', 'Head and tail parted ways.'),
 'squashed': ('Flattened by a Turtle', 'Turtles have no brakes.'),
 'loach': ('Copied the Loach', 'Got in. Could not get out.'),
 'catfish': ('Eaten by a Catfish', 'I thought it was a yawn.'),
 'kicked': ('Kicked by a Shrimp', 'Never stand behind a shrimp.'),
 'bug': ('Glitched', 'Goldfish is not responding.'),
 'moss': ('Overgrown', 'Fine. I am a plant now.'),
 'stone': ('Petrified', 'Scared stiff. Literally.'),
 'split': ('Failed to Split', 'Three heads, no better than one.'),
 'skeleton': ('Skin and Bones', 'Is dinner ready yet?'),
 'overeat': ('Overeaten', 'It was the last bite.'),
 'fishman': ('Drowned Merman', 'Became human. Underwater.'),
 'oldage': ('A Long, Full Life', 'It was a good life.'),
 'dragon': ('Became a Dragon', 'Not just for koi.'),
 'golden': ('Solid Gold', '24 karats. Sinks like a rock.'),
 'giant': ('Gigantic', 'The tank shrank.'),
 'babies': ('One Big Family', 'And suddenly, a crowd.'),
 'frog': ('Snapped Up by a Frog', 'The tongue is faster than sight.'),
}
ZH = {   # 繁体字（台湾）：名前, ひとこと。母語の人の確認はまだ
 'instant': ('當場暴斃', '初次見面，後會無期。'),
 'poison': ('吃到毒飼料', '飯，也是要看長相的。'),
 'frozen': ('冷凍魚', '只有保存期限變長了。'),
 'flower': ('頭頂開花', '腦袋裡，一片花海。'),
 'burnt': ('連自己也烤熟', '外酥，裡也酥。'),
 'shock': ('觸電', '這頓飯，很來電。'),
 'sucked': ('被吸走了', '被當成垃圾了。'),
 'overpolished': ('刷過頭了', '髒污和顏色，都刷掉了。'),
 'cat': ('原來是貓掌', '盯著我的，不是主人。'),
 'dizzy': ('轉過頭了', '在轉的是世界，不是我。'),
 'bubblegone': ('化為泡影', '只剩下眼睛。'),
 'floataway': ('一直浮著', '再也下不去了。'),
 'netted': ('不小心撈走了', '我明明還活著。'),
 'stuck': ('插在玻璃上', '游泳請看前方。'),
 'nowake': ('沒有醒來', '只是想再睡五分鐘…'),
 'jumpout': ('跳出去了', '魚缸外面，是地板。'),
 'abducted': ('被外星人抓走', '伴手禮：金魚一隻。'),
 'sushi': ('被做成壽司', '來，您的壽司。'),
 'possessed': ('變成幽靈了', '被附身了。'),
 'fished': ('被釣走了', '天下沒有白吃的餌。'),
 'boiled': ('泡到暈過去', '遺言是「水溫剛好」。'),
 'photo': ('變成照片了', '永遠活在回憶裡。'),
 'haircut': ('被螃蟹剪成兩半', '頭和尾巴，就地解散。'),
 'squashed': ('被烏龜壓扁', '烏龜煞不住車。'),
 'loach': ('學泥鰍', '鑽得進去，出不來。'),
 'catfish': ('被鯰魚吞了', '還以為牠在打哈欠。'),
 'kicked': ('被蝦子踢飛', '別站在蝦子後面。'),
 'bug': ('當機了', '金魚沒有回應。'),
 'moss': ('長滿青苔', '算了，當水草也行。'),
 'stone': ('緊張到石化', '這次是真的嚇傻了。'),
 'split': ('分裂失敗', '三隻湊一起，還是不成。'),
 'skeleton': ('餓成骷髏', '飯，還沒好嗎？'),
 'overeat': ('吃太飽', '就多了那一口。'),
 'fishman': ('魚人竟然溺水', '變成人了。在水裡。'),
 'oldage': ('壽終正寢', '這輩子，游得值得。'),
 'dragon': ('變成龍了', '不是只有鯉魚才行。'),
 'golden': ('變成純金', '24K，沉得特別快。'),
 'giant': ('巨大化', '是魚缸變小了。'),
 'babies': ('子孫滿堂', '一回神，已是大家庭。'),
 'frog': ('被青蛙一口吞', '舌頭快到看不見。'),
}
NAME_EN_MAX, LINE_EN_MAX = 22, 32
NAME_ZH_MAX, LINE_ZH_MAX = 9, 16


def prompt(c):
    return f"{COMMON}\n\n【この絵の題名】{c[2]}（題名の文字は絵に書かない）\n【描くもの】{c[4]}"


def refimg(c):
    kind, name, fr = c[5]; ims = []
    st = Image.open('art/ref_gpt/style_ref_goldfish.png').convert('RGBA')
    ims.append(st.crop((0, 0, st.width // 4, st.height // 3)))
    if kind == 'die': ims += [Image.open(f'{INC}user_deaths/frames/{name}_{n:02d}.png').convert('RGBA') for n in fr]
    elif kind == 'vis':   # 4 列×3 段の絵から、使うコマだけ
        im = Image.open(f'{INC}user_visitors/{name}.png').convert('RGBA'); w, hh = im.width // 4, im.height // 3
        ims += [im.crop((n % 4 * w, n // 4 * hh, n % 4 * w + w, n // 4 * hh + hh)) for n in fr]
    else: ims.append(Image.open(f'art/new/card/{name}_card_orange.png').convert('RGBA').crop(fr).resize(((fr[2] - fr[0]) * 5, (fr[3] - fr[1]) * 5), 0))   # 道具だけ
    out = []
    for im in ims:
        k = min(256 / im.height, 560 / im.width)
        out.append(im.resize((round(im.width * k), round(im.height * k)), Image.LANCZOS if k < 1 else Image.NEAREST))
    W = Image.new('RGB', (sum(i.width + 12 for i in out) + 12, 280), 'white'); x = 12
    for i in out: W.paste(i, (x, (280 - i.height) // 2), i); x += i.width + 12
    b = io.BytesIO(); W.quantize(64).save(b, 'PNG', optimize=True)
    return base64.b64encode(b.getvalue()).decode()


def main():
    src = open('src/logic.cpp', encoding='utf-8').read()
    names = dict(re.findall(r'\{"([a-z]+)", "([^"]+)", (?:SUDDEN|ENDING)', src))
    for i, c in enumerate(CARDS):
        assert c[0] == i + 1 and names[c[1]] == c[2], c[:3]
        assert len(c[3]) <= LINE_MAX, (c[2], len(c[3]))
        a, b = EN[c[1]]; assert len(a) <= NAME_EN_MAX and len(b) <= LINE_EN_MAX and (a + b).isascii(), (c[1], len(a), len(b))
        a, b = ZH[c[1]]; assert len(a) <= NAME_ZH_MAX and len(b) <= LINE_ZH_MAX, (c[1], len(a), len(b))
    assert len(CARDS) == 40
    m = ['# 死因カード 40 枚：GPT 用のプロンプトと、カードの文章', '', '作り方：`python3 tools/make_card_prompts40.py`（このファイルは手で直さない）。参考画像とコピーボタンつきは `CARDS_40.html`。',
         '', '## カードのひとこと（ゲームのカードと図鑑に出る）', '', '| No. | 名前 | ひとこと | 英語の名前 | 英語のひとこと |', '|---|---|---|---|---|']
    m += [f'| {c[0]} | {c[2]} | {c[3]} | {EN[c[1]][0]} | {EN[c[1]][1]} |' for c in CARDS]
    m += ['', '## プロンプト']
    for c in CARDS: m += ['', f'### No.{c[0]} {c[2]}（{c[1]}）', '', '```text', prompt(c), '```']
    open('art_prompts/CARDS_40.md', 'w', encoding='utf-8').write('\n'.join(m) + '\n')
    tab = {'CAUSE_LINE': {c[1]: c[3] for c in CARDS}, 'CAUSE_LINE_EN': {k: v[1] for k, v in EN.items()}, 'CAUSE_NAME_EN': {k: v[0] for k, v in EN.items()},
           'CAUSE_LINE_ZH': {k: v[1] for k, v in ZH.items()}, 'CAUSE_NAME_ZH': {k: v[0] for k, v in ZH.items()}}   # ゲーム用（CauseId の順。消した死に方は空）
    ids = re.findall(r'\{"([a-z]+)", "[^"]+", (?:SUDDEN|ENDING)', src)
    assert all(len(t) == 40 and set(t) <= set(ids) for t in tab.values())
    q = lambda t: t.replace('"', '\\"')
    open('src/card_lines.h', 'w', encoding='utf-8').write('// tools/make_card_prompts40.py が作る（手で直さない）。カードと図鑑の「ひとこと」と、英語・繁体字の名前\n#pragma once\n'
        + ''.join(f'static const char* const {n}[] = {{\n' + ''.join(f'  "{q(t.get(i, ""))}",   // {i}\n' for i in ids) + '};\n' for n, t in tab.items()))
    e = html.escape
    h = ['''<!DOCTYPE html><html lang="ja"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>死因カード 40 枚のプロンプト</title><style>
:root{color-scheme:light}body{font-family:system-ui,sans-serif;background:#fff8e8;color:#2a1408;max-width:760px;margin:0 auto;padding:16px;line-height:1.7}h1{font-size:1.35rem}section{background:#fff;border:2px solid #2a1408;border-radius:10px;padding:14px;margin:16px 0}h2{font-size:1.1rem;margin:0 0 6px}img{max-width:100%;border:1px solid #d8ccb0;border-radius:6px}pre{white-space:pre-wrap;background:#f6f0e0;padding:10px;border-radius:6px;font-size:.85rem;font-family:inherit}button{font:inherit;font-weight:700;background:#226e64;color:#fff;border:0;border-radius:8px;padding:10px 18px;min-height:44px}nav a{display:inline-block;padding:6px 9px;color:#226e64}p{margin:.4em 0}</style></head><body><h1>死因カード 40 枚のプロンプト</h1>
<ol><li>参考画像を長押し（PC は右クリック）で保存して、GPT に添付する</li><li>「プロンプトをコピー」を押して貼り、送る</li><li>できた絵を No. が分かる名前（例：05_burnt.png）で保存する</li></ol><p>まず No.5・11・12 の 3 枚で絵柄を確かめてから、残りを作るのがおすすめです。</p><nav>''']
    h += [f'<a href="#n{c[0]}">{c[0]}</a>' for c in CARDS] + ['</nav>']
    for c in CARDS:
        h.append(f'<section id="n{c[0]}"><h2>No.{c[0]} {e(c[2])}</h2><p>ひとこと：{e(c[3])}</p><img alt="{e(c[2])}の参考画像" src="data:image/png;base64,{refimg(c)}"><p><button type="button">プロンプトをコピー</button></p><pre>{e(prompt(c))}</pre></section>')
    h.append('''<script>document.addEventListener('click',async function(ev){var b=ev.target;if(b.tagName!=='BUTTON')return;var p=b.closest('section').querySelector('pre'),ok=false;try{await navigator.clipboard.writeText(p.textContent);ok=true}catch(e){var r=document.createRange();r.selectNodeContents(p);var s=getSelection();s.removeAllRanges();s.addRange(r);try{ok=document.execCommand('copy')}catch(x){}}b.textContent=ok?'コピーしました':'下の文を長押しでコピー';setTimeout(function(){b.textContent='プロンプトをコピー'},2000)})</script></body></html>''')
    open('art_prompts/CARDS_40.html', 'w', encoding='utf-8').write('\n'.join(h))


main()
