// MIT, adapted from mot-prog SpaceInvaders,
// src/C_files/{entite,collisions,jeu}.c
#define W 640
#define H 480
typedef struct {
  int x, y, w, h, life;
} entite;
enum { MENU, PLAY, PAUSED, WON, LOST, SLOTS };
enum { MAX_SHOTS = 64 };
static entite ship, aliens[50], shields[4], shots[MAX_SHOTS], bombs[20];
static int mode, wave, score, tick, dir, reload, pulse, immune, flash,
    remaining, automatic;
static unsigned seed;
static unsigned randomNext(void) {
  seed = seed * 1664525u + 1013904223u;
  return seed >> 8;
}

// Sprite dimensions live in each entity instead of SDL surfaces.
static int Contact(entite a, entite b) {
  if (a.life <= 0 || b.life <= 0)
    return 0;
  return a.x + a.w > b.x && b.x + b.w > a.x && a.y + a.h > b.y &&
         b.y + b.h > a.y;
}
static int hit(entite *a, entite *b) {
  if (!Contact(*a, *b))
    return 0;
  a->life--;
  b->life--;
  return 1;
}
#include "Casino.h"

static void formation(void) {
  peck = 1;
  splat = 0;
  remaining = 10 * (wave + 2);
  for (int j = 0; j < 5; j++)
    for (int i = 0; i < 10; i++)
      aliens[10 * j + i] =
          (entite){80 + i * 50, 76 + j * 40, 26, 18,
                   j >= wave + 2 ? 0 : 1 + (wave == 3 && j == 0)};
  for (int i = 0; i < 4; i++)
    shields[i] = (entite){56 + i * 160, 365, 48, 22, 5};
  for (int i = 0; i < 20; i++)
    bombs[i].life = 0;
  for (int i = 0; i < MAX_SHOTS; i++)
    shots[i].life = 0;
  tick = reload = pulse = immune = flash = 0;
  dir = 1;
  ship.x = 304;
}
static void key(int k) {
  if (k >= 'A' && k <= 'Z')
    k += 32;
  if (mode == SLOTS) {
    slotKey(k);
    return;
  }
  if ((k == 'v' || k == 'g') && (mode == MENU || mode == WON || mode == LOST)) {
    key(13);
  }
  if (k == 'g' && mode == PLAY) {
    mode = SLOTS;
    return;
  }
  if (k == 'v' && mode == PLAY) {
    pigeon = !pigeon;
    return;
  }
  if (k == 'r' || (k == 13 && (mode == MENU || mode == WON || mode == LOST))) {
    ship = (entite){304, 422, 32, 20, 5};
    resetSlots();
    seed = 71;
    score = automatic = 0;
    wave = 1;
    formation();
    mode = PLAY;
    return;
  }
  if (k == 'p' && (mode == PLAY || mode == PAUSED)) {
    mode = mode == PLAY ? PAUSED : PLAY;
    return;
  }
  if (mode != PLAY)
    return;
  if (k == 'a' && ship.x > 8)
    ship.x -= 8;
  if (k == 'd' && ship.x < W - 40)
    ship.x += 8;
  if (k == 'f')
    automatic = !automatic;
  if (k == 'x' && !pulse) {
    for (int i = 0; i < 20; i++)
      bombs[i].life = 0;
    pulse = 300;
    flash = 6;
  }
  if (k == ' ' && !reload) {
    shoot(ship.x + 16, pigeon);
    if (pigeon && flock) {
      shoot(buddyX(-1), 1);
      shoot(buddyX(1), 1);
    }
    reload = pigeon && burst ? 2 : 7;
  }
}
static void step(void) {
  cabinetClock++;
  if (mode == SLOTS) {
    slotStep();
    return;
  }
  if (mode != PLAY)
    return;
  tick++;
  if (splat)
    splat--;
  if (burst && pigeon)
    burst--;
  if (reload)
    reload--;
  if (immune)
    immune--;
  if (pulse)
    pulse--;
  if (flash)
    flash--;
  if (automatic || (pigeon && burst))
    key(' ');
  if (tick % (7 - wave) == 0) {
    int down = 0;
    for (int i = 0; i < 50; i++) {
      entite a = aliens[i];
      if (a.life && (a.x + dir * 4 < 10 || a.x + a.w + dir * 4 > W - 10))
        down = 12;
    }
    if (down)
      dir = -dir;
    for (int i = 0; i < 50; i++)
      if (aliens[i].life) {
        aliens[i].x += dir * 4;
        aliens[i].y += down;
        if (aliens[i].y + 18 >= 365) {
          mode = LOST;
          return;
        }
      }
  }
  if (tick % (34 - 6 * wave) == 0) {
    int n = randomNext() % 50;
    for (int j = 0; j < 50 && !aliens[n].life; j++)
      n = (n + 1) % 50;
    for (int j = 0; j < 20; j++)
      if (!bombs[j].life) {
        bombs[j] = (entite){aliens[n].x + 11, aliens[n].y + 18, 4, 9, 1};
        break;
      }
  }
  for (int i = 0; i < MAX_SHOTS; i++) {
    entite *s = &shots[i];
    if (!s->life)
      continue;
    s->y -= 9;
    if (s->y < 52)
      s->life = 0;
    for (int j = 0; j < 50; j++)
      if (hit(s, &aliens[j])) {
        addScore(10);
        if (s->w == 14) {
          splat = 10;
          splatX = s->x + 7;
          splatY = s->y;
        }
        if (!aliens[j].life)
          remaining--;
        break;
      }
  }
  if (!remaining) {
    if (wave == 3)
      mode = WON;
    else {
      wave++;
      formation();
    }
    return;
  }
  for (int i = 0; i < 20; i++) {
    entite *b = &bombs[i];
    if (!b->life)
      continue;
    b->y += 3 + wave;
    if (b->y >= 450)
      b->life = 0;
    for (int j = 0; j < 4; j++)
      hit(b, &shields[j]);
    if (!immune && hit(b, &ship)) {
      immune = 45;
      if (!ship.life) {
        mode = LOST;
        return;
      }
    }
  }
}
