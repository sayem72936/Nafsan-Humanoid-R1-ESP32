// ============================================================================
//  NAFSAN HUMANOID R1 - ESP32 edition: 2-legged walking robot, Bluetooth / Wi-Fi
// ============================================================================
//  Hardware : ESP32 NodeMCU-32S (USB-C) + PCA9685 servo board
//             6 x SG90 servos on PCA9685 outputs 0..5 = S1..S6:
//                S1 hip L   S2 hip R   S3 ankle L   S4 ankle R   S5 arm L   S6 arm R
//             HC-SR04P eyes: TRIG -> GPIO26, ECHO -> GPIO27, VCC -> 3V3
//             passive buzzer on GPIO25 = horn and beeps
//             2 x 18650 -> switch -> 5 V 3 A buck -> PCA9685 V+ and ESP32 5V
//  Phone app: Android: PhoneApp/NafsanHumanoid_Android.aia (App Inventor, Bluetooth)
//             iPhone : join Wi-Fi "NAFSAN-HUMANOID-xxxx" (password nafsan123), open http://192.168.4.1
//  Arduino IDE: board "ESP32 Dev Module", Partition Scheme "Minimal SPIFFS (1.9MB APP with OTA)"
//
//  Commands:  F forward   B back   L turn left   R turn right   S stop
//             Y moonwalk left      T moonwalk right
//             0..9 speed (slow..fast)   q fastest
//             W wave   U hands up   E dance   Z swing   J bounce
//             P home pose (stop everything)    C calibrate: every servo to 90 deg
//             X servo test: moves each joint in turn (checks the DIR table)
//             A auto obstacle-avoid mode        M manual mode
//             V / v horn on / off               D stop everything + horn off
//             #  app hello: connection-lost failsafe + distance telemetry
//
//  The motion code is the same, line by line, as CAD/firmware_sim.py, which
//  CAD/check_fit.py uses to test every pose for collisions and balance
//  (it also reads the tables below and checks they still match).
// ============================================================================
#include "nafsan_esp32.h"

// joint order everywhere:  hip L, hip R, ankle L, ankle R, arm L, arm R  (= S1..S6)

// ---------------- calibration ----------------
// fine trim in degrees, after the horns are fitted in calibrate pose (see the guide)
const float TRIM[6] = {0, 0, 0, 0, 0, 0};
// servo direction. Run the X test: if a joint moves the wrong way, flip its sign.
//   hips  : the X test turns the toes to the LEFT
//   ankles: the X test lifts the LEFT edge of the foot
//   arms  : the X test raises the arm forward
const float DIR[6] = {-1, -1, 1, 1, -1, 1};

// ---------------- geometry (matches the 3D model, do not change) ----------------
// joint angles in degrees: hips/ankles 0 = straight, arms = angle from straight down
const float NEUTRAL[6] = {0, 0, 0, 0, 90, 90};          // all servos at 90 deg
const float LIM_LO[6] = {-30, -30, -30, -30, 5, 5};     // tested collision-free range (CAD/check_fit.py)
const float LIM_HI[6] = {30, 30, 30, 30, 175, 175};
const float ARM_REST = 10;
const float HOME[6] = {0, 0, 0, 0, ARM_REST, ARM_REST};

// ---------------- tuning ----------------
const float MAX_STEP = 4.0;      // fastest joint movement outside the moves: deg per 20 ms tick
const uint32_t TICK_MS = 20;     // 50 Hz control loop
const uint32_t FAILSAFE_MS = 700;
const int AVOID_CM = 20;         // auto mode: obstacle closer than this -> back off and turn

// ---------------- oscillator moves ----------------
// joint = O + A * sin(360 deg * phase + P)   (one phase = one step cycle)
enum { WALK_F, WALK_B, TURN_L, TURN_R, MOON_L, MOON_R, SWING, BOUNCE, TWIST };
const int NO_MOVE = -1;
const float MOVES[9][3][6] = {
    //  A (amplitude)             O (offset)                P (phase, deg)
    {{25, 25, 20, 20, 18, 18}, {0, 0, 0, 0, 30, 30}, {90, 90, 0, 0, 0, 180}},      // WALK_F
    {{25, 25, 20, 20, 18, 18}, {0, 0, 0, 0, 30, 30}, {-90, -90, 0, 0, 180, 0}},    // WALK_B
    {{20, 20, 20, 20, 15, 15}, {0, 0, 0, 0, 25, 25}, {-90, 90, 0, 0, 0, 180}},     // TURN_L
    {{20, 20, 20, 20, 15, 15}, {0, 0, 0, 0, 25, 25}, {90, -90, 0, 0, 0, 180}},     // TURN_R
    {{0, 0, 22, 22, 25, 25}, {0, 0, 12, -12, 45, 45}, {0, 0, 0, -120, 0, 180}},    // MOON_L
    {{0, 0, 22, 22, 25, 25}, {0, 0, 12, -12, 45, 45}, {0, 0, 0, 120, 180, 0}},     // MOON_R
    {{0, 0, 18, 18, 35, 35}, {0, 0, 8, -8, 70, 70}, {0, 0, 0, 0, 0, 180}},         // SWING
    {{0, 0, 14, 14, 45, 45}, {0, 0, 14, -14, 110, 110}, {0, 0, 90, 270, 90, 90}},  // BOUNCE
    {{22, 22, 0, 0, 50, 50}, {0, 0, 0, 0, 90, 90}, {0, 0, 0, 0, 0, 180}},          // TWIST
};

// ---------------- actions ----------------
// a list of steps:  {move, cycles, 0, 0, 0, 0, 0, 0}       run an oscillator move for some step cycles
//                   {-1, time x10 ms, 6 joint angles}      glide to a pose
typedef float Step[8];
const Step WAVE_STEPS[] = {
    {-1, 50, 0, 0, -8, -8, 10, 170},
    {-1, 25, 0, 0, -8, -8, 10, 135},
    {-1, 25, 0, 0, -8, -8, 10, 172},
    {-1, 25, 0, 0, -8, -8, 10, 135},
    {-1, 25, 0, 0, -8, -8, 10, 172},
    {-1, 25, 0, 0, -8, -8, 10, 135},
    {-1, 25, 0, 0, -8, -8, 10, 172},
    {-1, 50, 0, 0, 0, 0, 10, 10},
};
const Step HANDSUP_STEPS[] = {
    {-1, 45, 0, 0, 0, 0, 172, 172},
    {-1, 25, 0, 0, 10, -10, 150, 150},
    {-1, 25, 0, 0, 0, 0, 172, 172},
    {-1, 25, 0, 0, 10, -10, 150, 150},
    {-1, 25, 0, 0, 0, 0, 172, 172},
    {-1, 50, 0, 0, 0, 0, 10, 10},
};
const Step DANCE_STEPS[] = {
    {8, 2, 0, 0, 0, 0, 0, 0},
    {6, 2, 0, 0, 0, 0, 0, 0},
    {7, 2, 0, 0, 0, 0, 0, 0},
    {-1, 30, 15, 15, 0, 0, 172, 10},
    {-1, 30, -15, -15, 0, 0, 10, 172},
    {-1, 30, 15, 15, 0, 0, 172, 10},
    {-1, 30, -15, -15, 0, 0, 10, 172},
    {-1, 35, 0, 0, 0, 0, 172, 172},
    {-1, 50, 0, 0, 0, 0, 10, 10},
};
const Step SWING_X4_STEPS[] = {
    {6, 4, 0, 0, 0, 0, 0, 0},
};
const Step BOUNCE_X4_STEPS[] = {
    {7, 4, 0, 0, 0, 0, 0, 0},
};
const Step TEST_STEPS[] = {
    {-1, 60, 20, 0, 0, 0, 10, 10},
    {-1, 40, 0, 0, 0, 0, 10, 10},
    {-1, 60, 0, 20, 0, 0, 10, 10},
    {-1, 40, 0, 0, 0, 0, 10, 10},
    {-1, 60, 0, 0, 15, 0, 10, 10},
    {-1, 40, 0, 0, 0, 0, 10, 10},
    {-1, 60, 0, 0, 0, 15, 10, 10},
    {-1, 40, 0, 0, 0, 0, 10, 10},
    {-1, 60, 0, 0, 0, 0, 90, 10},
    {-1, 40, 0, 0, 0, 0, 10, 10},
    {-1, 60, 0, 0, 0, 0, 10, 90},
    {-1, 40, 0, 0, 0, 0, 10, 10},
};

// ---------------- state ----------------
float cur[6] = {0};                  // joint angles (deg)
float tgt[6] = {0};                  // where the joints are heading when nothing runs
int speedLevel = 7;                  // 1..10
int move = NO_MOVE;                  // running oscillator move
float cycles = -1;                   // -1 = until stopped
float phase = 0;                     // step cycles done
float blend = 1;
float bfrom[6] = {0};                // crossfade from the pose a move started from
const Step* action = nullptr;
int actionLen = 0, actionIdx = 0;
uint32_t frameStart = 0;
float frameFrom[6] = {0};
bool autoMode = false;
bool smartApp = false;
bool calibrating = false;
uint32_t now = 0;
uint32_t avoidUntil = 0;
int avoidStep = 0;

// ============================================================================
float periodMs() { return 2200 - 130 * speedLevel; }     // ms per step cycle: 2070 .. 900

float jointOut(int i) { return clampf(cur[i], LIM_LO[i], LIM_HI[i]); }

void writeServos() {
  float us[6];
  for (int i = 0; i < 6; i++) us[i] = drv::angleUs(90 + DIR[i] * (jointOut(i) - NEUTRAL[i]) + TRIM[i]);
  drv::servosUs(us, 6);
}

void oscPose(int m, float ph, float* out) {
  for (int i = 0; i < 6; i++)
    out[i] = MOVES[m][1][i] + MOVES[m][0][i] * sinf(2 * PI * ph + MOVES[m][2][i] * (PI / 180));
}

void setHome(float* p) { for (int i = 0; i < 6; i++) p[i] = HOME[i]; }

void startMove(int m, float n) {
  if (move != m) {
    for (int i = 0; i < 6; i++) bfrom[i] = cur[i];
    blend = 0;
    if (move == NO_MOVE) phase = 0;
  }
  move = m;
  cycles = n;
}

void stopMove() { move = NO_MOVE; setHome(tgt); }

void stopAll() { action = nullptr; calibrating = false; stopMove(); }

void nextStep() {
  actionIdx++;
  if (actionIdx >= actionLen) { action = nullptr; stopMove(); return; }
  const Step& st = action[actionIdx];
  move = NO_MOVE;
  if (st[0] >= 0) {
    startMove((int)st[0], st[1]);
    phase = 0;
  } else {
    frameStart = now;
    for (int i = 0; i < 6; i++) frameFrom[i] = cur[i];
  }
}

template <size_t N> void startAction(const Step (&a)[N]) {
  move = NO_MOVE;
  calibrating = false;
  action = a;
  actionLen = N;
  actionIdx = -1;
  nextStep();
}

void drive(int m) { action = nullptr; calibrating = false; startMove(m, -1); }

// ---------------- commands ----------------
void handle(char c) {
  if (c >= '0' && c <= '9') { speedLevel = c - '0' + 1; return; }
  if (c == 'F') drive(WALK_F);
  else if (c == 'B') drive(WALK_B);
  else if (c == 'L') drive(TURN_L);
  else if (c == 'R') drive(TURN_R);
  else if (c == 'Y') drive(MOON_L);
  else if (c == 'T') drive(MOON_R);
  else if (c == 'S') { if (!autoMode && !action) stopMove(); }
  else if (c == 'q') speedLevel = 10;
  else if (c == 'P') stopAll();
  else if (c == 'W') startAction(WAVE_STEPS);
  else if (c == 'U') startAction(HANDSUP_STEPS);
  else if (c == 'E') startAction(DANCE_STEPS);
  else if (c == 'Z') startAction(SWING_X4_STEPS);
  else if (c == 'J') startAction(BOUNCE_X4_STEPS);
  else if (c == 'X') startAction(TEST_STEPS);
  else if (c == 'C') { stopAll(); for (int i = 0; i < 6; i++) tgt[i] = NEUTRAL[i]; calibrating = true; }
  else if (c == 'A') { autoMode = true; avoidStep = 0; beep(80, 2200); }
  else if (c == 'M') { autoMode = false; stopAll(); }
  else if (c == 'V') sound::ring(1800);
  else if (c == 'v') sound::off();
  else if (c == 'D') { autoMode = false; stopAll(); sound::off(); }
  else if (c == '#') { smartApp = true; beep(60, 2600); }
}

// ---------------- auto obstacle avoid ----------------
void autoAvoid() {
  int distCm = sonar::cm();
  if (avoidStep == 0) {                                // walk forward until something is close
    if (distCm > 0 && distCm < AVOID_CM) {
      beep(120, 1500);
      drive(WALK_B);
      avoidStep = 1;
      avoidUntil = now + 3 * periodMs();
    } else if (move != WALK_F) drive(WALK_F);
  } else if (avoidStep == 1) {                         // back off for 3 steps
    if (now > avoidUntil) {
      drive(random(2) ? TURN_L : TURN_R);
      avoidStep = 2;
      avoidUntil = now + 4 * periodMs();
    }
  } else if (now > avoidUntil) avoidStep = 0;          // turn away for 4 steps
}

// ---------------- one 20 ms tick (same as Firmware.tick in firmware_sim.py) ----------------
float osc[6];
void tick() {
  if (autoMode && !action) autoAvoid();
  if (move != NO_MOVE) {
    float T = periodMs();
    phase += TICK_MS / T;
    if (cycles >= 0 && phase >= cycles) {
      phase = cycles;
      oscPose(move, phase, osc);
      for (int i = 0; i < 6; i++) cur[i] = bfrom[i] + (osc[i] - bfrom[i]) * smooth(blend);
      if (action) nextStep(); else stopMove();
    } else {
      blend = min(1.0f, blend + TICK_MS / (0.25f * T));
      oscPose(move, phase, osc);
      for (int i = 0; i < 6; i++) cur[i] = bfrom[i] + (osc[i] - bfrom[i]) * smooth(blend);
    }
  } else if (action) {
    const Step& st = action[actionIdx];
    float s = (now - frameStart) / (st[1] * 10);
    if (s > 1) s = 1;
    for (int i = 0; i < 6; i++) cur[i] = frameFrom[i] + (st[2 + i] - frameFrom[i]) * smooth(s);
    if (s >= 1) nextStep();
  } else {
    for (int i = 0; i < 6; i++) cur[i] += clampf(tgt[i] - cur[i], -MAX_STEP, MAX_STEP);
  }
}

// ---------------- status LED (the ESP32 has no display) ----------------
void face() {
  if (calibrating || action || move != NO_MOVE) showFace(FACE_BUSY);
  else if (autoMode) showFace(FACE_AUTO);
  else if (phone::connected) showFace(FACE_READY);
  else showFace(FACE_ASLEEP);
}

// ---------------- start ----------------
void setup() {
  nafsanBegin();
  setHome(cur);
  setHome(tgt);
  for (int i = 0; i < 6; i++) { bfrom[i] = cur[i]; frameFrom[i] = cur[i]; }
  for (int i = 0; i < 6; i++) {             // one servo at a time: gentle on the battery
    drv::servoUs(i + 1, drv::angleUs(90 + DIR[i] * (cur[i] - NEUTRAL[i]) + TRIM[i]));
    delay(150);
  }
  phone::start("HUMANOID", handle);
  chirps({2200, 2800}, 70, 50);
}

// 50 Hz motion loop; ultrasonic telemetry 2 x per second
uint32_t lastTick = 0, lastTele = 0;
void loop() {
  nafsanPoll();
  now = millis();
  if (smartApp && now - lastTele >= 500) {
    lastTele = now;
    int distCm = sonar::cm();
    phone::send(String("Eyes ") + (distCm >= 400 ? String("--") : String(distCm)) + " cm" + (autoMode ? "   AUTO" : ""));
  }
  if (!phone::connected) smartApp = false;
  if (now - lastTick < TICK_MS) return;
  lastTick += TICK_MS;
  if (now - lastTick > 100) lastTick = now;          // fell far behind: do not race to catch up
  // connection-lost failsafe (only with the app, which repeats held buttons)
  if (smartApp && !autoMode && !action && move != NO_MOVE && now - phone::lastCmd > FAILSAFE_MS) stopMove();
  tick();
  writeServos();
  face();
}
