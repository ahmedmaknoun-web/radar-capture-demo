"""Radar Capture V2 public demo launcher.

The production Python/C++ source remains private and is delivered only
after purchase through platform escrow.
"""

DEMO_URL = "https://ahmedmaknoun-web.github.io/radar-capture-demo/"
FEATURES = [
    "4 km defensive detection area",
    "Smart sensor floor",
    "Authorized shoe tags",
    "Passive RF jamming detection",
]

if __name__ == "__main__":
    print("Radar Capture V2")
    print(DEMO_URL)
    for feature in FEATURES:
        print("-", feature)
