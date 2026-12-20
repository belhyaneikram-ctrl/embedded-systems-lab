// Arduino LCD Runner — original joystick-controlled platform game
// Hardware: Arduino Uno, 16x2 I2C LCD (0x27), joystick Y -> A1, SW -> D2.
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
const int JOY_Y = A1, JOY_SW = 2;
const unsigned long STEP_MS = 170;
const int PLAYER_X = 2;
byte hero[8] = {0x0E,0x0E,0x04,0x1F,0x0E,0x04,0x0A,0x11};
byte block[8] = {0x1F,0x11,0x1F,0x11,0x1F,0x11,0x1F,0x00};
enum GameState { READY, PLAYING, GAME_OVER };
GameState state = READY;
int obstacle = 15, jumpTicks = 0;
unsigned long score = 0, lastStep = 0, lastDebounce = 0;
int lastRaw = HIGH, stableButton = HIGH;
bool jumpRequested = false, stickLatched = false;

void showMessage(const char *top, const char *bottom) {
  lcd.clear(); lcd.setCursor(0, 0); lcd.print(top);
  lcd.setCursor(0, 1); lcd.print(bottom);
}
void startGame() {
  obstacle = 15; jumpTicks = 0; score = 0; jumpRequested = false;
  state = PLAYING; lastStep = millis(); lcd.clear();
}
void drawFrame() {
  for (int row = 0; row < 2; row++) {
    lcd.setCursor(0, row);
    for (int x = 0; x < 16; x++) {
      if (x == PLAYER_X && row == (jumpTicks > 0 ? 0 : 1)) lcd.write((uint8_t)0);
      else if (row == 1 && x == obstacle) lcd.write((uint8_t)1);
      else lcd.print(' ');
    }
  }
}
void setup() {
  pinMode(JOY_SW, INPUT_PULLUP);
  lcd.init(); lcd.backlight(); lcd.createChar(0, hero); lcd.createChar(1, block);
  showMessage("LCD RUNNER", "Press to start");
}
void loop() {
  unsigned long now = millis();
  int raw = digitalRead(JOY_SW);
  if (raw != lastRaw) { lastDebounce = now; lastRaw = raw; }
  if (now - lastDebounce >= 35 && raw != stableButton) {
    stableButton = raw;
    if (stableButton == LOW) {
      if (state != PLAYING) startGame();
      else jumpRequested = true;
    }
  }
  int y = analogRead(JOY_Y);
  if (y < 300 && !stickLatched) {
    stickLatched = true;
    if (state == PLAYING) jumpRequested = true;
  } else if (y > 430) stickLatched = false;
  if (state != PLAYING || now - lastStep < STEP_MS) return;
  lastStep = now;
  if (jumpRequested && jumpTicks == 0) jumpTicks = 3;
  jumpRequested = false;
  obstacle--;
  if (obstacle == PLAYER_X - 1) score++;
  if (obstacle < 0) obstacle = 15;
  if (obstacle == PLAYER_X && jumpTicks == 0) {
    state = GAME_OVER; lcd.clear();
    lcd.setCursor(0, 0); lcd.print("Score: "); lcd.print(score);
    lcd.setCursor(0, 1); lcd.print("Press to retry");
    return;
  }
  drawFrame();
  if (jumpTicks > 0) jumpTicks--;
}
