# Radar Capture V2 — publish pack (Python + C++ only, no HTML)

## Why
Deleting index.html (his order: Python + C++ only) left the GitHub Pages
link serving only README text — no interactive radar. That dead "live demo"
link is still in the README, the Twine $320 listing and the Upwork portfolio.
The public radar_demo.py / radar_demo.cpp are also 15-line stubs that only
print a feature list, which looks fake to a buyer.

## Prepared locally (tested 2026-12-15 night)
- radar_demo.py — real runnable simulation: shapes (aircraft triangle,
  drone cube, person circle blue/red, vehicle orange circle),
  4000/2000/500 m zones, passive RF jamming score. `python3 radar_demo.py` OK.
- radar_demo.cpp — real C++17 constant-velocity Kalman tracking miniature,
  same tracks/zones/jamming fusion. Compiled with g++ -std=c++17 -Wall, runs OK.
- radar-preview.png — preview image with his shapes for the README
  (an image does not affect the GitHub language bar).

## On his yes, publish
1. GitHub ahmedmaknoun-web/radar-capture-demo: replace radar_demo.py and
   radar_demo.cpp with these, add radar-preview.png, edit README:
   remove "Live simulation demo: https://ahmedmaknoun-web.github.io/radar-capture-demo/",
   add the preview image + run commands for Python and C++.
   Repo stays Python + C++ only (README + PNG do not count as languages).
2. Twine $320 + Upwork portfolio: replace the demo link with
   https://github.com/ahmedmaknoun-web/radar-capture-demo
   and say "runnable Python + C++ showcase" instead of "live demo".
3. Production source stays private; delivery only after platform escrow.
