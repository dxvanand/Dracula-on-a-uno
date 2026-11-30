/*
 * Dracula Lyrics OLED Display (Arduino Uno + SSD1306) - SYNTHWAVE & AUDIO VISUALIZER THEME
 * Converted for ATmega328P / Arduino Uno using PROGMEM.
 */

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <avr/pgmspace.h>
#include <math.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define MAX_WORD_LEN 16

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// --- Background System Variables ---
// 1. Tunnel
#define NUM_CIRCLES 7
float circleRadii[NUM_CIRCLES];

// 2. Audio Visualizer EQ
#define NUM_BARS 16
uint8_t barHeights[NUM_BARS];
uint8_t targetHeights[NUM_BARS];

// 3. Shockwave
struct Shockwave {
  float radius;
  bool active;
} wave;

int lastLyricIdx = -1; // To detect when a NEW lyric appears

// --- Lyric Effects Enum ---
enum Effect : uint8_t {
  EFFECT_NONE = 0,
  EFFECT_POP,     // Briefly enlarges word
  EFFECT_SHAKE,   // Earthquake shake effect
  EFFECT_INVERT,  // Inverts the whole screen for impact
  EFFECT_GLITCH,  // Adds random lines and jitters
  EFFECT_ZOOM_IN  // Starts small and zooms to large
};

// --- PROGMEM Lyric Data Structure ---
struct Lyric {
  uint16_t delayBeforeMs;
  uint16_t durationMs;
  PGM_P word;
  Effect effect;
  uint8_t size;
};

// =========================================================================
// INDIVIDUAL LYRIC STRINGS IN PROGMEM
// =========================================================================
const char w_00[] PROGMEM = "The";
const char w_01[] PROGMEM = "morning";
const char w_02[] PROGMEM = "light";
const char w_03[] PROGMEM = "is";
const char w_04[] PROGMEM = "turning";
const char w_05[] PROGMEM = "BLUE";

const char w_06[] PROGMEM = "the";
const char w_07[] PROGMEM = "feeling";
const char w_08[] PROGMEM = "is";
const char w_09[] PROGMEM = "BIZARRE";

const char w_10[] PROGMEM = "The";
const char w_11[] PROGMEM = "night";
const char w_12[] PROGMEM = "is";
const char w_13[] PROGMEM = "almost";
const char w_14[] PROGMEM = "over,";

const char w_15[] PROGMEM = "I";
const char w_16[] PROGMEM = "still";
const char w_17[] PROGMEM = "don't";
const char w_18[] PROGMEM = "know";
const char w_19[] PROGMEM = "where";
const char w_20[] PROGMEM = "you";
const char w_21[] PROGMEM = "ARE";

const char w_22[] PROGMEM = "The";
const char w_23[] PROGMEM = "shadows,";
const char w_24[] PROGMEM = "yeah,";
const char w_25[] PROGMEM = "they";
const char w_26[] PROGMEM = "keep";
const char w_27[] PROGMEM = "me";
const char w_28[] PROGMEM = "pretty";
const char w_29[] PROGMEM = "like";
const char w_30[] PROGMEM = "a";
const char w_31[] PROGMEM = "movie";
const char w_32[] PROGMEM = "STAR";

const char w_33[] PROGMEM = "Daylight";
const char w_34[] PROGMEM = "makes";
const char w_35[] PROGMEM = "me";
const char w_36[] PROGMEM = "feel";
const char w_37[] PROGMEM = "like";

const char w_38[] PROGMEM = "DRACULA";

// =========================================================================
// THE LYRICS TIMELINE IN PROGMEM
// =========================================================================
const Lyric lyrics[] PROGMEM = {
  // Phrase 1
  {   0,  300, w_00, EFFECT_NONE,    2 },
  {   0,  300, w_01, EFFECT_POP,     2 },
  {   0,  300, w_02, EFFECT_NONE,    2 },
  {   0,  300, w_03, EFFECT_NONE,    2 },
  {   0,  300, w_04, EFFECT_NONE,    2 },
  { 100,  500, w_05, EFFECT_INVERT,  3 },

  // Phrase 2
  {   0,  300, w_06, EFFECT_NONE,    2 },
  {   0,  300, w_07, EFFECT_POP,     2 },
  {   0,  300, w_08, EFFECT_NONE,    2 },
  {   0,  800, w_09, EFFECT_GLITCH,  2 },

  // Phrase 3
  { 200,  300, w_10, EFFECT_NONE,    2 },
  {   0,  300, w_11, EFFECT_POP,     2 },
  {   0,  300, w_12, EFFECT_NONE,    2 },
  {   0,  300, w_13, EFFECT_NONE,    2 },
  {   0,  500, w_14, EFFECT_NONE,    2 },

  // Phrase 4
  { 200,  300, w_15, EFFECT_NONE,    2 },
  {   0,  300, w_16, EFFECT_POP,     2 },
  {   0,  300, w_17, EFFECT_NONE,    2 },
  {   0,  300, w_18, EFFECT_NONE,    2 },
  {   0,  200, w_19, EFFECT_NONE,    2 },
  {   0,  200, w_20, EFFECT_NONE,    2 },
  {   0,  600, w_21, EFFECT_SHAKE,   3 },

  // Phrase 5
  { 200,  300, w_22, EFFECT_NONE,    2 },
  {   0,  400, w_23, EFFECT_SHAKE,   2 },
  {   0,  300, w_24, EFFECT_NONE,    2 },
  {   0,  300, w_25, EFFECT_NONE,    2 },
  {   0,  300, w_26, EFFECT_NONE,    2 },
  {   0,  300, w_27, EFFECT_NONE,    2 },
  {   0,  300, w_28, EFFECT_POP,     2 },
  {   0,  300, w_29, EFFECT_NONE,    2 },
  {   0,  300, w_30, EFFECT_NONE,    2 },
  {   0,  300, w_31, EFFECT_NONE,    2 },
  {   0,  800, w_32, EFFECT_INVERT,  3 },

  // Phrase 6
  { 300,  500, w_33, EFFECT_POP,     2 },
  {   0,  300, w_34, EFFECT_NONE,    2 },
  {   0,  300, w_35, EFFECT_NONE,    2 },
  {   0,  300, w_36, EFFECT_NONE,    2 },
  {   0,  200, w_37, EFFECT_NONE,    2 },

  // THE DROP
  { 100, 2500, w_38, EFFECT_ZOOM_IN, 3 }
};

const int numLyrics = sizeof(lyrics) / sizeof(Lyric);

unsigned long startTime = 0;
unsigned long totalLoopTime = 0;
bool isPlaying = true;

// Helper to compute start time of lyric `targetIdx` from PROGMEM without extra SRAM array
unsigned long getLyricStartTime(int targetIdx) {
  unsigned long runningTime = 0;
  for (int i = 0; i <= targetIdx; i++) {
    uint16_t dly = pgm_read_word(&lyrics[i].delayBeforeMs);
    uint16_t dur = pgm_read_word(&lyrics[i].durationMs);
    runningTime += dly;
    if (i == targetIdx) {
      return runningTime;
    }
    runningTime += dur;
  }
  return runningTime;
}

unsigned long computeTotalLoopTime() {
  unsigned long runningTime = 0;
  for (int i = 0; i < numLyrics; i++) {
    runningTime += pgm_read_word(&lyrics[i].delayBeforeMs);
    runningTime += pgm_read_word(&lyrics[i].durationMs);
  }
  return runningTime + 3000UL;
}

void setup() {
  Serial.begin(115200);
  Wire.begin();
  Wire.setClock(400000); // Faster I2C (400kHz) helps keep animation smooth on Uno

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    for (;;);
  }

  display.clearDisplay();
  display.setTextColor(WHITE);
  display.setTextWrap(false);

  // Init Tunnel
  for (int i = 0; i < NUM_CIRCLES; i++) {
    circleRadii[i] = i * (100.0 / NUM_CIRCLES);
  }

  // Init EQ
  for (int i = 0; i < NUM_BARS; i++) {
    barHeights[i] = 0;
    targetHeights[i] = 0;
  }
  wave.active = false;

  totalLoopTime = computeTotalLoopTime();
  startTime = millis();
}

void loop() {
  if (!isPlaying) return;

  unsigned long now = millis() - startTime;
  if (now > totalLoopTime) {
    startTime = millis();
    now = 0;
    lastLyricIdx = -1;
  }

  display.clearDisplay();

  int currentLyricIdx = -1;
  unsigned long currentStart = 0;
  uint16_t currentDuration = 0;
  Effect currentEffect = EFFECT_NONE;
  uint8_t baseSize = 2;
  PGM_P currentWordPtr = nullptr;

  unsigned long cursorTime = 0;
  for (int i = 0; i < numLyrics; i++) {
    uint16_t dly = pgm_read_word(&lyrics[i].delayBeforeMs);
    uint16_t dur = pgm_read_word(&lyrics[i].durationMs);
    unsigned long sTime = cursorTime + dly;
    unsigned long eTime = sTime + dur;

    if (now >= sTime && now <= eTime) {
      currentLyricIdx = i;
      currentStart = sTime;
      currentDuration = dur;
      currentEffect = (Effect)pgm_read_byte(&lyrics[i].effect);
      baseSize = pgm_read_byte(&lyrics[i].size);
      currentWordPtr = (PGM_P)pgm_read_ptr(&lyrics[i].word);
      break;
    }
    cursorTime = eTime;
  }

  bool lyricActive = (currentLyricIdx != -1);
  float progress = 0.0;
  bool invertScreen = false;

  if (lyricActive) {
    float elapsedLyric = (float)(now - currentStart);
    progress = elapsedLyric / (float)currentDuration;

    // Trigger shockwave on a new impactful word
    if (currentLyricIdx != lastLyricIdx) {
      if (currentEffect == EFFECT_POP ||
          currentEffect == EFFECT_INVERT ||
          currentEffect == EFFECT_ZOOM_IN ||
          currentEffect == EFFECT_SHAKE) {
        wave.active = true;
        wave.radius = 5.0;
      }
      lastLyricIdx = currentLyricIdx;
    }
  } else {
    lastLyricIdx = -1;
  }

  // 1. DRAW BACKGROUND TUNNEL, SHOCKWAVE & EQ FIRST
  drawTunnel(currentEffect, lyricActive);
  drawShockwave();
  drawEQ(currentEffect, lyricActive);

  // 2. DRAW LYRICS ON TOP
  if (lyricActive && currentWordPtr != nullptr) {
    char wordBuf[MAX_WORD_LEN];
    strncpy_P(wordBuf, currentWordPtr, MAX_WORD_LEN - 1);
    wordBuf[MAX_WORD_LEN - 1] = '\0';

    int textSize = baseSize;
    int offsetX = 0;
    int offsetY = 0;

    if (currentEffect == EFFECT_POP) {
      if (progress < 0.15) textSize = baseSize + 1;
    } else if (currentEffect == EFFECT_SHAKE) {
      offsetX = random(-3, 4);
      offsetY = random(-3, 4);
    } else if (currentEffect == EFFECT_INVERT) {
      invertScreen = true;
      if (random(10) > 5) {
        offsetX = random(-2, 3);
        offsetY = random(-2, 3);
      }
    } else if (currentEffect == EFFECT_GLITCH) {
      if (random(10) > 6) {
        offsetX = random(-6, 6);
        display.fillRect(0, random(SCREEN_HEIGHT), SCREEN_WIDTH, random(2, 8), WHITE);
      }
      if (random(10) > 8) invertScreen = true;
    } else if (currentEffect == EFFECT_ZOOM_IN) {
      if (progress < 0.05) textSize = baseSize > 1 ? baseSize - 1 : 1;
      else if (progress < 0.1) textSize = baseSize;
      else textSize = baseSize + 1;

      if (progress > 0.4) {
        offsetX = random(-4, 5);
        offsetY = random(-4, 5);
      }
      if (progress > 0.3 && random(10) > 7) invertScreen = true;
    }

    display.setTextSize(textSize);
    int16_t x1, y1;
    uint16_t w, h;
    display.getTextBounds(wordBuf, 0, 0, &x1, &y1, &w, &h);

    if (w > SCREEN_WIDTH) {
      textSize = 2;
      display.setTextSize(textSize);
      display.getTextBounds(wordBuf, 0, 0, &x1, &y1, &w, &h);
    }

    int drawX = (SCREEN_WIDTH - w) / 2 + offsetX;
    int drawY = (SCREEN_HEIGHT - h) / 2 + offsetY - 5;

    display.fillRoundRect(drawX - 4, drawY - 4, w + 8, h + 8, 3, BLACK);
    display.drawRoundRect(drawX - 4, drawY - 4, w + 8, h + 8, 3, WHITE);

    if (currentEffect == EFFECT_GLITCH && random(10) > 8) {
      display.setTextColor(BLACK, WHITE);
      display.fillRoundRect(drawX - 2, drawY - 2, w + 4, h + 4, 3, WHITE);
    } else {
      display.setTextColor(WHITE);
    }

    display.setCursor(drawX, drawY);
    display.print(wordBuf);
  }

  display.invertDisplay(invertScreen);
  display.display();
}

// ----------------------------------------------------
// Abstract Theme Functions
// ----------------------------------------------------

void drawTunnel(Effect currentEffect, bool lyricActive) {
  float speed = 1.0;
  if (currentEffect == EFFECT_ZOOM_IN) speed = 8.0;
  else if (currentEffect == EFFECT_SHAKE || currentEffect == EFFECT_GLITCH) speed = 4.0;
  else if (!lyricActive) speed = 0.5;

  int centerX = SCREEN_WIDTH / 2;
  int centerY = SCREEN_HEIGHT / 2;

  if (currentEffect == EFFECT_SHAKE || currentEffect == EFFECT_ZOOM_IN) {
    centerX += random(-3, 4);
    centerY += random(-3, 4);
  }

  for (float angle = 0; angle < 2 * PI; angle += PI / 4) {
    int x1 = centerX + cos(angle) * 5;
    int y1 = centerY + sin(angle) * 5;
    int x2 = centerX + cos(angle) * 120;
    int y2 = centerY + sin(angle) * 120;
    display.drawLine(x1, y1, x2, y2, WHITE);
  }

  for (int i = 0; i < NUM_CIRCLES; i++) {
    circleRadii[i] += speed;
    if (circleRadii[i] > 120) circleRadii[i] = 1;

    if (circleRadii[i] > 2) {
      display.drawCircle(centerX, centerY, circleRadii[i], WHITE);
    }
  }
}

void drawEQ(Effect currentEffect, bool lyricActive) {
  int barWidth = SCREEN_WIDTH / NUM_BARS;

  for (int i = 0; i < NUM_BARS; i++) {
    if (random(10) > 4) {
      if (lyricActive) {
        if (currentEffect == EFFECT_ZOOM_IN) {
          targetHeights[i] = random(15, 35);
        } else if (currentEffect == EFFECT_SHAKE) {
          targetHeights[i] = random(10, 25);
        } else {
          targetHeights[i] = random(5, 15);
        }
      } else {
        targetHeights[i] = random(1, 6);
      }
    }

    if (barHeights[i] < targetHeights[i]) barHeights[i] += 4;
    else if (barHeights[i] > targetHeights[i]) barHeights[i] -= 3;

    if (barHeights[i] < 1) barHeights[i] = 1;

    display.fillRect(i * barWidth + 1, SCREEN_HEIGHT - barHeights[i], barWidth - 1, barHeights[i], WHITE);
  }
}

void drawShockwave() {
  if (wave.active) {
    display.drawCircle(SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2, wave.radius, WHITE);
    display.drawCircle(SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2, wave.radius - 1, WHITE);

    wave.radius += 8.0;
    if (wave.radius > 140) wave.active = false;
  }
}
