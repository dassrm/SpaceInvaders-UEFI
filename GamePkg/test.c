typedef struct {
  unsigned char Blue, Green, Red, Reserved;
} Pixel;
#include "Draw.h"
#include <assert.h>
#include <stdio.h>
static void arcadeTests(void) {
  key('r');
  mode = MENU;
  key('G');
  assert(mode == SLOTS && freeSpins == 3 && tick == 0);
  key(' ');
  key(' ');
  assert(rolling && freeSpins == 2);
  for (int i = 0; i < 65; i++) {
    step();
    draw();
  }
  assert(!rolling && tick == 0 && freeSpins == 2);
  for (int i = 0; i < 4; i++) {
    key('v');
    key('r');
    key('g');
    reel[0] = reel[2] = i;
    reel[1] = (i + 1) % 4;
    payout();
    assert(score == 20 && result == PAIR);
    key('X');
    draw();
    assert(result == TRIPLE && !peck && reel[1] == i);
    key('x');
    if (i == SEVEN)
      assert(score == 797);
    if (i == LOAF)
      assert(ship.life == 6);
    if (i == BIRD)
      assert(flock && pigeon);
    if (i == POO)
      assert(burst == 360 && pigeon);
    key('g');
    if (i == BIRD) {
      key(' ');
      assert(shots[0].life && shots[1].life && shots[2].life);
      for (int j = 0; j < 85; j++) {
        key('d');
        step();
        draw();
      }
    }
    if (i == POO) {
      step();
      assert(shots[0].life && shots[0].w == 14);
      key('g');
      step();
      assert(burst == 359);
      key('v');
    }
    key('g');
    reel[0] = SEVEN;
    reel[1] = reel[2] = LOAF;
    payout();
    key('x');
    assert(result == PAIR && !peck);
  }
  freeSpins = 0;
  score = 9;
  key(' ');
  assert(result == BROKE && !rolling && score == 9);
  draw();
  score = 10;
  key(13);
  assert(rolling && score == 0);
  for (int i = 0; i < 60; i++)
    step();
  key('v');
  key('r');
  assert(!pigeon && !burst && !flock && peck);
  key('v');
  key(' ');
  assert(pigeon && shots[0].w == 14);
  key('v');
  assert(!pigeon);
  key('r');
}

int main(void) {
  static Pixel frame[H][W];
  pixels = frame;
  arcadeTests();
  box(0, 0, 1, 1, 0x123456);
  assert(frame[0][0].Red == 0x12 && frame[0][0].Green == 0x34 &&
         frame[0][0].Blue == 0x56 && frame[0][0].Reserved == 0);
  key(13);
  assert(remaining == 30);
  key('a');
  assert(ship.x == 296);
  key('p');
  step();
  assert(tick == 0);
  key('p');
  bombs[0].life = 1;
  key('x');
  assert(!bombs[0].life && pulse == 300);
  key('f');
  step();
  assert(shots[0].life);
  for (int i = 0; i < 300; i++)
    step();
  assert(!pulse);
  draw();
  for (int level = 1; level <= 3; level++) {
    wave = level;
    formation();
    automatic = 0;
    for (int i = 1; i < 50; i++)
      aliens[i].life = 0;
    remaining = 1;
    aliens[0].life = 1;
    shots[0] = (entite){80, 90, 4, 10, 1};
    step();
    if (level < 3)
      assert(wave == level + 1 && remaining == 10 * (level + 3));
  }
  assert(mode == WON);
  key('r');
  assert(score == 0 && ship.life == 5);
  for (int i = 0; i < 30000 && mode == PLAY; i++)
    step();
  assert(mode == LOST);
  puts("PASS");
}
