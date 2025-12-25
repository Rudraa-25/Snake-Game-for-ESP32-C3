#include <U8g2lib.h>
#include <Wire.h>

/* ================= OLED ================= */
U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);

/* ================= ADC BUTTON ================= */
#define BTN_ADC 0

enum Button { NONE, LEFT, UP, DOWN, RIGHT, RESET };

Button readButton() {
  int v = analogRead(BTN_ADC);
  if (v <= 200) return LEFT;
  if (v >= 600  && v <= 800)  return UP;
  if (v >= 1300 && v <= 1600) return DOWN;
  if (v >= 2000 && v <= 2400) return RIGHT;
  if (v >= 3200 && v <= 3500) return RESET;
  return NONE;
}

/* ================= SYSTEM ================= */
enum State { MENU, SNAKE, PONG, DODGE, RUNNER, BREAKOUT, REACT };
State state = MENU;
int menuIndex = 0;

#define CELL 4
#define OFFSET 2
#define PW (128 - 4)
#define PH (64 - 4)

/* =================== SNAKE =================== */
int sx[64], sy[64], slen, sdx, sdy, fx, fy;
bool sOver;

void snakeReset() {
  slen = 5; sdx = 1; sdy = 0; sOver = false;
  for (int i = 0; i < slen; i++) {
    sx[i] = 10 - i; sy[i] = 8;
  }
  fx = random(PW / CELL); fy = random(PH / CELL);
}

void snakeUpdate() {
  Button b = readButton();
  if (b == UP && sdy == 0) { sdx = 0; sdy = -1; }
  if (b == DOWN && sdy == 0) { sdx = 0; sdy = 1; }
  if (b == LEFT && sdx == 0) { sdx = -1; sdy = 0; }
  if (b == RIGHT && sdx == 0) { sdx = 1; sdy = 0; }

  for (int i = slen - 1; i > 0; i--) {
    sx[i] = sx[i - 1];
    sy[i] = sy[i - 1];
  }

  sx[0] += sdx; sy[0] += sdy;

  if (sx[0] < 0 || sy[0] < 0 ||
      sx[0] >= PW / CELL || sy[0] >= PH / CELL) sOver = true;

  if (sx[0] == fx && sy[0] == fy) {
    slen++; fx = random(PW / CELL); fy = random(PH / CELL);
  }
}

void snakeDraw() {
  u8g2.drawFrame(OFFSET, OFFSET, PW, PH);
  for (int i = 0; i < slen; i++)
    u8g2.drawFrame(OFFSET + sx[i] * CELL, OFFSET + sy[i] * CELL, CELL, CELL);
  u8g2.drawBox(OFFSET + fx * CELL, OFFSET + fy * CELL, CELL, CELL);
}

/* =================== PONG (FAST) =================== */
int px, bx, by, bvx, bvy;

void pongReset() {
  px = 50; bx = 64; by = 20; bvx = 2; bvy = 2;
}

void pongUpdate() {
  Button b = readButton();
  if (b == LEFT)  px -= 5;
  if (b == RIGHT) px += 5;

  bx += bvx; by += bvy;

  if (bx < 4 || bx > 120) bvx *= -1;
  if (by < 4) bvy *= -1;

  if (by > 54) {
    if (bx > px && bx < px + 28) bvy *= -1;
    else state = MENU;
  }
}

void pongDraw() {
  u8g2.drawFrame(OFFSET, OFFSET, PW, PH);
  u8g2.drawBox(px, 56, 28, 3);
  u8g2.drawBox(bx, by, 3, 3);
}

/* =================== DODGE =================== */
int dxp, dblockY;

void dodgeReset() {
  dxp = 60; dblockY = 0;
}

void dodgeUpdate() {
  Button b = readButton();
  if (b == LEFT) dxp -= 4;
  if (b == RIGHT) dxp += 4;
  dblockY += 4;
  if (dblockY > 64) dblockY = 0;
  if (dblockY > 50 && abs(dxp - 64) < 8) state = MENU;
}

void dodgeDraw() {
  u8g2.drawBox(dxp, 56, 10, 3);
  u8g2.drawBox(64, dblockY, 6, 6);
}

/* =================== MENU =================== */
const char* games[] = {
  "SNAKE", "PONG", "DODGE", "RUNNER", "BREAKOUT", "REACTION"
};

void menuDraw() {
  u8g2.setFont(u8g2_font_5x7_mf);
  u8g2.drawStr(34, 12, "MINI GAMES");
  for (int i = 0; i < 6; i++) {
    u8g2.drawStr(20, 26 + i * 6,
      menuIndex == i ? "> " : "  ");
    u8g2.drawStr(32, 26 + i * 6, games[i]);
  }
}

void menuUpdate() {
  Button b = readButton();
  if (b == UP && menuIndex > 0) menuIndex--;
  if (b == DOWN && menuIndex < 5) menuIndex++;
  if (b == RIGHT) {
    if (menuIndex == 0) snakeReset(), state = SNAKE;
    if (menuIndex == 1) pongReset(), state = PONG;
    if (menuIndex == 2) dodgeReset(), state = DODGE;
  }
}

/* =================== SETUP & LOOP =================== */
void bootAnimation() {
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_5x7_mf);

  /* ---------- PHASE 1: CENTER DOT PULSE ---------- */
  for (int i = 2; i <= 12; i += 2) {
    u8g2.clearBuffer();
    u8g2.drawDisc(64, 32, i);
    u8g2.sendBuffer();
    delay(60);
  }
  for (int i = 12; i >= 2; i -= 2) {
    u8g2.clearBuffer();
    u8g2.drawDisc(64, 32, i);
    u8g2.sendBuffer();
    delay(60);
  }

  /* ---------- PHASE 2: BORDER DRAW ---------- */
  for (int i = 0; i <= 60; i += 4) {
    u8g2.clearBuffer();
    u8g2.drawFrame(2, 2, i, 60);
    u8g2.sendBuffer();
    delay(25);
  }
  for (int i = 0; i <= 124; i += 4) {
    u8g2.clearBuffer();
    u8g2.drawFrame(2, 2, 124, i);
    u8g2.sendBuffer();
    delay(25);
  }

  /* ---------- PHASE 3: TITLE ---------- */
  u8g2.clearBuffer();
  u8g2.drawFrame(2, 2, 124, 60);
  u8g2.drawStr(36, 34, "MINI GAMES");
  u8g2.sendBuffer();
  delay(800);
}

void setup() {
  Wire.begin(8, 9);
  u8g2.begin();

  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);

  randomSeed(millis());

  bootAnimation();   // <-- ADD THIS LINE

  state = MENU;      // ensure clean entry
}


void loop() {
  if (readButton() == RESET) state = MENU;

  u8g2.clearBuffer();

  if (state == MENU) menuUpdate(), menuDraw();
  if (state == SNAKE) snakeUpdate(), snakeDraw();
  if (state == PONG) pongUpdate(), pongDraw();
  if (state == DODGE) dodgeUpdate(), dodgeDraw();

  u8g2.sendBuffer();
  delay(70); // GLOBAL SPEED (FASTER)
}
