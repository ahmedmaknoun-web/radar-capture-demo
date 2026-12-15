// Radar Capture V2 — public C++17 showcase.
//
// Runnable miniature of the tracking idea (production source stays private
// and is delivered only after purchase through platform escrow):
//
//     g++ -std=c++17 -O2 radar_demo.cpp -o radar_demo && ./radar_demo
//
// Constant-velocity Kalman filtering per track, 4000/2000/500 m alert
// zones, blue/red shoe-tag identification, and passive receive-only RF
// jamming awareness (detect and alert only — never transmit or jam).
// Shapes: aircraft = triangle, drone = cube, person = circle,
// vehicle = orange circle.

#include <cmath>
#include <cstdio>
#include <string>
#include <vector>

struct Kalman2D {  // constant-velocity model, position measurements
    double x, y, vx, vy;
    double p = 100.0;                 // position variance
    static constexpr double q = 0.5;  // process noise
    static constexpr double r = 25.0; // measurement noise (5 m sensor)

    void predict(double dt) {
        x += vx * dt;  y += vy * dt;
        p += q * dt;
    }
    void update(double mx, double my, double dt) {
        const double k = p / (p + r);           // Kalman gain
        vx += k * (mx - x) / dt;
        vy += k * (my - y) / dt;
        x += k * (mx - x);
        y += k * (my - y);
        p *= (1.0 - k);
    }
    double distance() const { return std::hypot(x, y); }
};

struct Track {
    std::string id, kind, shape;
    Kalman2D kf;
    bool authorized = false;  // recognized shoe Capture tag (people only)
};

static const char* zone(double d) {
    return d <= 500 ? "CRITICAL" : d <= 2000 ? "WARNING"
         : d <= 4000 ? "DETECTED" : "OUTSIDE";
}

int main() {
    std::vector<Track> tracks = {
        {"T-01", "aircraft", "triangle", {-3200, 2100, 55, -18}},
        {"T-02", "drone",    "cube",     { 1450, -900, -9,   6}},
        {"T-03", "vehicle",  "orange circle", {620, 480, -7, -4}},
        {"T-04", "person",   "circle",   { 180, -120, -1.2, 0.8}, true},
        {"T-05", "person",   "circle",   {-340,  260,  1.0, -0.6}},
    };
    std::printf("Radar Capture V2 — C++17 Kalman tracking core (showcase)\n");
    for (int tick = 0; tick < 4; ++tick) {
        std::printf("\n--- t = %d s ---\n", tick * 10);
        for (auto& t : tracks) {
            const std::string identity =
                t.kind != "person" ? t.kind
                : t.authorized ? "BLUE authorized friend" : "RED unknown";
            std::printf("%s %-14s %-24s %6.0f m  %s\n", t.id.c_str(),
                        t.shape.c_str(), identity.c_str(),
                        t.kf.distance(), zone(t.kf.distance()));
            // Simulated sensor measurement, then predict + Kalman update.
            const double mx = t.kf.x + t.kf.vx * 10 + 3.0;
            const double my = t.kf.y + t.kf.vy * 10 - 2.0;
            t.kf.predict(10.0);
            t.kf.update(mx, my, 10.0);
        }
    }
    // Passive RF jamming awareness: noise-floor rise + GPS + link loss.
    const double score = std::min(100.0, 5.5 * 6 + 35 + 0.18 * 100);
    std::printf("\nRF jamming awareness (passive, receive-only): "
                "score %.0f/100 -> %s\n", score,
                score >= 70 ? "CONFIRMED" : score >= 40 ? "SUSPECTED" : "CLEAR");
    std::printf("Detect, classify, track and alert only.\n");
    return 0;
}
