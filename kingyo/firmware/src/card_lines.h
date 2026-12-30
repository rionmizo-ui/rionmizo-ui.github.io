// tools/make_card_prompts40.py が作る（手で直さない）。カードと図鑑の「ひとこと」と、英語・繁体字の名前
#pragma once
static const char* const CAUSE_LINE[] = {
  "はじめまして、さようなら。",   // instant
  "ごはんの見た目は大事。",   // poison
  "賞味期限だけは、のびた。",   // frozen
  "頭の中が、お花畑。",   // flower
  "外はカリッ、中もカリッ。",   // burnt
  "ごはんに、しびれた。",   // shock
  "ゴミと、まちがえられた。",   // sucked
  "汚れも色も、落ちました。",   // overpolished
  "見てたのは、飼い主じゃなかった。",   // cat
  "",   // bird
  "世界のほうが回っている。",   // dizzy
  "のこったのは、目だけ。",   // bubblegone
  "もう、下りられない。",   // floataway
  "まだ、生きてたのに。",   // netted
  "前を見て泳ぎましょう。",   // stuck
  "",   // knotted
  "",   // flat
  "あと5分…のつもりだった。",   // nowake
  "水槽の外は、床だった。",   // jumpout
  "お土産は、金魚1匹。",   // abducted
  "へい、おまち。",   // sushi
  "",   // meteor
  "入られちゃった。",   // possessed
  "おいしい話には、針がある。",   // fished
  "いい湯だな、が最後の言葉。",   // boiled
  "思い出の中で、生きている。",   // photo
  "",   // pigeon
  "頭としっぽ、現地解散。",   // haircut
  "カメは急に止まれない。",   // squashed
  "もぐれたけど、出られない。",   // loach
  "あくびだと、思ったのに。",   // catfish
  "エビの後ろに立つな。",   // kicked
  "金魚は応答していません。",   // bug
  "",   // duck
  "もう、水草でいいです。",   // moss
  "緊張で、カチンコチン。",   // stone
  "三びき寄っても、まとまらず。",   // split
  "ごはん、まだですか。",   // skeleton
  "もう一口が、多かった。",   // overeat
  "人間になれた。水の中で。",   // fishman
  "いい魚生でした。",   // oldage
  "鯉だけの特権じゃない。",   // dragon
  "重すぎて、沈む24金。",   // golden
  "",   // hermit
  "水槽のほうが、小さくなった。",   // giant
  "気づけば、大家族。",   // babies
  "舌は、見えないほど速い。",   // frog
};
static const char* const CAUSE_LINE_EN[] = {
  "Hello. Goodbye.",   // instant
  "Always check your food.",   // poison
  "At least it will keep.",   // frozen
  "Head full of flowers.",   // flower
  "Crispy outside. Crispy inside.",   // burnt
  "Shockingly good food.",   // shock
  "Mistaken for dirt.",   // sucked
  "No more dirt. No more fish.",   // overpolished
  "That was not my owner watching.",   // cat
  "",   // bird
  "The world is spinning, not me.",   // dizzy
  "Only the eyes remain.",   // bubblegone
  "No way down now.",   // floataway
  "I was still using that life.",   // netted
  "Watch where you swim.",   // stuck
  "",   // knotted
  "",   // flat
  "Just five more minutes...",   // nowake
  "Outside the tank was the floor.",   // jumpout
  "One goldfish, to go.",   // abducted
  "Order up!",   // sushi
  "",   // meteor
  "Something moved in.",   // possessed
  "There is always a catch.",   // fished
  "\"Nice bath.\" - last words",   // boiled
  "Lives on in memories.",   // photo
  "",   // pigeon
  "Head and tail parted ways.",   // haircut
  "Turtles have no brakes.",   // squashed
  "Got in. Could not get out.",   // loach
  "I thought it was a yawn.",   // catfish
  "Never stand behind a shrimp.",   // kicked
  "Goldfish is not responding.",   // bug
  "",   // duck
  "Fine. I am a plant now.",   // moss
  "Scared stiff. Literally.",   // stone
  "Three heads, no better than one.",   // split
  "Is dinner ready yet?",   // skeleton
  "It was the last bite.",   // overeat
  "Became human. Underwater.",   // fishman
  "It was a good life.",   // oldage
  "Not just for koi.",   // dragon
  "24 karats. Sinks like a rock.",   // golden
  "",   // hermit
  "The tank shrank.",   // giant
  "And suddenly, a crowd.",   // babies
  "The tongue is faster than sight.",   // frog
};
static const char* const CAUSE_NAME_EN[] = {
  "Dead on Arrival",   // instant
  "Poisoned",   // poison
  "Frozen Fish",   // frozen
  "In Full Bloom",   // flower
  "Well Done",   // burnt
  "Electrocuted",   // shock
  "Vacuumed Up",   // sucked
  "Over-Polished",   // overpolished
  "The Cat's Paw",   // cat
  "",   // bird
  "Spun Out",   // dizzy
  "Burst Like a Bubble",   // bubblegone
  "Floated Away",   // floataway
  "Netted Alive",   // netted
  "Stuck in the Glass",   // stuck
  "",   // knotted
  "",   // flat
  "Never Woke Up",   // nowake
  "Jumped Out",   // jumpout
  "Abducted by Aliens",   // abducted
  "Made into Sushi",   // sushi
  "",   // meteor
  "Became a Ghost",   // possessed
  "Hooked",   // fished
  "Boiled",   // boiled
  "Became a Photo",   // photo
  "",   // pigeon
  "Cut in Half by a Crab",   // haircut
  "Flattened by a Turtle",   // squashed
  "Copied the Loach",   // loach
  "Eaten by a Catfish",   // catfish
  "Kicked by a Shrimp",   // kicked
  "Glitched",   // bug
  "",   // duck
  "Overgrown",   // moss
  "Petrified",   // stone
  "Failed to Split",   // split
  "Skin and Bones",   // skeleton
  "Overeaten",   // overeat
  "Drowned Merman",   // fishman
  "A Long, Full Life",   // oldage
  "Became a Dragon",   // dragon
  "Solid Gold",   // golden
  "",   // hermit
  "Gigantic",   // giant
  "One Big Family",   // babies
  "Snapped Up by a Frog",   // frog
};
static const char* const CAUSE_LINE_ZH[] = {
  "初次見面，後會無期。",   // instant
  "飯，也是要看長相的。",   // poison
  "只有保存期限變長了。",   // frozen
  "腦袋裡，一片花海。",   // flower
  "外酥，裡也酥。",   // burnt
  "這頓飯，很來電。",   // shock
  "被當成垃圾了。",   // sucked
  "髒污和顏色，都刷掉了。",   // overpolished
  "盯著我的，不是主人。",   // cat
  "",   // bird
  "在轉的是世界，不是我。",   // dizzy
  "只剩下眼睛。",   // bubblegone
  "再也下不去了。",   // floataway
  "我明明還活著。",   // netted
  "游泳請看前方。",   // stuck
  "",   // knotted
  "",   // flat
  "只是想再睡五分鐘…",   // nowake
  "魚缸外面，是地板。",   // jumpout
  "伴手禮：金魚一隻。",   // abducted
  "來，您的壽司。",   // sushi
  "",   // meteor
  "被附身了。",   // possessed
  "天下沒有白吃的餌。",   // fished
  "遺言是「水溫剛好」。",   // boiled
  "永遠活在回憶裡。",   // photo
  "",   // pigeon
  "頭和尾巴，就地解散。",   // haircut
  "烏龜煞不住車。",   // squashed
  "鑽得進去，出不來。",   // loach
  "還以為牠在打哈欠。",   // catfish
  "別站在蝦子後面。",   // kicked
  "金魚沒有回應。",   // bug
  "",   // duck
  "算了，當水草也行。",   // moss
  "這次是真的嚇傻了。",   // stone
  "三隻湊一起，還是不成。",   // split
  "飯，還沒好嗎？",   // skeleton
  "就多了那一口。",   // overeat
  "變成人了。在水裡。",   // fishman
  "這輩子，游得值得。",   // oldage
  "不是只有鯉魚才行。",   // dragon
  "24K，沉得特別快。",   // golden
  "",   // hermit
  "是魚缸變小了。",   // giant
  "一回神，已是大家庭。",   // babies
  "舌頭快到看不見。",   // frog
};
static const char* const CAUSE_NAME_ZH[] = {
  "當場暴斃",   // instant
  "吃到毒飼料",   // poison
  "冷凍魚",   // frozen
  "頭頂開花",   // flower
  "連自己也烤熟",   // burnt
  "觸電",   // shock
  "被吸走了",   // sucked
  "刷過頭了",   // overpolished
  "原來是貓掌",   // cat
  "",   // bird
  "轉過頭了",   // dizzy
  "化為泡影",   // bubblegone
  "一直浮著",   // floataway
  "不小心撈走了",   // netted
  "插在玻璃上",   // stuck
  "",   // knotted
  "",   // flat
  "沒有醒來",   // nowake
  "跳出去了",   // jumpout
  "被外星人抓走",   // abducted
  "被做成壽司",   // sushi
  "",   // meteor
  "變成幽靈了",   // possessed
  "被釣走了",   // fished
  "泡到暈過去",   // boiled
  "變成照片了",   // photo
  "",   // pigeon
  "被螃蟹剪成兩半",   // haircut
  "被烏龜壓扁",   // squashed
  "學泥鰍",   // loach
  "被鯰魚吞了",   // catfish
  "被蝦子踢飛",   // kicked
  "當機了",   // bug
  "",   // duck
  "長滿青苔",   // moss
  "緊張到石化",   // stone
  "分裂失敗",   // split
  "餓成骷髏",   // skeleton
  "吃太飽",   // overeat
  "魚人竟然溺水",   // fishman
  "壽終正寢",   // oldage
  "變成龍了",   // dragon
  "變成純金",   // golden
  "",   // hermit
  "巨大化",   // giant
  "子孫滿堂",   // babies
  "被青蛙一口吞",   // frog
};
