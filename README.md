# NAFSAN HUMANOID R1 – ESP32 edition: 3D-printed two-legged walking robot

![NAFSAN HUMANOID R1 ESP32](Images/humanoid_iso.png)

A small two-legged (biped) robot with arms. It walks, turns on the spot, moonwalks, waves, dances and avoids obstacles on its own. It moves on **6 SG90 micro servos** (2 hips, 2 ankles, 2 arms) and sees with an **HC-SR04P** (the eyes in its face). This edition's brain is an **ESP32 NodeMCU-32S** (USB-C) with a **PCA9685** servo board. You drive it from a phone:

- **Android:** an App Inventor app over Bluetooth.
- **iPhone, iPad, or anything with a browser:** the robot makes its own Wi-Fi hotspot and serves its controller page at **http://192.168.4.1**.

This is the third brain for the same robot, next to the Arduino and BBC micro:bit editions. Legs, feet, arms and servos are unchanged. What's different in the ESP32 edition:

- **The ESP32 deck.** A small printed plate carries the ESP32 (lying pins-up in a cradle, so Dupont wires plug straight onto it) and the PCA9685, which drives all 6 servos. It sits on the tray, turned so the ESP32's USB-C end faces the back wall.
- **Bluetooth and Wi-Fi are built into the ESP32.** There is no module to wire. New programs can also be uploaded **over Wi-Fi**.
- **A passive buzzer** is the voice.
- **The forehead window and the lid slot are gone.** A **USB-C hole** in the back wall lines up with the ESP32's socket, so you can reprogram it without opening the robot.

![The humanoid walking (from the animation)](Images/humanoid_animation_preview.gif)

**▶ Watch the 3D animation:** [Images/humanoid_animation.mp4](Images/humanoid_animation.mp4).

- It shows the parts going together, then the walk, the spin, the moonwalk, the wave, hands up, the dance and auto avoid.
- The joints are driven by a copy of the robot program.
- The body is placed by a simple balance simulation, so it rocks and shuffles the way the real robot does.

| Folder | What's inside |
|---|---|
| `STL/` | **The print files: 2 beds for a 200 × 200 mm printer**, already laid out in print orientation, plus previews. `STL/single_parts/` has each part alone, for reprints. |
| `Firmware/` | The ESP32 program: the Arduino sketch **`NafsanHumanoid_ESP32/`**, plus ready-made **`NafsanHumanoid_ESP32_full.bin`** (first flash, no Arduino IDE needed) and **`NafsanHumanoid_ESP32.bin`** (Wi-Fi updates). |
| `PhoneApp/` | **`NafsanHumanoid_Android.aia`** (MIT App Inventor project, Bluetooth) and **`NafsanHumanoid_WiFi_iPhone.html`** (the Wi-Fi page; the robot serves it itself). `build_app.py` regenerates both. |
| `CAD/` | Parametric source (Python). `humanoid_generator.py` = the parts, `check_fit.py` = fit, collision and balance tests, `bed_layouts.py` = print beds, `esp_hw.py` = the ESP32 deck model. `check_fit_report.txt` (in the main folder) = the latest test result. |
| `Images/` | Rendered views, bed previews, the 2D design sheet, the wiring diagram, the step-by-step assembly pictures (`guide/`), the phone app screenshot and the 3D animation. |
| `NAFSAN Humanoid R1 (ESP32) - Build Guide.pdf` | **This guide as a printable PDF**, with all the pictures. `CAD/build_guide_pdf.py` rebuilds it after you edit this README. |

---

## 1. How it works

Six servos, three on each side:

- **Hip servo** (hangs under the body floor, shaft down): turns the whole leg left or right.
- **Ankle servo** (inside the leg, shaft forward): tilts the foot, so the robot rocks from one foot to the other.
- **Arm servo** (in the side wall, shaft outward): swings the arm forward and up.

It walks the way small two-legged servo robots do:

1. The ankles rock the robot onto one foot.
2. The hips swing the free leg forward.
3. Then it rocks onto the other foot and repeats.

Every move is a set of smooth sine waves, one per joint, a common method for small servo walkers. Both legs
are the same part, both arms are the same part, and the feet come as a left and a right.

| Waving | Walking pose | Inside (lid off) |
|---|---|---|
| ![waving](Images/humanoid_waving.png) | ![walking](Images/humanoid_walking_pose.png) | ![inside](Images/humanoid_inside.png) |

**Main sizes and weight**

- Body: 74.5 × 90 × 90 mm, plus a 3 mm lid.
- Whole robot: 84 × 129 mm (length × width with the arms).
- Weight: about 340 g with the batteries.
- The centre of mass sits 74 mm above the floor. Standing, it is 16 mm inside the edge of the feet.

### Studs that fit LEGO® bricks: 2 × 4 on top, 2 × 4 underneath

- **On top: 8 studs** (2 × 4), standard 4.8 mm studs on the standard 8 mm brick grid, in the roof, behind the NAFSAN text. The lid prints roof-down, so the studs stand in a pocket 1.8 mm deep with their tops level with the roof: the roof still prints flat, without supports. Push a 2 × 4 LEGO® brick or plate into the pocket, then build as big as you like on top of it.
- **Underneath: 8 sockets** (2 × 4), under the floor, between the two hip servos (a brick there stays clear of the legs). They take the studs of a 2 × 4 brick or plate from below. (Studs pointing down can't print, because the floor lies on the print bed.)
- Eight points hold far better than two, so the mount carries bigger builds: a rider, a sensor holder, a flag, a cargo box, a trailer hitch or your own add-on.
- Too tight or too loose with your bricks? Change `STUD_D` (studs) or `SOCKET_D` (sockets) in `CAD/lego.py` and re-run the generator; the notes at the top of that file say which way to go. `check_fit.py` checks that both spots are flat and solid and that a 2 × 4 brick on them stays clear of everything that moves.

### 2D design sheet

All views to scale with the main dimensions, and every part numbered (`Images/humanoid_2D_design_sheet.png`, or the `.svg` to zoom or print sharp):

![2D design sheet](Images/humanoid_2D_design_sheet.png)

## 2. Parts list

| Qty | Part | Notes |
|---|---|---|
| 1 | **ESP32 NodeMCU-32S, USB-C** (38 pins, ESP-32S / WROOM-32 module) | 25.5 × 51.5 mm, pin rows 22.9 mm (0.9") apart. The cradle has 0.4 mm play; check that yours matches before printing. |
| 1 | **PCA9685** 16-channel 12-bit PWM / servo board (Adafruit-style, 62.5 × 25.4 mm) | The servo outputs. Address 0x40: leave the address pads open. |
| 1 | Passive buzzer (module or bare) | The horn and the beeps, on GPIO 25 |
| 2 | M2.5 × 6 self-tapping screws | PCA9685 onto the deck's 2 inner posts |
| — | Dupont jumper wires **female–female** (about 15) and a USB-C **data** cable | |
| 6 | SG90 micro servo (9 g), each with its single-arm horn and screws | MG90S (metal gears) is a drop-in upgrade, good for the 2 hips |
| 1 | **HC-SR04P** ultrasonic sensor (3.3–5 V version, or RCWL-1601) | The eyes. Same size as the HC-SR04. Do not use the 5 V-only HC-SR04: its echo would put 5 V on an ESP32 pin. |
| 1 | 2 × 18650 battery holder (about 77 × 41 × 21 mm) + 2 × 18650 cells | 7.4 V |
| 1 | 5 V buck converter, **3 A or more**: an MP1584EN 3 A mini, a 5 V 3 A RC UBEC, or an XL4015 | Turns 7.4 V into 5 V for the servos and the ESP32. **Never** connect 7.4 V straight to a board. |
| 1 | KCD1 mini rocker switch (cut-out 19 × 13 mm) | In the lid |
| 1 | 470–1000 µF / 10 V capacitor | Across the buck output, stops resets |
| 4 | M3 × 10 screws | Lid to body (they cut their own thread in the corner posts) |
| 12 + 6 | M2 self-tapping ear screws + horn screws | Included with the servos |
| 1 | Velcro strap, 16 mm wide, about 25 cm | Holds the battery holder |
| — | Double-sided foam tape, thin hook-up wire | |
| 2 | Optional: rubber strips or silicone pads under the feet | Better grip on smooth floors |

## 3. Printing

Two jobs. Both files are in `STL/`, laid out for a **200 × 200 mm bed** (each layout fits inside 190 × 190 mm), every part in its print orientation:

| File | On the bed | Layout | Supports |
|---|---|---|---|
| `NAFSAN_HUMANOID_BED_1_body_lid_tray_deck.stl` | Body (floor down) + lid (top down) + tray + **ESP32 deck** | 157 × 163 × 90 mm | none |
| `NAFSAN_HUMANOID_BED_2_legs_feet_arms.stl` | 2 legs + left foot + right foot + 2 arms | 119 × 106 × 28 mm | none |

| Bed 1 | Bed 2 |
|---|---|
| ![bed 1](Images/bed_1_layout.png) | ![bed 2](Images/bed_2_layout.png) |

**Settings:** PLA or PETG, 0.2 mm layers, 3 walls, 25 % infill (use 40 % for the legs, feet and arms if
your slicer allows per-object settings). No supports, no brim needed.

- The horn pockets of the legs face the bed. Turn on elephant-foot compensation (or use a light
  first-layer squish) so the pockets keep their size.
- The NAFSAN / HUMANOID R1 lettering is on the first layer of the lid. Level the bed well.
- The eye holes, the USB-C hole and the servo windows in the body walls bridge fine without supports.

## 4. Measure first (2 minutes with calipers)

SG90 servos and horns differ slightly between makers. The defaults are typical. If yours differ, change
the number at the top of `CAD/humanoid_generator.py`, then run the scripts again (section 10).

| Parameter | Default | What it is |
|---|---|---|
| `SV_L`, `SV_W` | 22.8, 12.2 | Servo case length and width |
| `FL_Z` | 15.9 | Case bottom to the underside of the mounting ears |
| `FL_HOLE` | 27.8 | Distance between the 2 ear screw holes |
| `HORN_ARM` | 15.0 | Horn centre to the centre of the rounded arm tip |
| `HORN_ROOT_W`, `HORN_TIP_W`, `HORN_T` | 5.8, 4.0, 1.6 | Horn arm width at the hub, at the tip, and thickness |
| `HORN_FIT`, `SV_FIT` | 0.2, 0.3 | Clearances. Raise them if the horn or the servo is too tight. |
| `BATT` | 77, 41, 21 | Battery holder length, width, height |

**Quick test:** print one leg first (6 g). Then check two things:

- A horn presses into the pocket on top.
- A servo slides into the leg from behind.

If both fit, print everything.

## 5. Wiring

![Wiring diagram](Images/humanoid_wiring_diagram.png)

For a sharp version you can zoom or print, open `Images/humanoid_wiring_diagram.svg` (regenerated by
`CAD/humanoid_wiring.py`). The ESP32 is drawn as you see it in the robot: from below, pins up, with each pin's name next to it.

**Power**

```
 BATTERY + ──► lid SWITCH ──► BUCK IN+        BUCK OUT+ (5.0 V) ──► PCA9685 V+ terminal
 BATTERY – ─────────────────► BUCK IN–        BUCK OUT– ─────────► PCA9685 – terminal
                                              + 470–1000 µF capacitor across OUT+ / OUT–
 PCA9685 left header V+ ──► ESP32 5V pin
```

- **Set the buck to 5.0 V with a multimeter BEFORE you connect it.**
- The V+ terminal feeds the servo headers. The jumper from the left header's V+ feeds the ESP32.

**Signals**

| From | To | Note |
|---|---|---|
| ESP32 **GPIO 21 / GPIO 22** | PCA9685 **SDA / SCL** (right header) | I²C |
| ESP32 **3V3 / GND** | PCA9685 **VCC / GND** (right header) | Logic power for the PCA9685 |
| **Left hip** servo | PCA9685 **0** (= S1) | Servo plugs: brown on GND (board edge), red on V+, orange on PWM |
| **Right hip** servo | 1 (S2) | |
| **Left ankle** servo | 2 (S3) | |
| **Right ankle** servo | 3 (S4) | |
| **Left arm** servo | 4 (S5) | |
| **Right arm** servo | 5 (S6) | 6 and 7 stay free |
| HC-SR04P **TRIG / ECHO** | **GPIO 26 / GPIO 27** | |
| HC-SR04P **VCC / GND** | PCA9685 left header **VCC / GND** (= 3.3 V) | 3.3 V, never V+ |
| Buzzer **+ / −** | **GPIO 25** / GND | |

**Left and right mean the robot's own left and right.** When it faces you, its left side is on
your right. Label each servo cable (HIP-L, ANK-R …) before you build. It saves a lot of guessing.

## 6. Assembly

**Tools:** small Phillips screwdriver, soldering iron, side cutters, multimeter.

### Which part goes where

| Part | Where it goes | Fixed with |
|---|---|---|
| Body (printed, orange) | The main box. Everything else is fitted into it or onto it. | — |
| 2 × SG90 hip servo | In the 2 floor windows from below, shaft down, case towards the front | 2 ear screws each, from below |
| 2 × 18650 holder | Standing on its side against the back wall | Velcro strap through the 2 floor slots |
| Buck converter | On the floor, in the middle | Foam tape |
| 2 × SG90 arm servo | In the side-wall windows from outside, shaft outward | 2 ear screws each, into the wall ribs |
| HC-SR04 | Behind the face, eyes through the 2 holes | Held by the holes and the tray's front edge |
| Tray (printed) | On the 2 ledges inside the side walls | Held down by the lid pins |
| ESP32 deck (printed) + ESP32 + PCA9685 | On the tray, ESP32 USB-C end at the **back** wall | Foam tape |
| Buzzer | On the floor | Foam tape |
| 2 legs (printed) | On the hip servo shafts, pointing forward | The horn screw, from below |
| 2 × SG90 ankle servo | Into the legs from behind, shaft forward and outward | 2 ear screws each, from behind |
| Left foot, right foot (printed) | On the ankle shafts, the wide side outward | The horn screw, from the front |
| 2 arms (printed) | On the arm servo shafts | The horn screw, from outside |
| Lid (printed) + switch | On top, NAFSAN text read from the front | 4 × M3 × 10 into the corner posts |

![Which part goes where](Images/guide/guide_00_parts_map.png)

### Step 1: Hip servos into the floor

![Step 1: hip servos](Images/guide/guide_01_hip_servos.png)

Turn the body upside down. Push each hip servo case up into its floor window. The shaft points
**down** and sits towards the middle of the robot, and the case points towards the front. The ears
lie flat under the floor. Fix each one with its 2 ear screws from below. Feed the cable up into the
body through the small hole next to it.

### Step 2: Battery and buck converter

![Step 2: battery and buck converter](Images/guide/guide_02_battery_buck.png)

1. Stand the battery holder on its side against the **back** wall. Hold it with the velcro strap
   through the 2 floor slots.
2. **Set the buck converter to 5.0 V before you connect anything to it.** Then stick it with foam
   tape on the floor in the middle.
3. Keep the cables low and tidy: the tray goes on top in step 5.

### Step 3: Arm servos into the side walls

![Step 3: arm servos](Images/guide/guide_03_arm_servos.png)

Push each arm servo into its side window from outside. The shaft points **outward**, at the back end
of the window. The ears lie flat on the outside of the wall. Fix each one with its 2 ear screws into
the ribs inside the wall. The cables stay inside.

### Step 4: HC-SR04 eyes behind the face

![Step 4: HC-SR04](Images/guide/guide_04_sr04.png)

1. Plug a 4-wire cable onto the HC-SR04 pins.
2. Lower it in behind the face, pins **down**.
3. Push it forward until the two eyes stick out through the holes in the face. The tray locks it in
   place in the next step.

### Step 5: Tray and the ESP32 deck

![Step 5: tray and board](Images/guide/guide_05_tray_board.png)

1. Put a strip of foam tape on each of the cradle's 2 ledges. Press the **ESP32** into the deck **pins up** (its metal module facing down), with the USB-C socket at the cradle's open end.
2. Screw the **PCA9685** onto its posts with 2 × M2.5 self-tapping screws in the inner posts.
3. Stick the deck on the tray with foam tape pads, turned so the ESP32's **USB-C end faces the back wall**. The deck's 4 screw holes aren't used here.
4. Add the short jumpers (section 5):
   - Buck OUT+ / OUT− go to the PCA9685's blue **V+ / −** terminal.
   - PCA9685 left header **V+** goes to the ESP32 **5V** pin.
   - ESP32 **21 / 22 / GND / 3V3** go to the PCA9685 **SDA / SCL / GND / VCC**.
5. Lead the other cables up through the slots in the tray.
6. Drop the tray onto the 2 ledges. Its front edge stops the HC-SR04P from sliding back, and the ESP32's USB-C socket lines up with the hole in the back wall.

### Step 6: Wire, flash, centre the servos

![Step 6: wiring](Images/guide/guide_06_wiring.png)

1. **Wire everything** as in section 5 and plug the 6 servos into PCA9685 outputs 0–5. On each
   plug, the orange signal wire goes on **PWM** and the brown wire on **GND** (the board edge). The ankle servos are not in the legs yet,
   but plug them in now.
2. **Flash the program** (section 7) and switch on. The robot chirps twice and the ESP32's blue LED
   blinks every 2 s.
3. Tap **CALIBRATE** in the app (or send **C**). Every servo goes to 90°.
4. Leave it switched on for steps 7 to 9, so the horns go on at exactly 90°.

### Step 7: Legs and ankle servos

![Step 7: legs and ankle servos](Images/guide/guide_07_legs.png)

1. Press a horn into the pocket on top of each leg.
2. Push the leg onto its hip servo's shaft so that the leg points **straight forward** (front wall at
   the front). Turn the horn one spline tooth at a time until it is as close as possible.
3. Fit the horn screw from below, **before** the ankle servo goes in.
4. Slide the ankle servo into the leg from behind. The case goes through the front window, and the
   shaft points forward, on the **outer** side of the leg.
5. Fix it with its 2 ear screws from behind.

### Step 8: Feet

![Step 8: feet](Images/guide/guide_08_feet.png)

1. Press a horn into the pocket on the back of each foot, with the horn arm pointing **down**.
2. Push the foot onto the ankle shaft so that the sole is flat and the toes point forward.
3. Fix it with the horn screw from the front.

The feet are a left and a right: the wider half of the sole goes on the **outside**.

### Step 9: Arms

![Step 9: arms](Images/guide/guide_09_arms.png)

1. Press a horn into each arm's pocket.
2. Push the arm onto its arm servo's shaft so that it points **straight forward** (that is 90° in
   the calibrate pose).
3. Fix it with the horn screw from outside.

### Step 10: Lid on

![Step 10: lid](Images/guide/guide_10_lid.png)

1. Press the switch into the lid and wire it (section 5).
2. Put the lid on with the NAFSAN text reading from the front. The lid's 3 pins press the tray down.
3. Fix it with 4 × M3 × 10 into the corner posts.

The ESP32's USB-C socket sits behind the hole in the back wall, so you can flash it without opening the robot. Later updates can also go over Wi-Fi.

![Finished robot](Images/guide/guide_11_finished.png)

**Finally, trim the servos** (section 8) so it stands straight.

## 7. The ESP32 program

**Option A – flash the ready-made file (no Arduino IDE needed):**

1. Plug the ESP32 into the computer with a USB-C **data** cable. If no serial port appears, install the CP210x or CH340 USB driver (whichever chip your board has).
2. Open the Espressif web flasher **https://espressif.github.io/esptool-js/** in Chrome or Edge. Set the baud rate to 460800, click **Connect** and pick the port.
3. Add **`Firmware/NafsanHumanoid_ESP32_full.bin`** at flash address **0x0**, then click **Program**. If it can't connect, hold the board's **BOOT** button while it starts.
4. Press **EN** (reset). The blue LED on the ESP32 blinks briefly every 2 seconds: the robot is waiting for a phone.

**Option B – Arduino IDE (to change the program):**

1. Install the **esp32 by Espressif Systems** board package (version 3.x) in the Boards Manager.
2. Open `Firmware/NafsanHumanoid_ESP32/NafsanHumanoid_ESP32.ino`. `nafsan_esp32.h` comes with it.
3. Choose these settings, then **Upload**. No extra libraries are needed.
   - Board: **ESP32 Dev Module**
   - Partition Scheme: **Minimal SPIFFS (1.9MB APP with OTA/190KB SPIFFS)**
4. The settings are at the top of the sketch: `TRIM` (servo trims, section 8) and `DIR` (joint directions).

**Updates over Wi-Fi (no cable):**

1. Join the robot's Wi-Fi (phone apps section) and open **http://192.168.4.1/update**.
2. Pick **`NafsanHumanoid_ESP32.bin`** (the small file, not `_full`).
3. To make your own, use Arduino IDE **Sketch → Export Compiled Binary**.

**Names:** the robot calls itself **NAFSAN-HUMANOID-xxxx** on Bluetooth and on Wi-Fi. xxxx comes from the ESP32's own chip number, so a class full of robots never mixes them up. The Wi-Fi password is **nafsan123**. The serial monitor (115200 baud) prints both names at start-up and accepts the same commands.

**Blue LED on the ESP32:**

- Short blink every 2 s: waiting.
- Steady: a phone is connected.
- Double blink: auto mode.
- Fast blink: a show is running.

**Behaviour**

- **Manual:** hold a direction in the app. The robot walks while you hold and stops when you let go.
- **Auto avoid:** it walks forward. If something is closer than 20 cm, it beeps, walks back for 3
  steps, turns a random way for 4 steps and carries on.
- **Failsafe:** the apps repeat the held button every 200 ms. If the phone goes silent or disconnects, the robot stops within 0.7 s.
- **Telemetry:** the app shows the distance the eyes see.
- **Buzzer:** chirps at start-up, beeps when something is close, and the horn (V).
- **Joint limits:** hips and ankles ±30°, arms 5° … 175°. `check_fit.py` tests this whole range for collisions.
- **Smooth moves:** every move fades in from the pose the robot is in, so switching moves never makes it jump.

**Commands** (one letter per line, the same over Bluetooth, Wi-Fi and USB serial). Any Android "Bluetooth serial terminal" app can send them too.

| Key | Action | Key | Action |
|---|---|---|---|
| F B L R S | forward, back, turn left, turn right, stop | Y T | moonwalk left / right |
| 0–9, q | speed slow … fast | P | home pose (stop everything) |
| W U | wave / hands up | E Z J | dance / swing / bounce |
| A M | auto-avoid / manual | V v | horn on / off |
| C | calibrate: every servo to 90° | X | servo test: each joint moves in turn |
| D | stop everything, horn off | # | sent by the app: failsafe + telemetry on |

## 8. Trimming (after assembly)

Tap **CALIBRATE** (or send **C**). Every servo goes to 90°. Look at the robot:

- Both legs point straight forward.
- Both soles are flat on the floor.
- Both arms point straight forward.

A spline tooth is about 17°, so some joints will be a few degrees off. Correct them in `TRIM` at the
top of the sketch (degrees, in the order hip L, hip R, ankle L, ankle R, arm L, arm R). Upload the
sketch again (USB or Wi-Fi).

**Direction test:** send `X` (or tap **SERVO TEST**). The robot moves one joint at a time:

1. the left hip, then the right hip: the toes should turn to the robot's **left**;
2. the left ankle, then the right ankle: the **left edge** of the foot should go up;
3. the left arm, then the right arm: the arm should come **up in front**.

If a joint moves the other way, flip its sign in `DIR` and upload again. With SG90s mounted as
described the defaults are right.

## 9. Phone apps

![Phone app](Images/phone_app.png)

**Android – App Inventor app over Bluetooth (`PhoneApp/NafsanHumanoid_Android.aia`)**

1. Open **https://ai2.appinventor.mit.edu**, sign in and choose **Projects → Import project (.aia) from my computer**.
2. Then **Build → Android App (.apk)** and install it on the phone. To try it straight away instead, use the **MIT AI2 Companion** app with **Connect → AI Companion**.
3. Pair the phone with **NAFSAN-HUMANOID-xxxx** once, in the phone's Bluetooth settings.
4. Open the app, tap **CONNECT** and pick the robot. Allow "Nearby devices" when asked.

**iPhone / iPad (and any phone, tablet or laptop) – Wi-Fi**

iPhones can't use the ESP32's Bluetooth Classic, so the robot also makes its own Wi-Fi hotspot.

1. Switch the robot on. In the phone's Wi-Fi settings, join **NAFSAN-HUMANOID-xxxx** (password **nafsan123**). Stay connected even if the phone says "No internet".
2. Open **http://192.168.4.1** in Safari or Chrome. The controller page loads from the robot itself, so nothing needs installing.
3. **Share → Add to Home Screen** makes it open like an app.

`PhoneApp/NafsanHumanoid_WiFi_iPhone.html` is a copy of that page.

Both apps have:

- **D-pad:** forward, back, turn left/right, stop. Hold to walk.
- **Moonwalk buttons:** slide sideways to the left or right while you hold.
- **Speed slider** (1–10).
- **Action buttons:** WAVE, HANDS UP, DANCE, SWING, BOUNCE, HORN (hold).
- **Mode buttons:** MANUAL, AUTO AVOID, HOME, CALIBRATE and SERVO TEST (section 8).
- **Live readout** of the distance the eyes see.

## 10. Changing the design

```
cd CAD
pip install manifold3d numpy pillow
python humanoid_generator.py   # parts + pictures (CAD/build, Images)
python check_fit.py            # must end with "ALL CHECKS PASSED"
python bed_layouts.py          # print beds -> STL/
python design_sheet.py         # 2D design sheet -> Images/
python humanoid_wiring.py      # wiring diagram -> Images/
python assembly_guide.py       # step-by-step pictures -> Images/guide/ (a few minutes)
python animate.py              # 3D animation -> Images/humanoid_animation.mp4 (about 15 minutes, needs ffmpeg)
python build_guide_pdf.py      # this README -> the Build Guide PDF (needs Chrome or Edge)
python ../PhoneApp/build_app.py               # phone app
python ../../Common/build_firmware.py "Nafsan Humanoid R1 (ESP32)"   # .bin files (needs arduino-cli + the esp32 core)
```

The motion code lives twice: in the sketch `Firmware/NafsanHumanoid_ESP32/NafsanHumanoid_ESP32.ino` and in `CAD/firmware_sim.py`, a line-by-line
Python copy. The tests and the animation use the Python copy. `check_fit.py` checks that both have
the same tables, so change both together.

**What `check_fit.py` tests (118 checks, all passing, see `check_fit_report.txt`):**

- **Parts:** every printed part is one solid piece, and the right foot is the mirror of the left.
- **Servos:** each of the 6 servos fits its window, can actually be put in (the way the guide says),
  and its ear screws hit pilot holes in solid plastic.
- **Horns:** each horn fits its pocket and is locked against turning.
- **Screwdriver access:** every horn screw and every ear screw can be reached with a screwdriver, in
  the order of the guide.
- **Body:** the lid screws line up with the posts. The tray rests on the ledges and goes in from the
  top, and the lid pins hold it down. The HC-SR04 goes in and is held there.
- **Assembly:** nothing clashes in the assembled robot (servos, battery, buck, the ESP32 deck with
  its Dupont and servo plugs, switch, screws), and a USB-C plug reaches the ESP32 through the hole
  in the back wall.
- **Motion:** each leg and arm moves through its whole firmware range without hitting the body.
  The two legs and feet never touch each other in any pose the firmware makes: all moves, all actions,
  all speeds, and switching between moves.
- **Standing and walking:** both soles are flat on the floor and nothing else touches it.
  The robot stands stable. Every move is run through the balance simulation for 6–14 s: it must go
  the right way and never fall over.

The balance simulation (`biped_sim.py`) is quasi-static: it is good for slow, shuffling biped walking, but
it ignores momentum and slipping. On a real floor the speed and turning rate will differ a little
from the simulation.

## 11. Troubleshooting

| Problem | Fix |
|---|---|
| Nothing happens at power-on | Check that the buck converter gives 5.0 V and is wired to the PCA9685's V+ terminal the right way round. Then check the jumper from the PCA9685 left header V+ to the ESP32 5V pin. The ESP32's red power LED must be on. |
| The serial monitor says "PCA9685 not found" | Check the 4 I²C jumpers: SDA → 21, SCL → 22, VCC → 3V3, GND → GND. Leave the PCA9685's address pads open (0x40). |
| The computer doesn't see the ESP32 | Use a USB-C **data** cable (not charge-only) and install the CP210x / CH340 driver. To upload, hold **BOOT** while the upload starts. |
| Android can't find the robot | Pair it first in the phone's Bluetooth settings (NAFSAN-HUMANOID-xxxx). Turn the robot off and on, and make sure no other phone is connected to it. |
| iPhone: the page doesn't load | Check that the phone is still on the NAFSAN-HUMANOID Wi-Fi (it may jump back to your home Wi-Fi). Type **http://** in front of 192.168.4.1. Turn off mobile data, or iOS's "Private Relay", if it keeps trying the internet. |
| The ESP32 resets when the servos or motors move | The buck converter is too weak or set too low. Use the size in the parts list, set to 5.0 V, and charge the cells. Don't run it from USB power alone. |
| Servos twitch when it moves | The servos need the buck's 5 V (3 A+) and the capacitor. Charge the cells. Check the V+ terminal screws are tight. |
| Eyes always read "--" | HC-SR04P TRIG on GPIO 26, ECHO on GPIO 27, VCC on 3.3 V. A 5 V-only HC-SR04 does not work at 3.3 V. |
| A joint moves the wrong way | Run the servo test (`X`, section 8) and flip that joint's `DIR`. |
| Walks in a curve | Trim the hips (section 8) so both legs point straight forward in calibrate pose. |
| Falls over sideways, or the feet drag | Trim the ankles so both soles are flat. Use a lower speed. Add rubber strips to the soles. |
| Hardly moves on carpet | Small biped robots shuffle. Walk them on a hard, smooth floor. |

## Licence

© 2026 NAFSAN ROBOTICS. Everything here (3D designs, pictures, video, this guide and all the code) is
licensed **CC BY-NC-SA 4.0: non-commercial use only**. You may build, change and share it for personal,
school and club use if you credit NAFSAN ROBOTICS and share your changes the same way. Selling parts, kits,
robots or files, or using the code or designs commercially, needs written permission. See [LICENSE](LICENSE).

ESP32 is a trademark of Espressif Systems (Shanghai) Co., Ltd. NAFSAN ROBOTICS is not connected with or endorsed by Espressif. App Inventor is a project of MIT. LEGO® is a trademark of the LEGO Group, which does not sponsor or endorse this project.
