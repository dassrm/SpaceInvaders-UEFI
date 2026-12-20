// In-game points only. Combat and the enemy RNG are frozen during spins.
enum { SEVEN, LOAF, BIRD, POO, SYMBOLS };
enum { READY, MISS, PAIR, TRIPLE, BROKE };
enum { SPIN_END = 60, PRICE = 10, BURST_TIME = 360 };
static int beak, oddReel;
static int pigeon, flock, burst, splat, splatX, splatY;
static int reel[3], freeSpins, peck, rolling, result, lastWin, joke, party;
static unsigned cabinetClock, slotSeed = 98765;

static int symbol(void) {
  slotSeed = slotSeed * 1664525u + 1013904223u;
  return slotSeed >> 30;
}

static void addScore(int value) {
  score += value;
  if (score > 99999)
    score = 99999;
}

static void resetSlots(void) {
  beak = 0;
  freeSpins = 3;
  peck = 1;
  flock = burst = splat = rolling = party = pigeon = 0;
  result = READY;
  reel[0] = BIRD;
  reel[1] = SEVEN;
  reel[2] = LOAF;
}
static void payout(void) {
  int pair = reel[0] == reel[1] || reel[1] == reel[2] || reel[0] == reel[2];
  lastWin = 0;
  if (reel[0] == reel[1] && reel[1] == reel[2]) {
    result = TRIPLE;
    party = 90;
    switch (reel[0]) {
    case SEVEN:
      lastWin = 777;
      break;
    case LOAF:
      if (ship.life < 9)
        ship.life++;
      else
        lastWin = 100;
      break;
    case BIRD:
      if (flock)
        lastWin = 100;
      pigeon = flock = 1;
      break;
    case POO:
      pigeon = 1;
      burst = BURST_TIME;
      break;
    }
  } else if (pair) {
    result = PAIR;
    party = 24;
    lastWin = 20;
  } else {
    result = MISS;
    joke = symbol();
  }
  addScore(lastWin);
}
static void slotKey(int k) {
  if (rolling)
    return;
  if (k == 'g' || k == 'v') {
    if (k == 'v')
      pigeon = 1;
    beak = 0;
    mode = PLAY;
    return;
  }
  // Once per wave the bird can "fix" the odd reel of a pair.
  if (k == 'x' && peck && result == PAIR) {
    peck = 0;
    int match = reel[0] == reel[1] || reel[0] == reel[2] ? reel[0] : reel[1];
    oddReel = reel[0] != match ? 0 : reel[1] != match ? 1 : 2;
    beak = 20;
    reel[0] = reel[1] = reel[2] = match;
    payout();
    return;
  }
  if (k != ' ' && k != 13)
    return;
  if (freeSpins)
    freeSpins--;
  else if (score >= PRICE)
    score -= PRICE;
  else {
    result = BROKE;
    return;
  }
  slotSeed ^= cabinetClock * 2654435761u;
  for (int i = 0; i < 3; i++)
    reel[i] = symbol();
  beak = 0;
  party = 0;
  rolling = 1;
}
static void slotStep(void) {
  if (beak)
    beak--;
  if (party)
    party--;
  if (rolling && ++rolling >= SPIN_END) {
    rolling = 0;
    payout();
  }
}
static void shoot(int center, int dropping) {
  for (int i = 0; i < MAX_SHOTS; i++)
    if (!shots[i].life) {
      shots[i] = dropping ? (entite){center - 7, 389, 14, 12, 1}
                          : (entite){center - 2, 412, 4, 10, 1};
      return;
    }
}
static int buddyX(int side) {
  // Keep both partners on the screen, including in the corners.
  int center = ship.x + 16;
  if (side < 0)
    return center >= 66 ? center - 50 : center + 100;
  return center <= W - 66 ? center + 50 : center - 100;
}
