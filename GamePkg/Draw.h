#include "Game.h"

#define MINT 0x52faca
#define PINK 0xff628c
#define GOLD 0xffcb64
#define WHITE 0xe1ecff
#define DIM 0x86a2ca
static Pixel (*pixels)[W];
static void box(int x, int y, int w, int h, unsigned c) {
  // Convert 0x00RRGGBB to GOP fields once per rectangle.
  Pixel color = {.Blue = c & 255,
                 .Green = (c >> 8) & 255,
                 .Red = (c >> 16) & 255,
                 .Reserved = 0};
  for (int j = y < 0 ? 0 : y; j < y + h && j < H; j++)
    for (int i = x < 0 ? 0 : x; i < x + w && i < W; i++)
      pixels[j][i] = color;
}
static void label(int x, int y, int scale, unsigned c, const char *s) {
  static const unsigned glyph[] = {
      075557, 026227, 071747, 071717, 055711, 074717, 074757, 071111, 075757,
      075717, 025755, 065656, 034443, 065556, 074647, 074644, 034553, 055755,
      072227, 011152, 055655, 044447, 057755, 057775, 025552, 065644, 025573,
      065655, 034716, 072222, 055557, 055552, 055775, 055255, 055222, 071247};
  while (*s) {
    int k = *s++;
    if (k != ' ') {
      unsigned bits = glyph[k <= '9' ? k - '0' : k - 'A' + 10];
      for (int j = 0; j < 15; j++)
        if (bits & (1u << (14 - j)))
          box(x + j % 3 * scale, y + j / 3 * scale, scale, scale, c);
    }
    x += 4 * scale;
  }
}
static void number(int x, int v, int digits, unsigned c) {
  char buf[7];
  buf[digits] = 0;
  while (digits) {
    buf[--digits] = '0' + v % 10;
    v /= 10;
  }
  label(x, 18, 3, c, buf);
}
static void sprite(int x, int y, const unsigned *rows, int w, int h,
                   unsigned c) {
  for (int j = 0; j < h; j++)
    for (int i = 0; i < w; i++)
      if (rows[j] & (1u << i))
        box(x + i * 2, y + j * 2, 2, 2, c);
}
#include "Arcade.h"

static void draw(void) {
  if (mode == SLOTS) {
    casinoScreen();
    return;
  }
  static const unsigned crab[] = {0x404,  0x208,  0x7fc, 0xffe, 0x1def,
                                  0x1fff, 0x1505, 0x208, 0x71c};
  static const unsigned jet[] = {384,   384,   960,   960,   9156,
                                 10212, 32766, 65535, 64575, 49155};
  box(0, 0, W, H, flash ? 0x16415a : 0x080e21);
  for (int i = 1; i < 140; i++)
    box(i * 197 % W, 52 + (i * i * 7 + i + tick / 4) % 397, 2, 2,
        i % 4 ? 0x1c2d50 : 0x405680);
  box(12, 46, 616, 2, 0x264066);
  label(18, 18, 3, DIM, "SCORE");
  number(90, score, 5, WHITE);
  label(205, 18, 3, DIM, "WAVE");
  number(266, wave, 1, GOLD);
  label(314, 18, 3, DIM, "LIFE");
  number(375, ship.life, 1, PINK);
  label(426, 18, 3, DIM, "PULSE");
  box(500, 21, 120, 8, 0x253554);
  box(500, 21, (300 - pulse) * 120 / 300, 8, MINT);
  for (int i = 0; i < 50; i++) {
    entite a = aliens[i];
    if (!a.life)
      continue;
    sprite(a.x, a.y + (tick / 15 + i / 10) % 2, crab, 13, 9,
           a.life > 1 ? WHITE
           : i < 10   ? PINK
           : i < 30   ? GOLD
                      : 0x81aaff);
  }
  for (int i = 0; i < 4; i++) {
    entite a = shields[i];
    if (!a.life)
      continue;
    box(a.x, a.y + 6, 48, 16, 0x23666d);
    box(a.x + 5, a.y, 38, 10, 0x23666d);
    for (int j = 0; j < a.life; j++)
      box(a.x + 5 + j * 8, a.y + 7, 6, 5, MINT);
  }
  if (!(immune / 3 % 2)) {
    if (pigeon) {
      bird(ship.x - 8, ship.y - 22 + tick / 6 % 2 * 2, 3, 0, tick / 6 % 2);
      if (flock)
        for (int side = -1; side <= 1; side += 2)
          bird(buddyX(side) - 16, ship.y - 5, 2, side > 0, !(tick / 6 % 2));
    } else
      sprite(ship.x, ship.y, jet, 16, 10, MINT);
  }
  birdEffects();
  for (int i = 0; i < MAX_SHOTS; i++)
    if (shots[i].life) {
      if (shots[i].w == 14) {
        box(shots[i].x + 5, shots[i].y + 11, 4, 9, 0xb78144);
        box(shots[i].x + 6, shots[i].y + 16, 2, 6, WHITE);
        turd(shots[i].x - 1, shots[i].y - 1, 1);
      } else
        box(shots[i].x, shots[i].y, 4, 10, WHITE);
    }
  for (int i = 0; i < 20; i++)
    if (bombs[i].life)
      box(bombs[i].x, bombs[i].y, 4, 9, PINK);
  box(12, 451, 616, 1, 0x264066);
  label(13, 462, 2, DIM, "AD MOVE  SPACE FIRE  X PULSE  P PAUSE  R RESET");
  label(399, 462, 2, automatic ? MINT : DIM, "F AUTO");
  label(465, 462, 2, GOLD, "G CASINO");
  label(549, 462, 2, pigeon ? MINT : PINK, "V PIGEON");
  if (mode != PLAY) {
    if (mode == MENU) {
      panelBox(66, 311, 508, 46, 5, 0x231940);
      keycap(87, 323, "G", 1, GOLD);
      signText(205, 327, 2, CREAM, "КАЗИНО ГОЛУБИНО");
      keycap(334, 323, "V", 1, MINT);
      signText(440, 327, 2, MINT, "СТАТЬ ГОЛУБЕМ");
      bird(535, 319, 2, 1, (cabinetClock / 8) % 2);
    }
    box(66, 163, 508, 140, MINT);
    box(68, 165, 504, 136, 0x101b35);
    static const char *const titles[] = {"SPACE INVADERS", "", "PAUSED",
                                         "VICTORY", "GAME OVER"};
    const char *title = titles[mode];
    int n = 0;
    while (title[n])
      n++;
    label(323 - n * 14, 192, 7, mode == LOST ? PINK : WHITE, title);
    if (mode == PAUSED)
      label(257, 256, 3, MINT, "P TO RESUME");
    else
      label(239, 256, 3, MINT, "ENTER TO START");
  }
}
