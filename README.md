<!-- DRAFT for the public showcase repo. Do not publish source code with it.
     Prepared 2026-12-15; publish only after Ahmed approves. -->

# Radar Capture — 4 km Defensive Detection Prototype

Radar Capture is a defensive detection and alerting prototype for protecting
a building or site. It combines long-range area sensing, a smart sensor
floor, authorized shoe tags, and passive RF jamming detection into one
dashboard. The current build is a
working simulation and bench prototype — no deployed 4 km hardware yet.

- **Blue** = an authorized person carrying a recognized shoe Capture tag.
- **Red** = **unknown** — no authorized tag recognized. Unknown never
  automatically means hostile; it means "needs checking."
- Detect, classify, track, and alert only. No weapon, interception, or
  targeting function.

## How it works

1. **4 km area layer** — planes, drones, cars, and people are tracked in a
   4,000 m radius around the protected building, with alert zones at
   4,000 m (detected), 2,000 m (warning), and 500 m (critical).
2. **Smart floor layer** — pressure-sensing floor tiles report each
   footstep's tile ID and coordinates to the gateway.
3. **Shoe Capture layer** — authorized shoe tags identify friends (blue);
   anyone without a recognized tag shows as unknown (red).
4. **RF jamming detection layer** — passive, receive-only sensor nodes
   watch the spectrum noise floor, GPS quality, and link packet loss; the
   system raises `suspected` / `confirmed` interference alerts with a
   coarse bearing sector. It only detects and alerts — it never
   transmits or jams anything.

## Technology

- **C++17 tracking core** — constant-velocity Kalman filtering, gated
  nearest-neighbour measurement association with spatial-grid acceleration,
  missed-detection coasting, and zone alerting, built for high track counts.
- **Python gateway and dashboard** — sensor adapters, HTTP API, live map
  with range rings, classifications, and alerts.
- **ESP32 firmware** — smart-floor tile nodes and BLE shoe tags.
- **RF jamming detection** — multi-signal fusion (noise floor, GPS, link
  loss) with debounce/hysteresis so single-frame spikes do not alarm, in
  both the Python gateway and the C++17 core.

## Honest limits

Software models exactly 4 km, but physical range depends on real layered
sensors: ADS-B for cooperative planes, RF/camera/radar nodes for drones and
cars, perimeter sensors for people, and BLE/floor sensing for shoe
identification at entrances (BLE range is metres, not kilometres, and
production tags need authenticated rotating IDs so they cannot be copied).
RF jamming detection likewise needs calibrated passive receivers and
per-site baselines, and its bearing is a coarse sector hint, not precise
geolocation. A site survey decides the sensor mix.

## Try it / buy it

- Live simulation demo: https://ahmedmaknoun-web.github.io/radar-capture-demo/
- Portfolio: https://ahmedmaknoun-web.github.io/
- Full source is delivered after purchase through platform escrow:
  https://www.twine.net/user1866738
