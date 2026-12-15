# Radar Capture — Defensive Detection System
# رادار كابتشر — نظام كشف وتنبيه دفاعي

> **Scope / النطاق:** Detection, friend/unknown classification, tracking and alerting **only**.
> No weapon, targeting, interception or jamming function.
> كشف وتصنيف (صديق/مجهول) وتتبّع وتنبيه فقط — بدون أي وظيفة سلاح أو استهداف أو تشويش.

**Simulation / المحاكاة:** open `index.html` in any browser (no server needed).
افتح `index.html` في أي متصفح. Press **Run scenario** to see an unknown plane, drone,
car and person approach, a friend drone/person shown in blue, and the sensor floor
classifying tagged vs untagged steps.

---

## 1. The idea / الفكرة

Protect a building with three detection layers, all feeding one dashboard map:

| Layer | Detects | Range (design target) | Output |
|---|---|---|---|
| **A. Area radar / RF sensing** | planes, drones, cars approaching | up to **4 km** in all directions | track: position, speed, heading |
| **B. Perimeter sensing** | cars, people near the building | 50–500 m | proximity alert |
| **C. Sensor floor** | footsteps inside / at entrances | tile-by-tile (1 m tiles) | step coordinates (x, y) |
| **D. Friend shoe tag** | authorized people | read by floor/perimeter readers | step/track shown **blue = FRIEND** |
| — | anything with **no valid tag** | — | shown **red = UNKNOWN** + alert |

ثلاث طبقات كشف تتصل بلوحة تحكّم واحدة: رادار منطقة حتى 4 كم للطائرات والدرونات
والسيارات، حساسات محيط للمبنى، وأرضية بلاطات كل بلاطة فيها حساس ضغط/اهتزاز يكشف
الخطوة ويرسل إحداثياتها. الصديق يلبس **كابتور (tag) في الحذاء** يتصل بالنظام فيظهر
بالأزرق، ومن لا يملك كابتور يظهر بالأحمر كمجهول.

---

## 2. Honest technical reality / الحقيقة التقنية بصراحة

A single cheap "radar" does **not** detect planes + small drones + cars + people at 4 km.
Each target type needs a different sensor, and ranges depend heavily on target size,
height, weather, terrain and buildings:

| Target | Realistic sensor | Realistic range | Notes |
|---|---|---|---|
| Airplane (large, high) | ADS-B receiver (1090 MHz) | 100+ km | Only planes broadcasting ADS-B; cheap (~$30–80). Not true radar. |
| Airplane (non-cooperative) | Licensed air-surveillance radar | 4 km+ | Professional equipment, licence, high cost. |
| Small drone | RF detection (control-link sniffing), acoustic, camera+AI, small radar | 0.3–3 km typical | RF fails on autonomous/silent drones; radar for tiny drones is expensive. |
| Car | Ground radar / lidar / camera+AI / road loops | 0.1–1 km per unit | 4 km all-direction car tracking needs many units or road sensors. |
| Person outdoors | Camera+AI, PIR, mmWave radar | 10–200 m per unit | Weather/light dependent. |
| Footstep on floor | Piezo / pressure / vibration tile sensor | exact tile | Most reliable and cheapest layer; works indoors. |
| Friend identification | BLE/UWB/RFID tag in shoe | 1–30 m per reader | Tag must be authenticated (see §6) or it can be copied. |

**Conclusion:** the 4 km circle is achievable as a *system* (ADS-B for planes + several
RF/camera/radar nodes for drones and cars + sensor floor inside), not as one magic box.
The floor + shoe-tag layer is fully buildable today at low cost; the 4 km drone/car
layer is the expensive, licence-dependent part.

الخلاصة: دائرة 4 كم تتحقق كنظام متكامل من عدة حساسات، لا كجهاز واحد. طبقة الأرضية
وكابتور الحذاء قابلة للبناء اليوم بتكلفة منخفضة، أما كشف الدرونات والسيارات على 4 كم
فهو الجزء المكلف والذي يحتاج تراخيص.

---

## 3. Architecture / المعمارية

```
 [ADS-B receiver] ──┐
 [RF drone sensor] ─┤
 [Ground radar /    ├─► Edge gateway (Raspberry Pi / mini-PC)
  camera + AI] ─────┤     · sensor fusion: merge tracks, remove duplicates
 [Perimeter PIR/    │     · classification: tag? FRIEND(blue) : UNKNOWN(red)
  mmWave] ──────────┤     · alert rules: 4 km detect / 2 km warn / 500 m critical
 [Floor tiles ──────┤     · local storage + offline operation
  (ESP32 nodes)]    │
 [Shoe-tag readers]─┘            │
                                 ▼
                    Dashboard (this simulation's UI)
                    map · tracks table · alerts · floor grid
                                 │
                                 ▼
                    Alert channels: screen, sound, phone notification
```

- **Edge-first:** everything runs locally at the building; internet is optional
  (only for phone alerts). Works during internet/power cuts with battery backup.
- **Sensor fusion:** one object seen by 3 sensors = one track, not three alerts.
- **Classification rule:** valid authenticated tag ⇒ blue FRIEND; no tag ⇒ red UNKNOWN.
  "Unknown" means *unidentified*, not automatically hostile — a human decides.

---

## 4. Components / المكونات

### 4.1 Sensor floor tile (the core invention) / بلاطة الأرضية
- Tile 50×50 cm or 100×100 cm, rigid top plate on 4 load cells **or** piezo discs
  **or** a MEMS accelerometer (vibration) — piezo + accelerometer is cheapest.
- Each tile (or group of 4 tiles) → one **ESP32** node: reads sensors, timestamps
  the step, sends `{tile_id, x, y, pressure, vibration}` over Wi-Fi/RS-485/Ethernet.
- Wired RS-485 or PoE Ethernet is more reliable than Wi-Fi under a floor.
- Calibration: ignore steps below a weight threshold (pets, dropped objects),
  learn normal vibration noise per tile.

### 4.2 Friend shoe tag / كابتور الحذاء
- Small **BLE** (cheap, ~$5–15) or **UWB** (precise position, ~$20–40) tag in the shoe sole/heel.
- Floor/perimeter readers hear the tag when its owner steps near → step = FRIEND (blue).
- Must use rotating encrypted IDs (like modern access cards), **not** a fixed MAC/ID
  that anyone can copy. Lost tag ⇒ revoke it in the dashboard immediately.

### 4.3 Area layer / طبقة المنطقة
- **ADS-B receiver** (RTL-SDR + antenna) for cooperative aircraft — easy win.
- **RF drone detection** node(s) on the roof; optionally camera with AI verification
  to cut false alarms (birds vs drones).
- **Ground approach:** cameras + AI or short-range radar at roads/gates rather than
  pretending to track every car at 4 km.

### 4.4 Dashboard / لوحة التحكم
- This `index.html` is the UI concept: radar map with 1–4 km rings, blue/red tracks,
  floor grid with live step coordinates, alert log, tracked-objects table.
- Production version: same UI fed by the gateway over WebSocket; add user login,
  alert history, map background, and phone notifications.

---

## 5. Alert rules / قواعد التنبيه

| Event | Level |
|---|---|
| Unknown object enters 4 km ring | INFO — new track |
| Unknown crosses 2 km | WARNING |
| Unknown inside 500 m / at perimeter | CRITICAL |
| Unknown step on sensor floor | CRITICAL + tile coordinates |
| Friend tag authenticated | INFO (blue), logged |
| Sensor offline / tile fault | MAINTENANCE alert (system must report its own failures) |

---

## 6. Limitations & risks / الحدود والمخاطر

1. **No sensor sees everything.** Silent autonomous drones, low/slow targets behind
   buildings, and bad weather all reduce range. Layered sensors reduce — never
   eliminate — blind spots.
2. **False alarms** (birds, animals, wind, neighbours) are the #1 real-world problem;
   budget time for tuning and AI verification.
3. **Tag ≠ identity proof.** A stolen/copied tag reads as "friend". Use encrypted
   rotating IDs, revocation, and treat blue as "probably authorized", not absolute.
4. **Unknown ≠ enemy.** Delivery drivers, guests and neighbours are unknown too.
   The system informs a human; it must never act on its own.
5. **Legal:** transmitting radar/RF and recording people are regulated differently
   in every country. Passive listening (ADS-B, RF receive, floor sensors) is usually
   far simpler legally than active radar transmission. Check local law before building.
6. **Power & maintenance:** outdoor nodes need weatherproofing, power (mains/solar +
   battery) and periodic calibration; floor tiles need access panels for repair.
7. **Privacy:** floor/step and camera data about people must be stored securely,
   access-controlled, and kept only as long as needed.

---

## 7. Indicative costs / تكاليف تقريبية (USD, order-of-magnitude)

| Phase | What | Rough cost |
|---|---|---|
| **0. Simulation** | This dashboard concept | $0 |
| **1. Floor prototype** | 12–24 tiles, piezo/accelerometers, 3–6 ESP32, 4 BLE shoe tags, gateway Pi | **$150–450** |
| **2. Building system** | Full entrance/hall floor (50–100 tiles, wired), readers, dashboard, alerts | **$800–2,500** |
| **3. Perimeter** | 4–8 cameras + AI or mmWave units, gate sensors | **$600–2,000** |
| **4. Area layer** | ADS-B ($30–80) + RF drone node(s) + roof camera | **$500–5,000+** |
| **5. True 4 km radar** | Licensed small radar for drones/vehicles | **$15,000–100,000+** + licence |

Prices vary by country and supplier; treat as planning ranges, not quotes.

---

## 8. Prototype roadmap / خطة النماذج الأولية

1. **Phase 0 — Simulation (done):** this page; agree the concept and alert rules.
2. **Phase 1 — One smart tile:** single tile + ESP32 detects a step, sends coordinates,
   dashboard tile flashes red; add one BLE shoe tag → same step flashes blue.
   *Success test: 20/20 steps classified correctly.*
3. **Phase 2 — Entrance strip:** 12–24 tiles across a doorway/hall, wired nodes,
   track a person's path tile-to-tile, log friend vs unknown entries.
4. **Phase 3 — Building dashboard:** full floor zones, user accounts, phone alerts,
   sensor-health monitoring, battery backup.
5. **Phase 4 — Perimeter + ADS-B:** gate/road cameras, aircraft layer on the same map.
6. **Phase 5 — Drone RF node:** roof RF sensor + camera verification; measure real
   detection range on site before promising any number.

Each phase is useful on its own — do not buy Phase 5 hardware before Phase 1 works.

---

## 9. Files / الملفات

- `index.html` — interactive simulation (radar map, sensor floor, alerts, controls).
- `README.md` — this design document (English + Arabic).

*Concept design for defensive detection and alerting. Verify local regulations on
RF transmission, cameras and personal data before any real deployment.*
