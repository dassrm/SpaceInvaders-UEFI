#include "Draw.h"
#include <assert.h>
#include <stdio.h>
int main(void) {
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
