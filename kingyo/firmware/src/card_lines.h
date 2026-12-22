// tools/make_card_prompts40.py が作る（手で直さない）。カードと図鑑の「ひとこと」と、英語の名前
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
  "足はあるのに、泳げない。",   // fishman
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
  "Got legs. Forgot how to swim.",   // fishman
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
