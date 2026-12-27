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
const int REACH    = 20;   // hip offset front and back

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

// Crawl: two feet of one side step through the air, one after the other, while
// the body stands still. Then all four feet stay down and push the body
// together. The same for the other side. Three feet are always on the ground.

int hipNow[4] = {0, 0, 0, 0};   // hip offset of each leg now: + = ahead

// one foot goes through the air to a new place, the other three stand still
void swingLeg(int i, int to) {
  setLeg(i, hipNow[i], -LIFT);  delay(SWING_MS);
  setLeg(i, to, -LIFT);         delay(SWING_MS);
  setLeg(i, to, 0);             delay(SWING_MS);
  hipNow[i] = to;
}

// all four feet stay on the ground and move against the way of the body
void pushBody(const int way[4]) {
  const int n = PUSH_MS / 10;
  for (int k = 1; k <= n; k++) {
    for (int i = 0; i < 4; i++) setLeg(i, hipNow[i] - way[i] * REACH * k / n, 0);
    delay(10);
  }
  for (int i = 0; i < 4; i++) hipNow[i] -= way[i] * REACH;
}

// way: 1 = this leg walks forward, -1 = it walks back
void stepLegs(const int way[4]) {
  for (int side = 0; side < 2; side++) {       // 0 = left legs, 1 = right legs
    int front = side, rear = side + 2;
    int first = way[side] > 0 ? rear : front;  // the trailing foot steps first
    int second = way[side] > 0 ? front : rear;
    swingLeg(first, way[first] * REACH);
    swingLeg(second, way[second] * REACH);
    pushBody(way);
  }
}

void stepForward() {
  const int way[4] = {1, 1, 1, 1};
  stepLegs(way);
}

void stepBack() {
  const int way[4] = {-1, -1, -1, -1};
  stepLegs(way);
}

// dir 1 = left: the right legs walk forward, the left legs back. -1 = right.
void stepTurn(int dir) {
  const int way[4] = {-dir, dir, -dir, dir};
  stepLegs(way);
}

// after walking: put the feet back under the stand pose, one after the other
void settle() {
  const int order[4] = {2, 0, 3, 1};
  for (int n = 0; n < 4; n++) {
    if (hipNow[order[n]] != 0) swingLeg(order[n], 0);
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
unsigned long lastMove = 0;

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
    lastMove = millis();
    drawFace();
  }

  if (!moving) {
    look = 0;
    if (millis() - lastMove > 200) settle();
  }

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
