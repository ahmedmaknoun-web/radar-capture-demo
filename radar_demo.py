"""Radar Capture V2 — public Python showcase.

Runnable simulation of the idea (production source stays private and is
delivered only after purchase through platform escrow):

    python3 radar_demo.py

Shapes, exactly as designed: aircraft = triangle, drone = cube,
person = circle (blue = authorized shoe tag, red = unknown),
vehicle = orange circle. Alert zones: 4000 m / 2000 m / 500 m.
Passive, receive-only RF jamming awareness — it detects and alerts,
it never transmits or jams anything.
"""

import math
from dataclasses import dataclass

ZONES = [(500, "CRITICAL"), (2000, "WARNING"), (4000, "DETECTED")]
SHAPES = {"aircraft": "▲ triangle", "drone": "■ cube",
          "person": "● circle", "vehicle": "● orange circle"}


@dataclass
class Track:
    tid: str
    kind: str          # aircraft | drone | person | vehicle
    x: float           # metres east of the protected site
    y: float           # metres north of the protected site
    vx: float          # m/s
    vy: float          # m/s
    authorized: bool = False   # recognized shoe Capture tag (people only)

    @property
    def distance(self) -> float:
        return math.hypot(self.x, self.y)

    @property
    def zone(self) -> str:
        for radius, name in ZONES:
            if self.distance <= radius:
                return name
        return "OUTSIDE"

    @property
    def identity(self) -> str:
        if self.kind == "person":
            return "BLUE authorized friend" if self.authorized else "RED unknown"
        return self.kind

    def step(self, dt: float = 10.0) -> None:
        self.x += self.vx * dt
        self.y += self.vy * dt


def jamming_score(noise_rise_db: float, gps_degraded: bool,
                  packet_loss: float) -> tuple[int, str]:
    """Fuse passive RF signs into a 0-100 interference score."""
    score = min(100, int(noise_rise_db * 6
                         + (35 if gps_degraded else 0)
                         + packet_loss * 100))
    state = "CONFIRMED" if score >= 70 else "SUSPECTED" if score >= 40 else "CLEAR"
    return score, state


def main() -> None:
    tracks = [
        Track("T-01", "aircraft", -3200, 2100, 55, -18),
        Track("T-02", "drone", 1450, -900, -9, 6),
        Track("T-03", "vehicle", 620, 480, -7, -4),
        Track("T-04", "person", 180, -120, -1.2, 0.8, authorized=True),
        Track("T-05", "person", -340, 260, 1.0, -0.6),
    ]
    print("Radar Capture V2 — 4 km defensive detection (simulation)")
    print("Shapes: " + " | ".join(f"{k} {v}" for k, v in SHAPES.items()))
    for tick in range(4):
        print(f"\n--- t = {tick * 10:>2} s ---")
        for t in tracks:
            print(f"{t.tid} {SHAPES[t.kind]:<16} {t.identity:<24}"
                  f"{t.distance:7.0f} m  {t.zone}")
            t.step()
    score, state = jamming_score(noise_rise_db=5.5, gps_degraded=True,
                                 packet_loss=0.18)
    print(f"\nRF jamming awareness (passive, receive-only): "
          f"score {score}/100 -> {state}")
    print("Detect, classify, track and alert only. "
          "No weapon, interception or targeting function.")


if __name__ == "__main__":
    main()
