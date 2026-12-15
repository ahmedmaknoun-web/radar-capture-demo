# Radar Capture Demo

Defensive radar simulation demo for detecting and tracking objects in protected zones. It models multi-target tracking with color-coded threat levels for early warning and perimeter awareness.

![Radar preview](radar-preview.png)

## What's inside

- `radar_demo.py` — runnable Python simulation with shape-coded tracks: aircraft (triangle), drone (cube), person (blue/red circle), and vehicle (orange circle).
- `radar_demo.cpp` — C++17 constant-velocity Kalman tracking miniature with the same tracks, zones, and jamming fusion.
- `radar-preview.png` — preview image of the radar display.

## Run

Python:

```bash
python3 radar_demo.py
```

C++:

```bash
g++ -std=c++17 -Wall radar_demo.cpp -o radar_demo && ./radar_demo
```

## Overview

The simulation tracks targets across three concentric zones — 4000 m, 2000 m, and 500 m — and reports range, bearing, speed, and a passive RF jamming score for each track. It is a defensive simulation and showcase, not an operational radar system.

## Contact

Ahmed Maknoun — Cybersecurity & Python Developer
