#!/usr/bin/env python3
"""Builds the phone apps of NAFSAN Humanoid R1 (ESP32 edition) - run:  python build_app.py

  NafsanHumanoid_Android.aia       MIT App Inventor project (Android, Bluetooth)
  NafsanHumanoid_WiFi_iPhone.html  the Wi-Fi controller page (iPhone / iPad / any browser); the robot serves this
                          page itself at http://192.168.4.1 - built into the firmware as
                          Firmware/NafsanHumanoid_ESP32/app_page.h
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "..", "Common"))
import esp_app  # noqa: E402

H = lambda t, c, cls="": {"text": t, "hold": c, "cls": cls}          # walk while held  # noqa: E731
T = lambda t, c, cls="purple", st=None: {"text": t, "tap": c, "cls": cls, "status": st}  # noqa: E731

CFG = {
    "title": "NAFSAN HUMANOID R1", "sub": "2-legged walking robot · ESP32 edition", "accent": "#ff6d00",
    "tele": "Eyes -- cm",
    "items": [
        ("row", [H("▲", "F", "big acc")]),
        ("row", [H("⟲", "L", "big acc"), T("■", "S", "big red"), H("⟳", "R", "big acc")]),
        ("row", [H("▼", "B", "big acc")]),
        ("row", [H("◀ MOONWALK", "Y"), H("MOONWALK ▶", "T")]),
        ("slider", {"id": "spd", "label": "Speed", "min": 1, "max": 10, "value": 7, "cmd": "#", "digit": True,
                    "sendOnConnect": True}),
        ("sec", "Actions"),
        ("row", [T("WAVE", "W", st="Waving hello"), T("HANDS UP", "U", st="Hands up"), T("DANCE", "E", st="Dancing")]),
        ("row", [T("SWING", "Z", st="Swinging"), T("BOUNCE", "J", st="Bouncing"),
                 {"text": "HORN", "hold": "V", "up": "v", "cls": "grey"}]),
        ("sec", "Modes"),
        ("row", [T("MANUAL", "M", "grey", "Manual"), T("AUTO AVOID", "A", "grey", "Auto obstacle avoid"),
                 T("HOME", "P", "grey", "Home pose")]),
        ("row", [T("CALIBRATE", "C", "grey", "Calibrate: all servos at 90°"),
                 T("SERVO TEST", "X", "grey", "Servo test: each joint in turn")]),
    ],
    "note": "Held arrows walk, release = stop.",
    "note_wifi": "Held arrows walk, release = stop.<br>Wi-Fi: NAFSAN-HUMANOID-xxxx · password nafsan123 · http://192.168.4.1<br>Android app (Bluetooth): PhoneApp/NafsanHumanoid_Android.aia",
}

if __name__ == "__main__":
    esp_app.build_all(CFG, HERE, "NafsanHumanoid", "HUMANOID",
                      os.path.join(HERE, "..", "Firmware", "NafsanHumanoid_ESP32"),
                      os.path.join(HERE, "..", "Images", "phone_app.png"))
