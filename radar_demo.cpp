// Radar Capture V2 public showcase
// Production C++17 tracking source remains private and is delivered only
// after purchase through platform escrow.
#include <iostream>
#include <string>
#include <vector>

int main() {
    const std::vector<std::string> features = {
        "4 km defensive detection area",
        "C++17 Kalman tracking core",
        "Smart sensor floor",
        "Authorized shoe tags",
        "Passive RF jamming detection",
    };

    std::cout << "Radar Capture V2\n";
    for (const auto& feature : features) {
        std::cout << "- " << feature << '\n';
    }
    return 0;
}
