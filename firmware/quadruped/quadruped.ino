/*
 * 4 Legged Spider (with a face)
 * 8 MG90S servos, ESP32, OLED face, PS5 DualSense controller.
 *
 * Base design: "Quad Robotic Spider Robot 8-DOF", public domain.
 * This firmware, the screen face and the cover changes are ours.
 *
 * Board: ESP32 + Bluepad32 (Arduino board package "bluepad32")
 * Libraries: Bluepad32, ESP32Servo, Adafruit SSD1306, Adafruit GFX
 *
 * Left stick up/down = walk forward/back
 * Left stick left/right = turn
 * Stick centred = stand still
 *
 * Leg order: 0 = front left, 1 = front right,
 *            2 = rear left,  3 = rear right
 */

#include <Bluepad32.h>
#include <ESP32Servo.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ---------------------------------------------------------------- hardware

const int PIN_HIP[4]  = {13, 14, 26, 33};
const int PIN_KNEE[4] = {12, 27, 25, 32};

// left and right servos turn the other way, so mirror them
const int HIP_DIR[4]  = {1, -1, 1, -1};
const int KNEE_DIR[4] = {1, -1, 1, -1};

// trim: move one servo after the first test run
int HIP_TRIM[4]  = {0, 0, 0, 0};
int KNEE_TRIM[4] = {0, 0, 0, 0};

const int ANGLE_MIN = 15;
const int ANGLE_MAX = 165;

const int SWING_MS = 90;   // one move of a lifted leg
const int PUSH_MS  = 130;  // one move on the ground
const int LIFT     = 22;   // knee offset when the leg is up
const int REACH    = 12;   // hip offset front and back

const int DEADZONE = 70;   // stick centre dead zone
const int STEP_GAP = 380;  // ms between two gait steps

Servo hip[4];
Servo knee[4];

// ---------------------------------------------------------------- display

#define OLED_W 128
#define OLED_H 64
Adafruit_SSD1306 oled(OLED_W, OLED_H, &Wire, -1);

// ---------------------------------------------------------------- pad

ControllerPtr pad = nullptr;

void onPadConnected(ControllerPtr c) {
  pad = c;
  Serial.print("baglandi: ");
  Serial.println(c->getModelName().c_str());
}

void onPadDisconnected(ControllerPtr c) {
  if (pad == c) pad = nullptr;
  Serial.println("baglanti koptu");
}

// ---------------------------------------------------------------- servos

void setLeg(int i, int hipOffset, int kneeOffset) {
  int h = 90 + HIP_DIR[i] * hipOffset + HIP_TRIM[i];
  int k = 90 + KNEE_DIR[i] * kneeOffset + KNEE_TRIM[i];
  hip[i].write(constrain(h, ANGLE_MIN, ANGLE_MAX));
  knee[i].write(constrain(k, ANGLE_MIN, ANGLE_MAX));
}

void standPose() {
  for (int i = 0; i < 4; i++) setLeg(i, 0, 0);
}

// ---------------------------------------------------------------- gait

// Diagonal crawl: one leg swings, then it pulls the body.
const int ORDER[4] = {0, 3, 1, 2};

void stepForward() {
  for (int n = 0; n < 4; n++) {
    int i = ORDER[n];
    setLeg(i, REACH, -LIFT);  delay(SWING_MS);
    setLeg(i, REACH, 0);      delay(SWING_MS);
    setLeg(i, -REACH, 0);     delay(PUSH_MS);
    setLeg(i, 0, 0);          delay(SWING_MS);
  }
}

void stepBack() {
  for (int n = 0; n < 4; n++) {
    int i = ORDER[n];
    setLeg(i, -REACH, -LIFT); delay(SWING_MS);
    setLeg(i, -REACH, 0);     delay(SWING_MS);
    setLeg(i, REACH, 0);      delay(PUSH_MS);
    setLeg(i, 0, 0);          delay(SWING_MS);
  }
}

// Left turn: front legs reach left, rear legs reach right.
void stepTurn(int dir) {
  for (int n = 0; n < 4; n++) {
    int i = ORDER[n];
    int a = (i < 2 ? REACH : -REACH) * dir;
    setLeg(i, a, -LIFT);  delay(SWING_MS);
    setLeg(i, a, 0);      delay(SWING_MS);
    setLeg(i, -a, 0);     delay(PUSH_MS);
    setLeg(i, 0, 0);      delay(SWING_MS);
  }
}

// ---------------------------------------------------------------- face

bool blinking = false;
unsigned long blinkAt = 0;
unsigned long frameAt = 0;
int look = 0;      // -1 left, 0 centre, 1 right
bool moving = false;

void drawFace() {
  oled.clearDisplay();

  int eyeW = 22;
  int eyeH = blinking ? 4 : 26;
  int gap = 16;
  int x1 = OLED_W / 2 - gap / 2 - eyeW + look * 5;
  int x2 = OLED_W / 2 + gap / 2 + look * 5;
  int y = 12;

  oled.fillRoundRect(x1, y + (26 - eyeH) / 2, eyeW, eyeH, 6, SSD1306_WHITE);
  oled.fillRoundRect(x2, y + (26 - eyeH) / 2, eyeW, eyeH, 6, SSD1306_WHITE);

  oled.setTextSize(1);
  oled.setTextColor(SSD1306_WHITE);
  oled.setCursor(4, 54);
  oled.print(moving ? "walk" : "idle");
  oled.setCursor(84, 54);
  oled.print(pad ? "pad" : "no pad");

  oled.display();
}

// ---------------------------------------------------------------- setup

void setup() {
  Serial.begin(115200);

  for (int i = 0; i < 4; i++) {
    hip[i].setPeriodHertz(50);
    hip[i].attach(PIN_HIP[i], 500, 2400);
    knee[i].setPeriodHertz(50);
    knee[i].attach(PIN_KNEE[i], 500, 2400);
  }
  standPose();

  Wire.begin(21, 22);
  oled.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  oled.clearDisplay();
  oled.display();

  BP32.setup(&onPadConnected, &onPadDisconnected);
  BP32.enableNewBluetoothConnections(true);
  BP32.forgetBluetoothKeys();

  drawFace();
}

// ---------------------------------------------------------------- loop

unsigned long lastStep = 0;

void loop() {
  BP32.update();

  int y = 0, x = 0;
  if (pad && pad->isConnected() && pad->hasData()) {
    y = pad->axisY();   // up = negative
    x = pad->axisX();   // right = positive
  }

  bool forward = y < -DEADZONE;
  bool back    = y > DEADZONE;
  bool left    = x < -DEADZONE;
  bool right   = x > DEADZONE;

  moving = forward || back || left || right;
  if (left) look = -1;
  else if (right) look = 1;
  else if (forward || back) look = 0;

  if (moving && millis() - lastStep > STEP_GAP) {
    lastStep = millis();
    if (forward)      stepForward();
    else if (back)    stepBack();
    else if (left)    stepTurn(1);
    else if (right)   stepTurn(-1);
    drawFace();
  }

  if (!moving) look = 0;

  // blink and redraw
  if (millis() - blinkAt > 2600) {
    blinkAt = millis();
    blinking = true;
    drawFace();
    delay(110);
    blinking = false;
    drawFace();
  }
  if (millis() - frameAt > 220) {
    frameAt = millis();
    drawFace();
  }
}
