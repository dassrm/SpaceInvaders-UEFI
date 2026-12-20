#include "Font.h"
#define INK 0x130d2b
#define CREAM 0xfff1b4
#define NEON 0xff397c

// A common palette for the character, its projectiles and the slot strips.
static const unsigned palette[] = {0,        INK,      0x43496e, 0x818bbc,
                                   0xb5cbeb, 0xf7ffff, 0x21c59e, 0x9182fc,
                                   0xff992f, 0xffdc54, 0x733826, 0xae5125,
                                   0xe79139, 0xed214e, 0x9a133b, 0xff7282};
static int clipTop, clipBottom = H;
static void stamp(int x, int y, int z, const char *const *art, int flip) {
  for (int j = 0; art[j]; j++) {
    int n = 0;
    while (art[j][n])
      n++;
    int top = y + j * z, bot = top + z;
    if (top < clipTop)
      top = clipTop;
    if (bot > clipBottom)
      bot = clipBottom;
    if (bot <= top)
      continue;
    for (int i = 0; i < n; i++) {
      int c = art[j][flip ? n - 1 - i : i];
      if (c != '.')
        box(x + i * z, top, z, bot - top,
            palette[c >= 'A' ? c - 'A' + 10 : c - '0']);
    }
  }
}
static void bird(int x, int y, int z, int left, int flap) {
  static const char *const body[] = {".........1111...", "........134441..",
                                     "........134451..", ".......11111111.",
                                     ".......115115118", "........11111988",
                                     ".......1676631..", "11...113776641..",
                                     "13111433444441..", ".1333333445541..",
                                     "..12233344541...", ".11222234441....",
                                     "11..1111111.....", "......8..8......",
                                     ".....88..88.....", 0};
  static const char *const wing[] = {".....1111.......", "...1144431......",
                                     "..14443331......", ".13323321.......",
                                     "11221111........", 0};
  static const char *const up[] = {"..11............", "..141...........",
                                   "..14411.........", "...134411.......",
                                   "...1234431......", "....123331......",
                                   ".....1121.......", 0};
  stamp(x, y, z, body, left);
  stamp(x, y + (flap ? 3 : 7) * z, z, flap ? up : wing, left);
}
static void turd(int x, int y, int z) {
  static const char *const pile[] = {".......11.......", ".......1C1......",
                                     "......1CCB1.....", ".....1CCBBB1....",
                                     "....1CCBBBBA1...", ".....1AAAAA1....",
                                     "...11CCBBBBB1...", "..1CC55BB55BB1..",
                                     "..1BB11BB11BA1..", "...1AAAAAAA11...",
                                     ".11CCBBBBBBBB11.", "1CCBB155551BBBA1",
                                     "1BBBBB1111BBAAA1", ".1AAAAAAAAAAAA1.",
                                     "..111111111111..", 0};
  stamp(x, y, z, pile, 0);
}
static void icon(int x, int y, int kind) {
  static const char *const seven[] = {"................", "..111111111111..",
                                      ".19999999999991.", ".19FFFFFFFFFD91.",
                                      ".19DDDDDDDDDDE1.", ".19DEE1111DDE1..",
                                      ".1111...1DDE1...", ".......1FDD91...",
                                      "......1FDD91....", ".....1FDDD91....",
                                      ".....1FDDDE1....", "....1FDDDE1.....",
                                      "....19DDE91.....", "....199991......",
                                      ".....1111.......", 0};
  static const char *const bread[] = {"................", "..........1111..",
                                      "........1199951.", ".......19B89991.",
                                      ".....11998B9981.", "....19B89999881.",
                                      "...1998B999881..", "..19B89999881...",
                                      ".1598B998881....", ".1999998881.....",
                                      ".1999888B1......", ".18888BB1.......",
                                      "..1BBB11........", "...111..........",
                                      "................", 0};
  if (kind == BIRD)
    bird(x, y, 5, 0, 0);
  else if (kind == POO)
    turd(x, y, 5);
  else
    stamp(x, y, 5, kind == LOAF ? bread : seven, 0);
}
static void sparkle(int x, int y, int d, unsigned color) {
  box(x - d, y, 2 * d + 1, 1, color);
  box(x, y - d, 1, 2 * d + 1, color);
  box(x - 1, y - 1, 3, 3, color);
}
static void panelBox(int x, int y, int w, int h, int corner, unsigned c) {
  box(x + corner, y, w - 2 * corner, h, c);
  box(x, y + corner, w, h - 2 * corner, c);
}
static void keycap(int x, int y, const char *keyname, int n, unsigned c) {
  panelBox(x, y, n * 8 + 12, 22, 3, c);
  label(x + 7, y + 6, 2, INK, keyname);
}
static void signBoard(void) {
  int t = cabinetClock % 2400;
  box(0, 0, W, H, 0x100b26);
  for (int i = 0; i < 16; i++)
    box(0, 90 + i * 12, W, 12, 0x160c30 + i * 0x030102);
  for (int i = 0; i < 95; i++) {
    int x = i * 157 % W, y = (i * i * 17 + 27) % H;
    if (i % 7 == 0)
      sparkle(x, y, 2 + (t / 8 + i) % 4, 0xa781e7);
    else
      box(x, y, 2, 2, 0x684697);
  }
  for (int i = 0; i < 8; i++) {
    int dy = (i * 25 + t % 25);
    box(0, 280 + dy * dy / 200, W, 1, 0x462057);
  }
  for (int j = -9; j <= 9; j++)
    for (int i = 0; i < 100; i++)
      box(320 + j * (38 + i / 2), 280 + 2 * i, 2, 2, 0x321744);
  // Top marquee and two resident high rollers.
  panelBox(65, 16, 510, 78, 10, 0xa23664);
  panelBox(65, 11, 510, 78, 10, GOLD);
  panelBox(69, 15, 502, 70, 8, 0xc02360);
  panelBox(80, 23, 480, 54, 6, 0x441448);
  for (int i = 0; i < 30; i++) {
    unsigned c = (t / 5 + i) % 3 ? 0xff9373 : CREAM;
    box(86 + 16 * i, 17, 5, 4, c);
    box(86 + 16 * i, 79, 5, 4, c);
  }
  signText(320, 39, 4, 0xa93652, "КАЗИНО ГОЛУБИНО");
  signText(320, 35, 4, CREAM, "КАЗИНО ГОЛУБИНО");
  for (int i = 0; i < 2; i++) {
    int x = i ? 547 : 13;
    int y = 25 + ((t / 10 + i) % 2) * 3;
    bird(x, y, 5, i, (t / 9 + i) % 2);
    int a = x + (i ? 7 : 42);
    box(a, y - 4, 31, 7, GOLD);
    for (int j = 0; j < 3; j++)
      box(a + 12 * j, y - 11, 7, 9, GOLD);
    box(a + 13, y - 3, 5, 5, NEON);
  }
  panelBox(60, 102, 520, 222, 10, 0x4b155c);
  panelBox(60, 96, 520, 221, 10, 0xfb549c);
  panelBox(64, 100, 512, 213, 8, 0x842772);
  panelBox(71, 107, 498, 199, 6, 0x251544);
  signText(156, 119, 2, DIM, "ОЧКИ");
  amount(221, 119, score, CREAM);
  if (freeSpins) {
    signText(389, 119, 2, MINT, "БЕСПЛАТНЫХ");
    amount(472, 119, freeSpins, MINT);
  } else
    signText(403, 119, 2, GOLD, "СТАВКА 10");
  // A clipped, continuous strip per reel. Left stops first.
  for (int i = 0; i < 3; i++) {
    int x = 91 + 156 * i;
    int stop = 32 + 14 * i;
    int dt = rolling && rolling < stop ? stop - rolling : 0;
    int offset = (dt > 12 ? (dt - 6) * 18 : dt * dt * 3 / 4);
    int k = (reel[i] + offset / 120) % SYMBOLS;
    int shift = offset % 120;
    panelBox(x - 5, 143, 156, 150, 6, INK);
    panelBox(x - 1, 147, 148, 142, 4,
             !rolling && result == TRIPLE ? MINT : GOLD);
    box(x + 3, 151, 140, 134, 0xfff4dc);
    for (int a = 0; a < 5; a++) {
      unsigned color = 0xc8a2a0 + a * 0x0a0f0b;
      box(x + 3, 151 + a * 5, 140, 5, color);
      box(x + 3, 280 - a * 5, 140, 5, color);
    }
    clipTop = 151;
    clipBottom = 285;
    icon(x + 33, 181 - shift, k);
    icon(x + 33, 301 - shift, (k + 1) % SYMBOLS);
    icon(x + 33, 61 - shift, (k + 3) % SYMBOLS);
    clipTop = 0;
    clipBottom = H;
    for (int j = 0; j < 6; j++) {
      box(x + 3 + 2 * j, 206 + 2 * j, 2, 24 - 4 * j, NEON);
      box(x + 141 - 2 * j, 206 + 2 * j, 2, 24 - 4 * j, NEON);
    }
  }
  for (int i = 0; i < 8; i++) {
    unsigned c = (i + t / 4) % 3 ? 0xff9b61 : CREAM;
    box(76, 142 + 20 * i, 6, 6, c);
    box(558, 142 + 20 * i, 6, 6, c);
  }
  // Lever drops on the first few frames.
  int drop =
      rolling && rolling < 14 ? (rolling < 7 ? rolling : 14 - rolling) * 9 : 0;
  box(580, 211, 25, 38, 0x783560);
  box(583, 215, 19, 28, 0xf7925a);
  box(595, 150 + drop, 10, 80 - drop, 0x9983bf);
  box(596, 150 + drop, 4, 80 - drop, WHITE);
  panelBox(582, 122 + drop, 36, 36, 7, 0xb52050);
  panelBox(582, 118 + drop, 36, 33, 7, NEON);
  box(589, 124 + drop, 9, 6, WHITE);
}
static void casinoScreen(void) {
  signBoard();
  if (beak) {
    int target = 164 + 156 * oddReel;
    int left = oddReel == 2;
    int distance = 20 + (20 - beak) * (20 - beak);
    int x = left ? target + distance : target - distance - 96;
    bird(x, 189 - (20 - beak) * 3, 6, left, beak / 3 % 2);
    for (int i = 0; i < 8; i++)
      sparkle(target + (i % 3 - 1) * (21 - beak) * 4,
              215 + (i / 3 - 1) * (21 - beak) * 5, 5, GOLD);
  }
  const char *title = "КРУТИ БАРАБАНЫ";
  const char *hint = "ПАРА +20    ТРОЙКА БОНУС";
  unsigned color = GOLD;
  if (rolling) {
    title = "ГУР-ГУР-ГУР...";
    hint = "ГОЛУБЬ СЧИТАЕТ ТВОИ ДЕНЬГИ";
  } else if (result == TRIPLE) {
    color = MINT;
    switch (reel[0]) {
    case SEVEN:
      title = "ДЖЕКПОТ +777";
      hint = "СТИПЕНДИЯ ПРИШЛА!";
      break;
    case BIRD:
      title = "ГОЛУБИНАЯ МАФИЯ";
      hint = lastWin ? "ОТКАТ +100 ОЧКОВ" : "ТЕПЕРЬ ВАС ТРОЕ";
      break;
    case POO:
      title = "ОРБИТАЛЬНЫЙ ПОНОС";
      hint = "12 СЕКУНД БЕШЕНОЙ СТРЕЛЬБЫ";
      break;
    case LOAF:
      title = lastWin ? "+100 ОЧКОВ" : "+1 ЖИЗНЬ";
      hint = "БАТОН ЖИВОТВОРЯЩИЙ";
      break;
    }
  } else if (result == PAIR) {
    title = "ПАРА +20";
    color = MINT;
    hint = peck ? "КЛЮНИ БАРАБАН И СОБЕРИ ТРОЙКУ" : "КЛЮВ НА ПЕРЕЗАРЯДКЕ";
  } else if (result == MISS) {
    static const char *const loss[] = {"БАТОН НЕ ВЫПАЛ", "МИМО КОРМУШКИ",
                                       "ТЕБЯ ОБКЛЕВАЛИ", "ПРОЩАЙ СТИПЕНДИЯ"};
    title = loss[joke];
    color = PINK;
    hint = "ДИЛЕР УЛЕТЕЛ НА МАЛЬДИВЫ";
  } else if (result == BROKE) {
    title = "ДАЖЕ КРОШЕК НЕТ";
    color = PINK;
    hint = "СБЕЙ ПРИШЕЛЬЦА ЗА 10 ОЧКОВ";
  }
  panelBox(56, 329, 528, 79, 6, 0x24143f);
  signText(320, 341, 3, color, title);
  if (!rolling && result == PAIR && peck) {
    keycap(133, 372, "X", 1, GOLD);
    signText(333, 376, 2, CREAM, hint);
  } else
    signText(320, 376, 2, WHITE, hint);
  keycap(65, 430, "SPACE", 5, GOLD);
  signText(168, 434, 2, WHITE, "КРУТИТЬ");
  keycap(253, 430, "G", 1, PINK);
  signText(309, 434, 2, WHITE, "В БОЙ");
  keycap(394, 430, "V", 1, MINT);
  signText(497, 434, 2, WHITE, "В БОЙ ГОЛУБЕМ");
  for (int i = 0; i < party; i++) {
    int t = (int)(cabinetClock % 2400);
    int x = (i * 179 + t * 2) % 640, y = (i * 97 + t * (3 + i % 4)) % 480;
    if (y < 325 || x < 50 || x > 590)
      box(x, y, 3 + i % 3, 6, i % 2 ? GOLD : MINT);
  }
}
static void birdEffects(void) {
  if (splat) {
    int radius = 12 - splat;
    for (int i = -1; i <= 1; i++)
      for (int j = -1; j <= 1; j++) {
        box(splatX + 2 * i * radius, splatY + 2 * j * radius, 5, 5, 0xeead59);
        box(splatX + i * radius, splatY + j * radius, 3, 3, WHITE);
      }
  }
  if (pigeon && burst) {
    panelBox(181, 308, 278, 34, 3, INK);
    signText(320, 313, 2, GOLD, "ОРБИТАЛЬНЫЙ ПОНОС");
    box(193, 333, 254 * burst / BURST_TIME, 3, PINK);
  }
}
